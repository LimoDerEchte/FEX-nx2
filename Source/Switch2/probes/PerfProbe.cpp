// SPDX-License-Identifier: MIT
// M8 Perf 0: native performance and limit probe for the console. It runs without FEXCore and gives the
// AArch64 control numbers that the guest perf suite (tests/guest/PerfSuite.c) is compared against: CPU features and
// counters, memory, JIT code publishing, threads, SD card IPC and its limits, and newlib's string functions.
// docs/perf/README.md describes the runs and the result format.
//
// Results: sdmc:/fex/perf/native.jsonl, one JSON object per line. Progress: sdmc:/fex/perf/native-progress.txt.
// An instruction the CPU lacks, or a system register EL0 may not read, ends the app: Horizon delivers no fault to
// user code. Each step writes "start <step>" before it runs and "done <step>" after it. A launch that finds a step
// started but not done records it as crashed and goes on with the next step, so relaunch until the screen says
// "finished". The launch after that starts a new run. The steps that can end the app run last.
// `sdmc:/fex/perf/native.speculative` (any content) also executes the newer instructions (SVE, MOPS, CSSC, ...)
// when the ID registers cannot be read: one launch for each instruction the CPU lacks.
#include <switch.h>
#include <kaihen/protocol.h>

extern "C" Result kaihenJitPublishRanges(Jit* Code, const KaihenJitRange* Ranges, size_t Count);

#include <arm_neon.h>

#include <algorithm>
#include <atomic>
#include <cinttypes>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

#include <sys/stat.h>

#ifndef PERF_COMMIT
#define PERF_COMMIT "unknown"
#endif

// Every asm block that names an instruction newer than the compiler's -mcpu uses this prefix.
#define NEWER_ARCH ".arch armv9.4-a+crypto+sha3+sve2+mops+cssc+i8mm+bf16+rng+wfxt+flagm+fp16+rcpc+lse+pauth\n"

namespace {
constexpr const char* Version = "perfprobe 1";
constexpr const char* ResultsPath = "sdmc:/fex/perf/native.jsonl";
constexpr const char* ProgressPath = "sdmc:/fex/perf/native-progress.txt";
constexpr const char* SpeculativePath = "sdmc:/fex/perf/native.speculative";
constexpr const char* Scratch = "/fex/perf/scratch"; // path in the SD card file system session
constexpr int Priority = 0x2c;

// ---- Output -----------------------------------------------------------------------------------------------------

void Say(const char* Format, ...) __attribute__((format(printf, 1, 2)));
void Say(const char* Format, ...) {
  va_list Args;
  va_start(Args, Format);
  std::vprintf(Format, Args);
  va_end(Args);
  std::putchar('\n');
  consoleUpdate(nullptr);
}

void Append(const char* Path, const std::string& Line) {
  FILE* File = std::fopen(Path, "a");
  if (!File) return;
  std::fputs(Line.c_str(), File);
  std::fputc('\n', File);
  std::fclose(File);
}

class Json {
public:
  Json& Str(const char* Key, const std::string& Value) {
    Name(Key);
    Text += '"';
    for (const char C : Value) {
      if (C == '"' || C == '\\') Text += '\\';
      if (static_cast<unsigned char>(C) < 0x20) {
        char Escape[8];
        std::snprintf(Escape, sizeof(Escape), "\\u%04x", C);
        Text += Escape;
        continue;
      }
      Text += C;
    }
    Text += '"';
    return *this;
  }
  Json& Num(const char* Key, double Value) {
    Name(Key);
    if (!std::isfinite(Value)) {
      Text += "null";
      return *this;
    }
    char Buffer[48];
    std::snprintf(Buffer, sizeof(Buffer), "%.6g", Value);
    Text += Buffer;
    return *this;
  }
  Json& Int(const char* Key, int64_t Value) {
    Name(Key);
    Text += std::to_string(Value);
    return *this;
  }
  Json& Hex(const char* Key, uint64_t Value) {
    char Buffer[24];
    std::snprintf(Buffer, sizeof(Buffer), "0x%" PRIx64, Value);
    return Str(Key, Buffer);
  }
  Json& Bool(const char* Key, bool Value) {
    Name(Key);
    Text += Value ? "true" : "false";
    return *this;
  }
  Json& Null(const char* Key) {
    Name(Key);
    Text += "null";
    return *this;
  }
  Json& Raw(const char* Key, const std::string& Value) {
    Name(Key);
    Text += Value;
    return *this;
  }
  std::string Done() const {
    return Text + "}";
  }

private:
  void Name(const char* Key) {
    Text += First ? "" : ",";
    First = false;
    Text += '"';
    Text += Key;
    Text += "\":";
  }
  std::string Text {"{"};
  bool First {true};
};

std::string RunId;
std::string CurrentStep;

Json Record(const char* Group, const std::string& Probe) {
  Json J;
  J.Str("kind", "native").Str("run", RunId).Str("commit", PERF_COMMIT).Str("build", Version).Str("step", CurrentStep);
  J.Str("group", Group).Str("probe", Probe);
  return J;
}

void Write(const Json& J) {
  Append(ResultsPath, J.Done());
}

// ---- Timing -----------------------------------------------------------------------------------------------------

inline uint64_t Tick() {
  return armGetSystemTick();
}
double TickNs(uint64_t Ticks) {
  return double(Ticks) * 1e9 / double(armGetSystemTickFreq());
}

struct Stats {
  size_t Samples {};
  double Median {}, P95 {}, P99 {}, Min {}, Max {};
};

Stats Summarize(std::vector<double> Values) {
  Stats S;
  if (Values.empty()) return S;
  std::sort(Values.begin(), Values.end());
  const auto At = [&](double Q) { return Values[std::min(Values.size() - 1, size_t(Q * double(Values.size() - 1) + 0.5))]; };
  S.Samples = Values.size();
  S.Median = At(0.5);
  S.P95 = At(0.95);
  S.P99 = At(0.99);
  S.Min = Values.front();
  S.Max = Values.back();
  return S;
}

Json& Put(Json& J, const Stats& S) {
  J.Int("samples", int64_t(S.Samples)).Num("median_ns", S.Median).Num("p95_ns", S.P95).Num("p99_ns", S.P99);
  return J.Num("min_ns", S.Min).Num("max_ns", S.Max);
}

// Runs Body once to warm up, then Samples times. Body does Ops operations; the result is ns per operation.
template<typename Fn>
Stats Measure(size_t Samples, uint64_t Ops, Fn&& Body) {
  Body();
  std::vector<double> Values;
  Values.reserve(Samples);
  for (size_t I = 0; I < Samples; ++I) {
    const uint64_t Start = Tick();
    Body();
    Values.push_back(TickNs(Tick() - Start) / double(Ops));
  }
  return Summarize(std::move(Values));
}

template<typename T>
inline void Keep(const T& Value) {
  asm volatile("" : : "r"(Value) : "memory");
}
inline void KeepV(uint8x16_t Value) {
  asm volatile("" : : "w"(Value) : "memory");
}

std::string ResultText(Result R) {
  char Buffer[48];
  std::snprintf(Buffer, sizeof(Buffer), "%#x (%04u-%04u)", R, R_MODULE(R) + 2000, R_DESCRIPTION(R));
  return Buffer;
}

// ---- Progress ---------------------------------------------------------------------------------------------------

std::set<std::string> DoneSteps, CrashedSteps;
std::map<std::string, uint64_t> Saved;
bool Speculative {};

void LoadProgress() {
  std::set<std::string> Started;
  bool Finished = true;
  if (FILE* File = std::fopen(ProgressPath, "r")) {
    Finished = false;
    char Line[256];
    while (std::fgets(Line, sizeof(Line), File)) {
      Line[std::strcspn(Line, "\r\n")] = 0;
      char Name[200];
      unsigned long long Value {};
      if (!std::strcmp(Line, "finished")) Finished = true;
      else if (std::sscanf(Line, "run %199s", Name) == 1) RunId = Name;
      else if (std::sscanf(Line, "start %199s", Name) == 1) Started.insert(Name);
      else if (std::sscanf(Line, "done %199s", Name) == 1) DoneSteps.insert(Name);
      else if (std::sscanf(Line, "crashed %199s", Name) == 1) CrashedSteps.insert(Name);
      else if (std::sscanf(Line, "value %199s %llx", Name, &Value) == 2) Saved[Name] = Value;
    }
    std::fclose(File);
  }
  if (Finished || RunId.empty()) {
    DoneSteps.clear();
    CrashedSteps.clear();
    Saved.clear();
    std::remove(ResultsPath);
    std::remove(ProgressPath);
    char Id[24];
    std::snprintf(Id, sizeof(Id), "%016" PRIx64, Tick());
    RunId = Id;
    Append(ProgressPath, "run " + RunId);
    Say("New run %s.", RunId.c_str());
    return;
  }
  for (const auto& Name : Started) {
    if (DoneSteps.count(Name) || CrashedSteps.count(Name)) continue;
    CrashedSteps.insert(Name);
    Append(ProgressPath, "crashed " + Name);
    CurrentStep = Name;
    Write(Record("crash", Name).Str("status", "crashed").Str("notes", "the app ended during this step on an earlier launch"));
    Say("Step %s ended the app on the last launch: recorded as crashed.", Name.c_str());
  }
  Say("Resuming run %s: %zu steps done, %zu crashed.", RunId.c_str(), DoneSteps.size(), CrashedSteps.size());
}

void SaveValue(const std::string& Name, uint64_t Value) {
  char Line[256];
  std::snprintf(Line, sizeof(Line), "value %s %" PRIx64, Name.c_str(), Value);
  Append(ProgressPath, Line);
  Saved[Name] = Value;
}

bool Crashed(const char* Name) {
  return CrashedSteps.count(Name) != 0;
}

template<typename Fn>
void Step(const char* Name, Fn&& Body) {
  if (DoneSteps.count(Name) || CrashedSteps.count(Name)) return;
  Append(ProgressPath, std::string("start ") + Name);
  CurrentStep = Name;
  Say("%s", Name);
  const uint64_t Start = Tick();
  Body();
  Append(ProgressPath, std::string("done ") + Name);
  DoneSteps.insert(Name);
  Say("  done in %.1f s", TickNs(Tick() - Start) / 1e9);
}

// ---- Threads ----------------------------------------------------------------------------------------------------

std::vector<int> Cores;

struct Worker {
  Thread Handle {};
  std::function<void()> Body;
  static void Entry(void* Arg) {
    static_cast<Worker*>(Arg)->Body();
  }
};

// Runs Body(I) on Count threads, thread I on core Cores[I % Cores.size()], and waits for all of them.
bool RunThreads(size_t Count, const std::function<void(size_t)>& Body, size_t Stack = 256 * 1024) {
  std::vector<std::unique_ptr<Worker>> Workers;
  bool Ok = true;
  for (size_t I = 0; I < Count; ++I) {
    auto W = std::make_unique<Worker>();
    W->Body = [&Body, I] { Body(I); };
    const int Core = Cores.empty() ? -2 : Cores[I % Cores.size()];
    if (R_FAILED(threadCreate(&W->Handle, &Worker::Entry, W.get(), nullptr, Stack, Priority, Core))) {
      Ok = false;
      break;
    }
    Workers.push_back(std::move(W));
  }
  for (auto& W : Workers) threadStart(&W->Handle);
  for (auto& W : Workers) {
    threadWaitForExit(&W->Handle);
    threadClose(&W->Handle);
  }
  return Ok;
}

// Holds every thread until all have arrived, so a multi-thread measurement starts together.
struct StartLine {
  std::atomic<size_t> Arrived {};
  size_t Count;
  explicit StartLine(size_t Count)
    : Count {Count} {}
  void Wait() {
    Arrived.fetch_add(1);
    while (Arrived.load() < Count) {}
  }
};

// ---- Info -------------------------------------------------------------------------------------------------------

uint64_t Info(uint32_t Type, Handle H = CUR_PROCESS_HANDLE) {
  uint64_t Value {};
  if (R_FAILED(svcGetInfo(&Value, Type, H, 0))) return ~0ULL;
  return Value;
}

FsFileSystem Sd {};

void StepInfo() {
  Json J = Record("info", "system");
  const uint32_t Hos = hosversionGet();
  char Firmware[32];
  std::snprintf(Firmware, sizeof(Firmware), "%u.%u.%u", HOSVER_MAJOR(Hos), HOSVER_MINOR(Hos), HOSVER_MICRO(Hos));
  J.Str("firmware", Firmware).Str("probe_built", __DATE__ " " __TIME__);
  J.Hex("core_mask", Info(InfoType_CoreMask)).Hex("priority_mask", Info(InfoType_PriorityMask));
  J.Int("total_memory", int64_t(Info(InfoType_TotalMemorySize))).Int("used_memory", int64_t(Info(InfoType_UsedMemorySize)));
  J.Int("total_non_system_memory", int64_t(Info(InfoType_TotalNonSystemMemorySize)));
  J.Int("used_non_system_memory", int64_t(Info(InfoType_UsedNonSystemMemorySize)));
  J.Int("system_resource_total", int64_t(Info(InfoType_SystemResourceSizeTotal)));
  J.Hex("alias_base", Info(InfoType_AliasRegionAddress)).Int("alias_size", int64_t(Info(InfoType_AliasRegionSize)));
  J.Hex("heap_base", Info(InfoType_HeapRegionAddress)).Int("heap_size", int64_t(Info(InfoType_HeapRegionSize)));
  J.Hex("aslr_base", Info(InfoType_AslrRegionAddress)).Int("aslr_size", int64_t(Info(InfoType_AslrRegionSize)));
  J.Hex("stack_base", Info(InfoType_StackRegionAddress)).Int("stack_size", int64_t(Info(InfoType_StackRegionSize)));
  J.Hex("program_id", Info(InfoType_ProgramId)).Int("is_application", int64_t(Info(InfoType_IsApplication)));
  J.Int("tick_frequency", int64_t(armGetSystemTickFreq())).Int("start_core", svcGetCurrentProcessorNumber());
  s64 Free {}, Total {};
  const Result FreeStatus = fsFsGetFreeSpace(&Sd, "/", &Free);
  const Result TotalStatus = fsFsGetTotalSpace(&Sd, "/", &Total);
  if (R_SUCCEEDED(FreeStatus)) J.Int("sd_free", Free);
  else J.Str("sd_free", ResultText(FreeStatus));
  if (R_SUCCEEDED(TotalStatus)) J.Int("sd_total", Total);
  else J.Str("sd_total", ResultText(TotalStatus));
  J.Str("notes", "clocks, temperature and docked state are not read: no service an application can use was found");
  Write(J);
}

// ---- CPU: counters ----------------------------------------------------------------------------------------------

inline uint64_t ReadCntpct() {
  uint64_t V;
  asm volatile("mrs %0, cntpct_el0" : "=r"(V));
  return V;
}

void StepCounters() {
  uint64_t Frequency;
  asm volatile("mrs %0, cntfrq_el0" : "=r"(Frequency));
  uint64_t Backwards = 0, Resolution = ~0ULL, Last = ReadCntpct();
  for (int I = 0; I < 1'000'000; ++I) {
    const uint64_t Now = ReadCntpct();
    if (Now < Last) ++Backwards;
    else if (Now != Last) Resolution = std::min(Resolution, Now - Last);
    Last = Now;
  }
  constexpr uint64_t Ops = 100'000;
  const Stats Cost = Measure(21, Ops, [] {
    for (uint64_t I = 0; I < Ops; ++I) Keep(ReadCntpct());
  });
  Json J = Record("cpu", "counter.cntpct");
  Put(J, Cost).Int("cntfrq_el0", int64_t(Frequency)).Int("backwards", int64_t(Backwards)).Int("smallest_step_ticks", int64_t(Resolution));
  Write(J.Str("notes", "ns per read; one million back-to-back reads checked for monotonicity"));

  // Core 0 publishes its counter; another core reads the published value, then its own counter. A later reading
  // below the published one means the cores' counters disagree.
  for (size_t Other = 1; Other < Cores.size(); ++Other) {
    std::atomic<uint64_t> Published {0};
    std::atomic<bool> Stop {false};
    int64_t Worst = INT64_MAX;
    uint64_t Below = 0, Checked = 0;
    StartLine Line(2);
    const std::vector<int> Saved = Cores;
    Cores = {Saved[0], Saved[Other]};
    RunThreads(2, [&](size_t Index) {
      Line.Wait();
      if (Index == 0) {
        while (!Stop.load(std::memory_order_relaxed)) Published.store(ReadCntpct(), std::memory_order_release);
        return;
      }
      for (int I = 0; I < 200'000; ++I) {
        const uint64_t Seen = Published.load(std::memory_order_acquire);
        const uint64_t Mine = ReadCntpct();
        if (!Seen) continue;
        const int64_t Delta = int64_t(Mine - Seen);
        Worst = std::min(Worst, Delta);
        if (Delta < 0) ++Below;
        ++Checked;
      }
      Stop.store(true);
    });
    Cores = Saved;
    Json C = Record("cpu", "counter.cross_core");
    C.Raw("config", "{\"cores\":[" + std::to_string(Cores[0]) + "," + std::to_string(Cores[Other]) + "]}");
    C.Int("checked", int64_t(Checked)).Int("below_published", int64_t(Below)).Int("smallest_delta_ticks", Worst);
    Write(C);
  }
}

// ---- CPU: instructions that the Cortex-A78C has ----------------------------------------------------------------

uint32_t SoftCrc32c(uint32_t Crc, uint64_t Value) {
  for (int Byte = 0; Byte < 8; ++Byte) {
    Crc ^= uint8_t(Value >> (Byte * 8));
    for (int Bit = 0; Bit < 8; ++Bit) Crc = (Crc >> 1) ^ (0x82F63B78u & (0u - (Crc & 1)));
  }
  return Crc;
}

void SoftClmul(uint64_t A, uint64_t B, uint64_t& Low, uint64_t& High) {
  Low = High = 0;
  for (int I = 0; I < 64; ++I)
    if ((B >> I) & 1) {
      Low ^= A << I;
      if (I) High ^= A >> (64 - I);
    }
}

uint32_t Ror(uint32_t X, int N) {
  return (X >> N) | (X << (32 - N));
}

bool Equal(uint8x16_t A, uint8x16_t B) {
  uint8_t X[16], Y[16];
  vst1q_u8(X, A);
  vst1q_u8(Y, B);
  return !std::memcmp(X, Y, 16);
}

struct Feature {
  const char* Name;
  const char* FexField; // FEXCore::HostFeatures field it backs, or "" for none
  bool (*Test)();
};

bool TestCrc() {
  uint32_t Crc = 0xffffffffu;
  const uint64_t Value = 0x0123456789abcdefULL;
  asm volatile("crc32cx %w0, %w0, %x1" : "+r"(Crc) : "r"(Value));
  return Crc == SoftCrc32c(0xffffffffu, Value);
}

bool TestAes() {
  uint8x16_t State = vdupq_n_u8(0);
  const uint8x16_t Zero = vdupq_n_u8(0);
  asm volatile("aese %0.16b, %1.16b" : "+w"(State) : "w"(Zero));
  if (!Equal(State, vdupq_n_u8(0x63))) return false; // SubBytes(0) = 0x63
  asm volatile("aesmc %0.16b, %0.16b" : "+w"(State));
  if (!Equal(State, vdupq_n_u8(0x63))) return false; // a constant column is unchanged by MixColumns
  // aesd(aese(x, k), 0) = InvSubBytes(InvShiftRows(ShiftRows(SubBytes(x ^ k)))) = x ^ k
  const uint8_t In[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
  const uint8x16_t X = vld1q_u8(In), K = vdupq_n_u8(0x5a);
  uint8x16_t Y = X;
  asm volatile("aese %0.16b, %1.16b\n aesd %0.16b, %2.16b" : "+w"(Y) : "w"(K), "w"(Zero));
  return Equal(Y, veorq_u8(X, K));
}

bool TestPmull() {
  const uint64_t A = 0x87a1b2c3d4e5f607ULL, B = 0xf0e1d2c3b4a59687ULL;
  uint64x2_t R;
  const uint64x1_t VA = vcreate_u64(A), VB = vcreate_u64(B);
  asm volatile("pmull %0.1q, %1.1d, %2.1d" : "=w"(R) : "w"(VA), "w"(VB));
  uint64_t Low, High;
  SoftClmul(A, B, Low, High);
  return vgetq_lane_u64(R, 0) == Low && vgetq_lane_u64(R, 1) == High;
}

bool TestSha1() {
  uint32x4_t V = vdupq_n_u32(0x12345678u);
  asm volatile("sha1h %s0, %s0" : "+w"(V));
  return vgetq_lane_u32(V, 0) == Ror(0x12345678u, 2); // sha1h rotates left by 30
}

bool TestSha256() {
  const uint32_t D[4] = {0x11111111u, 0x22222222u, 0x33333333u, 0x44444444u};
  const uint32_t N[4] = {0x9abcdef0u, 0x55555555u, 0x66666666u, 0x77777777u};
  uint32x4_t Vd = vld1q_u32(D);
  const uint32x4_t Vn = vld1q_u32(N);
  asm volatile("sha256su0 %0.4s, %1.4s" : "+w"(Vd) : "w"(Vn));
  uint32_t Out[4];
  vst1q_u32(Out, Vd);
  for (int I = 0; I < 4; ++I) {
    const uint32_t T = I < 3 ? D[I + 1] : N[0];
    if (Out[I] != D[I] + (Ror(T, 7) ^ Ror(T, 18) ^ (T >> 3))) return false;
  }
  return true;
}

bool TestLse() {
  alignas(16) uint64_t Memory = 40;
  uint64_t Old, Add = 2;
  asm volatile("ldaddal %x2, %x0, [%1]" : "=&r"(Old) : "r"(&Memory), "r"(Add) : "memory");
  if (Old != 40 || Memory != 42) return false;
  uint64_t Expected = 42;
  asm volatile("casal %x0, %x2, [%1]" : "+r"(Expected) : "r"(&Memory), "r"(uint64_t(7)) : "memory");
  if (Expected != 42 || Memory != 7) return false;
  asm volatile("swpal %x2, %x0, [%1]" : "=&r"(Old) : "r"(&Memory), "r"(uint64_t(9)) : "memory");
  return Old == 7 && Memory == 9;
}

bool TestRcpc() {
  alignas(16) uint64_t Memory = 0x1122334455667788ULL;
  uint64_t Value;
  asm volatile("ldapr %x0, [%1]" : "=r"(Value) : "r"(&Memory) : "memory");
  return Value == Memory;
}

bool TestDotProd() {
  uint32x4_t Acc = vdupq_n_u32(1);
  const uint8x16_t A = vdupq_n_u8(3), B = vdupq_n_u8(5);
  asm volatile("udot %0.4s, %1.16b, %2.16b" : "+w"(Acc) : "w"(A), "w"(B));
  return vgetq_lane_u32(Acc, 0) == 1 + 4 * 15 && vgetq_lane_u32(Acc, 3) == 61;
}

bool TestFp16() {
  uint16x8_t A = vdupq_n_u16(0x3c00), B = vdupq_n_u16(0x4000); // 1.0, 2.0
  asm volatile("fadd %h0, %h0, %h1" : "+w"(A) : "w"(B));
  return vgetq_lane_u16(A, 0) == 0x4200; // 3.0
}

bool TestRdm() {
  int16x8_t Acc = vdupq_n_s16(100);
  const int16x8_t A = vdupq_n_s16(0x4000), B = vdupq_n_s16(0x4000); // 0.5 * 0.5 in Q15 = 0x2000
  asm volatile("sqrdmlah %0.8h, %1.8h, %2.8h" : "+w"(Acc) : "w"(A), "w"(B));
  return vgetq_lane_s16(Acc, 0) == 100 + 0x2000;
}

// The pointer-authentication hint forms are NOPs on a CPU without it, or with the key disabled by the kernel.
bool PointerSigned() {
  register uint64_t X17 asm("x17") = 0x0000'0012'3456'7000ULL;
  register uint64_t X16 asm("x16") = 0x42;
  const uint64_t Before = X17;
  asm volatile("hint #8" : "+r"(X17) : "r"(X16)); // pacia1716
  const bool Signed = X17 != Before;
  asm volatile("hint #12" : "+r"(X17) : "r"(X16)); // autia1716
  return Signed;
}

// FPCR.AH (bit 1) is RES0 without FEAT_AFP, so it reads back as 0 there: no trap either way.
bool AfpBitSticks() {
  uint64_t Saved, Value;
  asm volatile("mrs %0, fpcr" : "=r"(Saved));
  asm volatile("msr fpcr, %0" : : "r"(Saved | 2));
  asm volatile("mrs %0, fpcr" : "=r"(Value));
  asm volatile("msr fpcr, %0" : : "r"(Saved));
  return (Value & 2) != 0;
}

bool TestCacheMaintenance() {
  alignas(64) static uint8_t Line[64];
  Line[0] = 1;
  asm volatile("dc cvau, %0\n dsb ish\n ic ivau, %0\n dsb ish\n isb" : : "r"(Line) : "memory");
  return true;
}

const Feature BaseFeatures[] = {
  {"crc32", "SupportsCRC", TestCrc},
  {"aes", "SupportsAES", TestAes},
  {"pmull_128", "SupportsPMULL_128Bit", TestPmull},
  {"sha1", "SupportsSHA", TestSha1},
  {"sha256", "SupportsSHA", TestSha256},
  {"lse", "SupportsAtomics", TestLse},
  {"rcpc", "SupportsRCPC", TestRcpc},
  {"dotprod", "SupportsDotProd", TestDotProd},
  {"fp16", "", TestFp16},
  {"rdm", "", TestRdm},
  {"cache_maintenance_el0", "SupportsCacheMaintenanceOps", TestCacheMaintenance},
};

void StepBaseFeatures() {
  for (const auto& F : BaseFeatures) {
    const bool Ok = F.Test();
    Write(Record("cpu", std::string("feature.") + F.Name).Str("fex_field", F.FexField).Bool("executed", true).Bool("correct", Ok));
  }
  uint64_t Tls;
  asm volatile("mrs %0, tpidrro_el0" : "=r"(Tls));
  Write(Record("cpu", "feature.tpidrro_el0").Str("fex_field", "SupportsCPUIndexInTPIDRRO").Hex("value", Tls).Str(
    "notes", "Horizon keeps the thread's TLS pointer here, not a CPU index"));
  Write(Record("cpu", "feature.pauth_hint").Bool("pointer_signed", PointerSigned()).Str("notes", "pacia1716/autia1716 (hint space)"));
  Write(Record("cpu", "feature.afp").Str("fex_field", "SupportsAFP").Bool("fpcr_ah_sticks", AfpBitSticks()));

  // The same checks on every core of the process.
  std::atomic<int> Failures {0};
  RunThreads(Cores.size(), [&](size_t) {
    for (const auto& F : BaseFeatures)
      if (!F.Test()) Failures.fetch_add(1);
  });
  Write(Record("cpu", "feature.all_cores").Int("cores", int64_t(Cores.size())).Int("failures", Failures.load()));
}

// ---- CPU: throughput --------------------------------------------------------------------------------------------

void StepCpuBench() {
  // A chain of dependent adds runs one per cycle, so its rate is the core clock.
  constexpr uint64_t Adds = 10'000'000;
  const Stats Add = Measure(11, Adds, [] {
    uint64_t X = 0;
    for (uint64_t I = 0; I < Adds / 10; ++I)
      asm volatile("add %0, %0, #1\n add %0, %0, #1\n add %0, %0, #1\n add %0, %0, #1\n add %0, %0, #1\n"
                   "add %0, %0, #1\n add %0, %0, #1\n add %0, %0, #1\n add %0, %0, #1\n add %0, %0, #1"
                   : "+r"(X));
    Keep(X);
  });
  Json J = Record("cpu", "dependent_add");
  Put(J, Add).Num("estimated_ghz", 1.0 / Add.Median);
  Write(J.Str("notes", "ns per add; one add per cycle"));

  constexpr size_t Bytes = 1 << 20;
  std::vector<uint8_t> Data(Bytes);
  for (size_t I = 0; I < Bytes; ++I) Data[I] = uint8_t(I * 131 + 7);
  const Stats Hw = Measure(11, Bytes, [&] {
    uint32_t Crc = ~0u;
    for (size_t I = 0; I < Bytes; I += 8) {
      uint64_t V;
      std::memcpy(&V, &Data[I], 8);
      asm volatile("crc32cx %w0, %w0, %x1" : "+r"(Crc) : "r"(V));
    }
    Keep(Crc);
  });
  uint32_t Table[256];
  for (uint32_t I = 0; I < 256; ++I) {
    uint32_t C = I;
    for (int B = 0; B < 8; ++B) C = (C >> 1) ^ (0x82F63B78u & (0u - (C & 1)));
    Table[I] = C;
  }
  const Stats Sw = Measure(11, Bytes, [&] {
    uint32_t Crc = ~0u;
    for (size_t I = 0; I < Bytes; ++I) Crc = Table[(Crc ^ Data[I]) & 0xff] ^ (Crc >> 8);
    Keep(Crc);
  });
  Json C1 = Record("cpu", "crc32c.hardware");
  Write(Put(C1, Hw).Num("gb_per_s", 1.0 / Hw.Median).Str("notes", "ns per byte"));
  Json C2 = Record("cpu", "crc32c.table");
  Write(Put(C2, Sw).Num("gb_per_s", 1.0 / Sw.Median).Str("notes", "ns per byte"));

  constexpr uint64_t Rounds = 1'000'000;
  const Stats Aes = Measure(11, Rounds, [] {
    uint8x16_t S = vdupq_n_u8(1);
    const uint8x16_t K = vdupq_n_u8(2);
    for (uint64_t I = 0; I < Rounds; ++I) asm volatile("aese %0.16b, %1.16b\n aesmc %0.16b, %0.16b" : "+w"(S) : "w"(K));
    KeepV(S);
  });
  Json A = Record("cpu", "aes.round_latency");
  Write(Put(A, Aes).Str("notes", "ns per dependent aese+aesmc"));

  const Stats Pm = Measure(11, Rounds, [] {
    uint64x2_t R = vdupq_n_u64(3);
    for (uint64_t I = 0; I < Rounds; ++I) {
      uint64x2_t T;
      asm volatile("pmull %0.1q, %1.1d, %1.1d" : "=w"(T) : "w"(R));
      R = veorq_u64(R, T);
    }
    Keep(vgetq_lane_u64(R, 0));
  });
  Json P = Record("cpu", "pmull.latency");
  Write(Put(P, Pm).Str("notes", "ns per dependent pmull + eor"));

  constexpr uint64_t Fmas = 1'000'000;
  const Stats Fma = Measure(11, Fmas * 8 * 4, [] {
    float32x4_t A0 = vdupq_n_f32(1), A1 = A0, A2 = A0, A3 = A0, A4 = A0, A5 = A0, A6 = A0, A7 = A0;
    const float32x4_t M = vdupq_n_f32(0.999999f), N = vdupq_n_f32(1e-7f);
    for (uint64_t I = 0; I < Fmas; ++I) {
      asm volatile("fmla %0.4s, %8.4s, %9.4s\n fmla %1.4s, %8.4s, %9.4s\n fmla %2.4s, %8.4s, %9.4s\n fmla %3.4s, %8.4s, %9.4s\n"
                   "fmla %4.4s, %8.4s, %9.4s\n fmla %5.4s, %8.4s, %9.4s\n fmla %6.4s, %8.4s, %9.4s\n fmla %7.4s, %8.4s, %9.4s"
                   : "+w"(A0), "+w"(A1), "+w"(A2), "+w"(A3), "+w"(A4), "+w"(A5), "+w"(A6), "+w"(A7)
                   : "w"(M), "w"(N));
    }
    Keep(vgetq_lane_f32(vaddq_f32(vaddq_f32(A0, A4), vaddq_f32(A1, A7)), 0) + vgetq_lane_f32(vaddq_f32(A2, A3), 1) +
         vgetq_lane_f32(vaddq_f32(A5, A6), 2));
  });
  Json F = Record("cpu", "neon.fmla_throughput");
  Write(Put(F, Fma).Num("gflops", 2.0 / Fma.Median).Str("notes", "ns per float lane (8 independent fmla chains)"));

  // Atomics: one thread, then threads on separate cores on one counter, on one line, and on separate lines.
  alignas(128) static uint64_t Counter[64];
  constexpr uint64_t Atomics = 1'000'000;
  const Stats Lse = Measure(11, Atomics, [] {
    for (uint64_t I = 0; I < Atomics; ++I) {
      uint64_t Old;
      asm volatile("ldaddal %x2, %x0, [%1]" : "=&r"(Old) : "r"(&Counter[0]), "r"(uint64_t(1)) : "memory");
    }
  });
  const Stats Llsc = Measure(11, Atomics, [] {
    for (uint64_t I = 0; I < Atomics; ++I) {
      uint64_t Value;
      uint32_t Failed;
      asm volatile("1: ldaxr %x0, [%2]\n add %x0, %x0, #1\n stlxr %w1, %x0, [%2]\n cbnz %w1, 1b"
                   : "=&r"(Value), "=&r"(Failed)
                   : "r"(&Counter[0])
                   : "memory");
    }
  });
  Json L1 = Record("cpu", "atomic.ldaddal");
  Write(Put(L1, Lse).Str("notes", "ns per atomic add, one thread"));
  Json L2 = Record("cpu", "atomic.ldaxr_stlxr");
  Write(Put(L2, Llsc).Str("notes", "ns per atomic add, one thread"));

  for (const size_t Threads : {size_t(2), size_t(4), size_t(6)}) {
    if (Threads > Cores.size()) break;
    for (const int Spacing : {0, 1, 16}) { // same counter, same line, separate 128-byte lines
      std::memset(Counter, 0, sizeof(Counter));
      StartLine Line(Threads);
      constexpr uint64_t Each = 200'000;
      std::vector<double> Ns(Threads);
      RunThreads(Threads, [&](size_t Index) {
        uint64_t* Target = &Counter[Index * Spacing];
        Line.Wait();
        const uint64_t Start = Tick();
        for (uint64_t I = 0; I < Each; ++I) {
          uint64_t Old;
          asm volatile("ldaddal %x2, %x0, [%1]" : "=&r"(Old) : "r"(Target), "r"(uint64_t(1)) : "memory");
        }
        Ns[Index] = TickNs(Tick() - Start) / double(Each);
      });
      const char* Name = Spacing == 0 ? "atomic.contended_same_word" : Spacing == 1 ? "atomic.false_sharing" : "atomic.separate_lines";
      Json J2 = Record("cpu", Name);
      J2.Raw("config", "{\"threads\":" + std::to_string(Threads) + "}");
      Write(Put(J2, Summarize(Ns)).Str("notes", "ns per ldaddal in each thread"));
    }
  }
}

// ---- Memory -----------------------------------------------------------------------------------------------------

const size_t WorkingSets[] = {16 << 10, 256 << 10, 1 << 20, 4 << 20, 16 << 20, 64 << 20};

void StepMemoryBench() {
  constexpr size_t Largest = 64 << 20;
  auto* Source = static_cast<uint8_t*>(std::aligned_alloc(4096, Largest));
  auto* Destination = static_cast<uint8_t*>(std::aligned_alloc(4096, Largest));
  if (!Source || !Destination) {
    Write(Record("memory", "bandwidth").Str("status", "no memory for 2 x 64 MiB"));
    std::free(Source);
    std::free(Destination);
    return;
  }
  std::memset(Source, 1, Largest);
  std::memset(Destination, 2, Largest);
  for (const size_t Size : WorkingSets) {
    const size_t Repeat = std::max<size_t>(1, (16 << 20) / Size);
    const Stats Read = Measure(7, Size * Repeat, [&] {
      uint64x2_t Sum = vdupq_n_u64(0);
      for (size_t R = 0; R < Repeat; ++R)
        for (size_t I = 0; I < Size; I += 64) {
          const uint64x2_t* P = reinterpret_cast<const uint64x2_t*>(Source + I);
          Sum = vaddq_u64(Sum, vaddq_u64(vaddq_u64(P[0], P[1]), vaddq_u64(P[2], P[3])));
        }
      Keep(vgetq_lane_u64(Sum, 0));
    });
    const Stats Copy = Measure(7, Size * Repeat, [&] {
      for (size_t R = 0; R < Repeat; ++R) std::memcpy(Destination, Source, Size);
      Keep(Destination[Size - 1]);
    });
    const std::string Config = "{\"bytes\":" + std::to_string(Size) + "}";
    Json R1 = Record("memory", "read_bandwidth");
    Write(Put(R1.Raw("config", Config), Read).Num("gb_per_s", 1.0 / Read.Median).Str("notes", "ns per byte"));
    Json R2 = Record("memory", "memcpy_bandwidth");
    Write(Put(R2.Raw("config", Config), Copy).Num("gb_per_s", 1.0 / Copy.Median).Str("notes", "ns per byte"));
  }

  // Latency: a random cycle through 64-byte nodes.
  auto* Nodes = reinterpret_cast<uint64_t*>(Source);
  for (const size_t Size : WorkingSets) {
    const size_t Count = Size / 64;
    std::vector<uint32_t> Order(Count);
    for (size_t I = 0; I < Count; ++I) Order[I] = uint32_t(I);
    uint64_t Seed = 0x9e3779b97f4a7c15ULL;
    for (size_t I = Count - 1; I > 0; --I) {
      Seed ^= Seed << 13;
      Seed ^= Seed >> 7;
      Seed ^= Seed << 17;
      std::swap(Order[I], Order[Seed % (I + 1)]);
    }
    for (size_t I = 0; I < Count; ++I) Nodes[size_t(Order[I]) * 8] = reinterpret_cast<uint64_t>(&Nodes[size_t(Order[(I + 1) % Count]) * 8]);
    constexpr uint64_t Hops = 2'000'000;
    const Stats Chase = Measure(7, Hops, [&] {
      auto* P = reinterpret_cast<uint64_t*>(Nodes[size_t(Order[0]) * 8]);
      for (uint64_t I = 0; I < Hops; ++I) P = reinterpret_cast<uint64_t*>(*P);
      Keep(P);
    });
    Json J = Record("memory", "pointer_chase");
    Write(Put(J.Raw("config", "{\"bytes\":" + std::to_string(Size) + "}"), Chase).Str("notes", "ns per dependent load"));
  }
  std::free(Source);
  std::free(Destination);

  // Read bandwidth with 1, 2, 4 and 6 cores, 32 MiB each.
  constexpr size_t Each = 32 << 20;
  for (const size_t Threads : {size_t(1), size_t(2), size_t(4), size_t(6)}) {
    if (Threads > Cores.size()) break;
    std::vector<uint8_t*> Buffers(Threads);
    bool Ok = true;
    for (auto& B : Buffers) {
      B = static_cast<uint8_t*>(std::aligned_alloc(4096, Each));
      if (B) std::memset(B, 3, Each);
      else Ok = false;
    }
    if (Ok) {
      StartLine Line(Threads);
      std::vector<double> Ns(Threads);
      RunThreads(Threads, [&](size_t Index) {
        Line.Wait();
        const uint64_t Start = Tick();
        uint64x2_t Sum = vdupq_n_u64(0);
        for (int Pass = 0; Pass < 4; ++Pass)
          for (size_t I = 0; I < Each; I += 64) {
            const uint64x2_t* P = reinterpret_cast<const uint64x2_t*>(Buffers[Index] + I);
            Sum = vaddq_u64(Sum, vaddq_u64(vaddq_u64(P[0], P[1]), vaddq_u64(P[2], P[3])));
          }
        Keep(vgetq_lane_u64(Sum, 1));
        Ns[Index] = TickNs(Tick() - Start);
      });
      const double Slowest = *std::max_element(Ns.begin(), Ns.end());
      Json J = Record("memory", "read_bandwidth_cores");
      J.Raw("config", "{\"threads\":" + std::to_string(Threads) + ",\"bytes_each\":" + std::to_string(Each) + "}");
      Write(J.Num("total_gb_per_s", double(Threads) * Each * 4 / Slowest).Num("slowest_ms", Slowest / 1e6));
    }
    for (auto* B : Buffers) std::free(B);
  }
}

// Address space for the mapping and IPC buffer tests, after the first GiB of the alias region (the launcher's arena
// layout, host/HostArena.cpp).
uint8_t* AliasWindow(size_t Size) {
  static uint8_t* Window {};
  static size_t WindowSize {};
  if (Window && WindowSize >= Size) return Window;
  const uint64_t Alias = Info(InfoType_AliasRegionAddress), AliasSize = Info(InfoType_AliasRegionSize);
  const uint64_t Start = (Alias + (1ULL << 30) + 0x1fffff) & ~0x1fffffULL;
  if (Alias == ~0ULL || Start + Size > Alias + AliasSize) return nullptr;
  virtmemLock();
  const auto* Reservation = virtmemAddReservation(reinterpret_cast<void*>(Start), Size);
  virtmemUnlock();
  if (!Reservation) return nullptr;
  Window = reinterpret_cast<uint8_t*>(Start);
  WindowSize = Size;
  return Window;
}

void StepMapping() {
  uint8_t* Window = AliasWindow(64 << 20);
  if (!Window) {
    Write(Record("memory", "map_physical").Str("status", "no alias window"));
  } else {
    for (const size_t Size : {size_t(4096), size_t(64 << 10), size_t(2 << 20), size_t(16 << 20)}) {
      std::vector<double> Map, Touch, Unmap;
      Result Status = 0;
      for (int I = 0; I < 20 && R_SUCCEEDED(Status); ++I) {
        uint64_t T0 = Tick();
        Status = svcMapPhysicalMemory(Window, Size);
        if (R_FAILED(Status)) break;
        uint64_t T1 = Tick();
        for (size_t Offset = 0; Offset < Size; Offset += 4096) Window[Offset] = 1;
        uint64_t T2 = Tick();
        Status = svcUnmapPhysicalMemory(Window, Size);
        uint64_t T3 = Tick();
        Map.push_back(TickNs(T1 - T0));
        Touch.push_back(TickNs(T2 - T1) / double(Size / 4096));
        Unmap.push_back(TickNs(T3 - T2));
      }
      const std::string Config = "{\"bytes\":" + std::to_string(Size) + "}";
      Json J = Record("memory", "map_physical");
      J.Raw("config", Config).Str("result", ResultText(Status)).Bool("ok", R_SUCCEEDED(Status));
      if (!Map.empty()) {
        const Stats M = Summarize(Map), T = Summarize(Touch), U = Summarize(Unmap);
        Put(J, M).Num("unmap_median_ns", U.Median).Num("unmap_p95_ns", U.P95).Num("touch_ns_per_page", T.Median);
      }
      Write(J.Str("notes", "svcMapPhysicalMemory in the alias region; ns per map"));
    }
  }

  auto* Page = static_cast<uint8_t*>(std::aligned_alloc(4096, 4096));
  Page[0] = 1;
  std::vector<double> Protect;
  Result Status = 0;
  for (int I = 0; I < 200 && R_SUCCEEDED(Status); ++I) {
    const uint64_t T0 = Tick();
    Status = svcSetMemoryPermission(Page, 4096, Perm_R);
    if (R_SUCCEEDED(Status)) Status = svcSetMemoryPermission(Page, 4096, Perm_Rw);
    Protect.push_back(TickNs(Tick() - T0) / 2);
  }
  Json P = Record("memory", "set_memory_permission");
  Write(Put(P, Summarize(Protect)).Str("result", ResultText(Status)).Str("notes", "ns per svcSetMemoryPermission on a 4 KiB heap page"));
  std::free(Page);

  constexpr uint64_t Queries = 10'000;
  const Stats Query = Measure(11, Queries, [] {
    MemoryInfo M {};
    u32 PageInfo {};
    for (uint64_t I = 0; I < Queries; ++I) svcQueryMemory(&M, &PageInfo, reinterpret_cast<uint64_t>(&M));
  });
  Json Q = Record("memory", "query_memory");
  Write(Put(Q, Query).Str("notes", "ns per svcQueryMemory"));

  // svcMapMemory: an alias of heap memory in the stack region.
  constexpr size_t AliasBytes = 2 << 20;
  auto* Heap = static_cast<uint8_t*>(std::aligned_alloc(4096, AliasBytes));
  std::memset(Heap, 5, AliasBytes);
  virtmemLock();
  void* Target = virtmemFindStack(AliasBytes, 0x4000);
  const auto* Reservation = Target ? virtmemAddReservation(Target, AliasBytes) : nullptr;
  virtmemUnlock();
  std::vector<double> MapMemory;
  Status = Target ? 0 : MAKERESULT(Module_Libnx, LibnxError_OutOfMemory);
  for (int I = 0; I < 20 && Reservation && R_SUCCEEDED(Status); ++I) {
    const uint64_t T0 = Tick();
    Status = svcMapMemory(Target, Heap, AliasBytes);
    if (R_FAILED(Status)) break;
    Keep(static_cast<volatile uint8_t*>(Target)[100]);
    Status = svcUnmapMemory(Target, Heap, AliasBytes);
    MapMemory.push_back(TickNs(Tick() - T0));
  }
  if (Reservation) {
    virtmemLock();
    virtmemRemoveReservation(const_cast<VirtmemReservation*>(Reservation));
    virtmemUnlock();
  }
  std::free(Heap);
  Json M = Record("memory", "map_memory_alias");
  Write(Put(M, Summarize(MapMemory)).Str("result", ResultText(Status)).Str("notes", "ns per svcMapMemory + svcUnmapMemory of 2 MiB heap"));
}

// ---- JIT code publishing ----------------------------------------------------------------------------------------

void StepJit() {
  Jit Code {};
  uint64_t T0 = Tick();
  Result Status = jitCreate(&Code, 1 << 20);
  const double CreateNs = TickNs(Tick() - T0);
  Json C = Record("jit", "create");
  Write(C.Str("result", ResultText(Status)).Num("ns", CreateNs).Raw("config", "{\"bytes\":1048576}"));
  if (R_FAILED(Status)) return;
  auto* Rw = static_cast<uint32_t*>(jitGetRwAddr(&Code));
  auto* Rx = reinterpret_cast<int (*)()>(jitGetRxAddr(&Code));

  // Correctness: publish "mov w0, #42; ret", call it, rewrite the immediate, publish again, call again.
  jitTransitionToWritable(&Code);
  Rw[0] = 0x52800540; // mov w0, #42
  Rw[1] = 0xd65f03c0; // ret
  KaihenJitRange Range {0, 8};
  Result Publish = kaihenJitPublishRanges(&Code, &Range, 1);
  const int First = R_SUCCEEDED(Publish) ? Rx() : -1;
  Rw[0] = 0x52800560; // mov w0, #43
  Publish = kaihenJitPublishRanges(&Code, &Range, 1);
  const int Second = R_SUCCEEDED(Publish) ? Rx() : -1;
  Write(Record("jit", "publish_and_run").Str("result", ResultText(Publish)).Int("first", First).Int("second", Second).Bool(
    "correct", First == 42 && Second == 43));

  for (const size_t Bytes : {size_t(256), size_t(4096), size_t(65536), size_t(262144)}) {
    std::vector<double> Ns;
    for (int I = 0; I < 50; ++I) {
      for (size_t W = 2; W < Bytes / 4; ++W) Rw[W] = 0xd503201f; // nop
      KaihenJitRange R {0, Bytes};
      const uint64_t Start = Tick();
      Publish = kaihenJitPublishRanges(&Code, &R, 1);
      Ns.push_back(TickNs(Tick() - Start));
      if (R_FAILED(Publish)) break;
    }
    Json J = Record("jit", "publish_range");
    J.Raw("config", "{\"bytes\":" + std::to_string(Bytes) + "}").Str("result", ResultText(Publish));
    Write(Put(J, Summarize(Ns)).Str("notes", "ns per kaihenJitPublishRanges of one range"));
  }
  // Sixteen 256-byte ranges in one request against sixteen requests.
  {
    KaihenJitRange Ranges[16];
    for (int I = 0; I < 16; ++I) Ranges[I] = {size_t(I) * 4096, 256};
    std::vector<double> One, Many;
    for (int I = 0; I < 50; ++I) {
      uint64_t Start = Tick();
      kaihenJitPublishRanges(&Code, Ranges, 16);
      One.push_back(TickNs(Tick() - Start));
      Start = Tick();
      for (auto& R : Ranges) kaihenJitPublishRanges(&Code, &R, 1);
      Many.push_back(TickNs(Tick() - Start));
    }
    Json A = Record("jit", "publish_16_ranges_one_request");
    Write(Put(A, Summarize(One)));
    Json B = Record("jit", "publish_16_ranges_16_requests");
    Write(Put(B, Summarize(Many)));
  }
  std::vector<double> Transition;
  for (int I = 0; I < 50; ++I) {
    const uint64_t Start = Tick();
    jitTransitionToExecutable(&Code);
    jitTransitionToWritable(&Code);
    Transition.push_back(TickNs(Tick() - Start));
  }
  Json T = Record("jit", "transition_pair");
  Write(Put(T, Summarize(Transition)).Str("notes", "jitTransitionToExecutable + jitTransitionToWritable"));
  T0 = Tick();
  Status = jitClose(&Code);
  Write(Record("jit", "close").Str("result", ResultText(Status)).Num("ns", TickNs(Tick() - T0)));
}

// ---- Threads and system calls -----------------------------------------------------------------------------------

void StepThreads() {
  std::vector<double> Create;
  for (int I = 0; I < 50; ++I) {
    const uint64_t Start = Tick();
    Thread T {};
    if (R_FAILED(threadCreate(&T, [](void*) {}, nullptr, nullptr, 64 * 1024, Priority, Cores.size() > 1 ? Cores[1] : -2))) break;
    threadStart(&T);
    threadWaitForExit(&T);
    threadClose(&T);
    Create.push_back(TickNs(Tick() - Start));
  }
  Json C = Record("threads", "create_start_join");
  Write(Put(C, Summarize(Create)));

  Mutex Lock;
  mutexInit(&Lock);
  constexpr uint64_t Locks = 1'000'000;
  const Stats Uncontended = Measure(11, Locks, [&] {
    for (uint64_t I = 0; I < Locks; ++I) {
      mutexLock(&Lock);
      mutexUnlock(&Lock);
    }
  });
  Json M = Record("threads", "mutex_uncontended");
  Write(Put(M, Uncontended).Str("notes", "ns per lock + unlock"));

  constexpr uint64_t Calls = 20'000;
  const Stats Core = Measure(11, Calls, [] {
    for (uint64_t I = 0; I < Calls; ++I) Keep(svcGetCurrentProcessorNumber());
  });
  Json S1 = Record("syscalls", "svc.get_current_processor_number");
  Write(Put(S1, Core));
  const Stats GetInfo = Measure(11, Calls, [] {
    for (uint64_t I = 0; I < Calls; ++I) Keep(Info(InfoType_UsedMemorySize));
  });
  Json S2 = Record("syscalls", "svc.get_info_used_memory");
  Write(Put(S2, GetInfo));
  const Stats Yield = Measure(11, Calls, [] {
    for (uint64_t I = 0; I < Calls; ++I) svcSleepThread(0);
  });
  Json S3 = Record("syscalls", "svc.sleep_thread_0");
  Write(Put(S3, Yield).Str("notes", "yield without migration, nothing else runnable on the core"));

  // Sleep accuracy: requested 50 us, 1 ms and 10 ms.
  for (const int64_t Request : {int64_t(50'000), int64_t(1'000'000), int64_t(10'000'000)}) {
    std::vector<double> Slept;
    for (int I = 0; I < (Request >= 10'000'000 ? 30 : 100); ++I) {
      const uint64_t Start = Tick();
      svcSleepThread(Request);
      Slept.push_back(TickNs(Tick() - Start));
    }
    Json J = Record("threads", "sleep_accuracy");
    Write(Put(J.Raw("config", "{\"requested_ns\":" + std::to_string(Request) + "}"), Summarize(Slept)));
  }

  // Wake latency: two threads take turns through a condition variable (address arbiter), on one core and on two.
  for (const bool SameCore : {true, false}) {
    if (!SameCore && Cores.size() < 3) break;
    Mutex PingLock;
    CondVar Turn;
    mutexInit(&PingLock);
    condvarInit(&Turn);
    int Whose = 0;
    constexpr int Rounds = 5000;
    const std::vector<int> Saved = Cores;
    Cores = SameCore ? std::vector<int> {Saved[1], Saved[1]} : std::vector<int> {Saved[1], Saved[2]};
    uint64_t Start = 0, End = 0;
    RunThreads(2, [&](size_t Index) {
      if (Index == 0) Start = Tick();
      for (int R = 0; R < Rounds; ++R) {
        mutexLock(&PingLock);
        while (Whose != int(Index)) condvarWait(&Turn, &PingLock);
        Whose = 1 - int(Index);
        condvarWakeOne(&Turn);
        mutexUnlock(&PingLock);
      }
      if (Index == 0) End = Tick();
    });
    Cores = Saved;
    Json J = Record("threads", SameCore ? "condvar_ping_pong.same_core" : "condvar_ping_pong.two_cores");
    Write(J.Num("ns_per_round_trip", TickNs(End - Start) / Rounds));
  }

  // Cache-line ping-pong without the kernel: two cores take turns on one atomic.
  if (Cores.size() >= 3) {
    std::atomic<int> Ball {0};
    constexpr int Rounds = 200'000;
    const std::vector<int> Saved = Cores;
    Cores = {Saved[1], Saved[2]};
    uint64_t Start = 0, End = 0;
    RunThreads(2, [&](size_t Index) {
      if (Index == 0) Start = Tick();
      for (int R = 0; R < Rounds; ++R) {
        while (Ball.load(std::memory_order_acquire) % 2 != int(Index)) {}
        Ball.fetch_add(1, std::memory_order_release);
      }
      if (Index == 0) End = Tick();
    });
    Cores = Saved;
    Write(Record("threads", "atomic_ping_pong.two_cores").Num("ns_per_round_trip", TickNs(End - Start) / Rounds));
  }

  // Core scaling: the same fixed work on 1..6 cores at once.
  for (const size_t Threads : {size_t(1), size_t(2), size_t(4), size_t(6)}) {
    if (Threads > Cores.size()) break;
    StartLine Line(Threads);
    std::vector<double> Ns(Threads);
    RunThreads(Threads, [&](size_t Index) {
      Line.Wait();
      const uint64_t Start = Tick();
      uint64_t X = Index;
      for (uint64_t I = 0; I < 50'000'000; ++I) asm volatile("add %0, %0, #3\n eor %0, %0, %0, lsr #7" : "+r"(X));
      Keep(X);
      Ns[Index] = TickNs(Tick() - Start);
    });
    Json J = Record("threads", "core_scaling");
    Write(Put(J.Raw("config", "{\"threads\":" + std::to_string(Threads) + "}"), Summarize(Ns)).Str("notes", "ns per thread for fixed work"));
  }
}

// ---- SD card IPC ------------------------------------------------------------------------------------------------

struct Path {
  char Text[FS_MAX_PATH] {};
  Path(const char* Format, ...) __attribute__((format(printf, 2, 3))) {
    va_list Args;
    va_start(Args, Format);
    std::vsnprintf(Text, sizeof(Text), Format, Args);
    va_end(Args);
  }
  operator const char*() const {
    return Text;
  }
};

void ResetScratch() {
  // Non-ASCII names Horizon does not list, left by an interrupted run, would make the recursive delete fail.
  fsFsDeleteFile(&Sd, Path("%s/\xc3\xa9-form", Scratch));
  fsFsDeleteFile(&Sd, Path("%s/e\xcc\x81-form", Scratch));
  fsFsDeleteDirectoryRecursively(&Sd, Scratch);
  fsFsCreateDirectory(&Sd, "/fex");
  fsFsCreateDirectory(&Sd, "/fex/perf");
  fsFsCreateDirectory(&Sd, Scratch);
}

const size_t TransferSizes[] = {4 << 10, 16 << 10, 64 << 10, 128 << 10, 256 << 10, 512 << 10, 1 << 20, 2 << 20, 4 << 20, 8 << 20};
constexpr size_t SeqFileBytes = 32 << 20;

void StepSdSequential() {
  ResetScratch();
  auto* Buffer = static_cast<uint8_t*>(std::aligned_alloc(4096, 8 << 20));
  for (size_t I = 0; I < (8 << 20); ++I) Buffer[I] = uint8_t(I * 7);
  const Path File("%s/seq.bin", Scratch);
  for (const size_t Transfer : TransferSizes) {
    const size_t Total = Transfer < (64 << 10) ? 8 << 20 : SeqFileBytes;
    fsFsDeleteFile(&Sd, File);
    fsFsCreateFile(&Sd, File, 0, 0);
    FsFile F {};
    Result Status = fsFsOpenFile(&Sd, File, FsOpenMode_Write | FsOpenMode_Append, &F);
    std::vector<double> Calls;
    const uint64_t Start = Tick();
    for (size_t Offset = 0; R_SUCCEEDED(Status) && Offset < Total; Offset += Transfer) {
      const uint64_t T0 = Tick();
      Status = fsFileWrite(&F, s64(Offset), Buffer, Transfer, FsWriteOption_None);
      Calls.push_back(TickNs(Tick() - T0));
    }
    const uint64_t FlushStart = Tick();
    if (R_SUCCEEDED(Status)) Status = fsFileFlush(&F);
    const uint64_t End = Tick();
    fsFileClose(&F);
    Json J = Record("fs", "sd.sequential_write");
    J.Raw("config", "{\"transfer_bytes\":" + std::to_string(Transfer) + ",\"total_bytes\":" + std::to_string(Total) + "}");
    Put(J, Summarize(Calls)).Str("result", ResultText(Status)).Num("mb_per_s", double(Total) / TickNs(End - Start) * 1e3);
    Write(J.Num("flush_ms", TickNs(End - FlushStart) / 1e6).Str("notes", "per-call ns; throughput includes the final flush"));
  }
  // The last loop left a full 32 MiB file. Read it with every transfer size, the 1 MiB one twice.
  for (const size_t Transfer : TransferSizes) {
    for (int Pass = 1; Pass <= (Transfer == (1 << 20) ? 2 : 1); ++Pass) {
      const size_t Total = Transfer < (64 << 10) ? 8 << 20 : SeqFileBytes;
      FsFile F {};
      Result Status = fsFsOpenFile(&Sd, File, FsOpenMode_Read, &F);
      std::vector<double> Calls;
      const uint64_t Start = Tick();
      for (size_t Offset = 0; R_SUCCEEDED(Status) && Offset < Total; Offset += Transfer) {
        u64 Got {};
        const uint64_t T0 = Tick();
        Status = fsFileRead(&F, s64(Offset), Buffer, Transfer, FsReadOption_None, &Got);
        Calls.push_back(TickNs(Tick() - T0));
      }
      const uint64_t End = Tick();
      fsFileClose(&F);
      Json J = Record("fs", "sd.sequential_read");
      J.Raw("config", "{\"transfer_bytes\":" + std::to_string(Transfer) + ",\"total_bytes\":" + std::to_string(Total) +
                        ",\"pass\":" + std::to_string(Pass) + "}");
      Put(J, Summarize(Calls)).Str("result", ResultText(Status)).Num("mb_per_s", double(Total) / TickNs(End - Start) * 1e3);
      Write(J.Str("notes", "the host may cache the file; the cache is not controlled"));
    }
  }

  // Random 4 KiB reads, aligned and unaligned.
  for (const size_t Misalign : {size_t(0), size_t(123)}) {
    FsFile F {};
    Result Status = fsFsOpenFile(&Sd, File, FsOpenMode_Read, &F);
    std::vector<double> Calls;
    uint64_t Seed = 12345;
    for (int I = 0; I < 500 && R_SUCCEEDED(Status); ++I) {
      Seed = Seed * 6364136223846793005ULL + 1442695040888963407ULL;
      const s64 Offset = s64(((Seed >> 33) % (SeqFileBytes / 4096 - 1)) * 4096 + Misalign);
      u64 Got {};
      const uint64_t T0 = Tick();
      Status = fsFileRead(&F, Offset, Buffer, 4096, FsReadOption_None, &Got);
      Calls.push_back(TickNs(Tick() - T0));
    }
    fsFileClose(&F);
    Json J = Record("fs", "sd.random_read_4k");
    Write(Put(J.Raw("config", "{\"misalign\":" + std::to_string(Misalign) + "}"), Summarize(Calls)).Str("result", ResultText(Status)));
  }
  std::free(Buffer);
}

// Which memory the fs service takes as an IPC buffer, and at what speed. The launcher copies guest data through a
// 64 KiB heap buffer because arena memory (svcMapPhysicalMemory) is rejected with 2001-0106.
void TryBuffer(const char* Kind, uint8_t* Buffer, size_t Transfer, const char* Notes = "") {
  const Path File("%s/seq.bin", Scratch);
  const Path Out("%s/state.bin", Scratch);
  FsFile F {};
  Result Status = fsFsOpenFile(&Sd, File, FsOpenMode_Read, &F);
  std::vector<double> Calls;
  for (int I = 0; I < 16 && R_SUCCEEDED(Status); ++I) {
    u64 Got {};
    const uint64_t T0 = Tick();
    Status = fsFileRead(&F, s64(I) * s64(Transfer), Buffer, Transfer, FsReadOption_None, &Got);
    Calls.push_back(TickNs(Tick() - T0));
  }
  fsFileClose(&F);
  const Result ReadStatus = Status;
  fsFsDeleteFile(&Sd, Out);
  fsFsCreateFile(&Sd, Out, 0, 0);
  Status = fsFsOpenFile(&Sd, Out, FsOpenMode_Write | FsOpenMode_Append, &F);
  std::vector<double> Writes;
  for (int I = 0; I < 16 && R_SUCCEEDED(Status); ++I) {
    const uint64_t T0 = Tick();
    Status = fsFileWrite(&F, s64(I) * s64(Transfer), Buffer, Transfer, FsWriteOption_None);
    Writes.push_back(TickNs(Tick() - T0));
  }
  fsFileClose(&F);
  Json J = Record("ipc", "fs_buffer_state");
  J.Raw("config", std::string("{\"buffer\":\"") + Kind + "\",\"transfer_bytes\":" + std::to_string(Transfer) + "}");
  J.Str("read_result", ResultText(ReadStatus)).Str("write_result", ResultText(Status));
  const Stats R = Summarize(Calls), W = Summarize(Writes);
  if (R_SUCCEEDED(ReadStatus)) J.Num("read_median_ns", R.Median).Num("read_mb_per_s", double(Transfer) / R.Median * 1e3);
  if (R_SUCCEEDED(Status)) J.Num("write_median_ns", W.Median).Num("write_mb_per_s", double(Transfer) / W.Median * 1e3);
  Write(J.Str("notes", Notes));
}

void StepSdBufferStates() {
  for (const size_t Transfer : {size_t(64 << 10), size_t(1 << 20)}) {
    auto* Heap = static_cast<uint8_t*>(std::aligned_alloc(4096, Transfer + 4096));
    TryBuffer("heap_page_aligned", Heap, Transfer);
    TryBuffer("heap_plus_1", Heap + 1, Transfer);
    TryBuffer("heap_plus_64", Heap + 64, Transfer);
    std::free(Heap);

    // Thread stack memory.
    const std::vector<int> Saved = Cores;
    Cores = {Saved[0]};
    RunThreads(1, [Transfer](size_t) {
      alignas(4096) uint8_t Local[1 << 20];
      TryBuffer("thread_stack", Local, Transfer);
    }, 2 << 20);
    Cores = Saved;

    // The launcher's guest arena kind: physical memory mapped into the alias region.
    if (uint8_t* Window = AliasWindow(64 << 20)) {
      const Result Status = svcMapPhysicalMemory(Window, 2 << 20);
      if (R_SUCCEEDED(Status)) {
        TryBuffer("alias_physical", Window, Transfer, "the launcher's guest arena memory");
        svcUnmapPhysicalMemory(Window, 2 << 20);
      } else {
        Write(Record("ipc", "fs_buffer_state").Str("buffer", "alias_physical").Str("map_result", ResultText(Status)));
      }
    }

    // Heap memory aliased into the stack region with svcMapMemory.
    auto* Source = static_cast<uint8_t*>(std::aligned_alloc(4096, 2 << 20));
    virtmemLock();
    void* Target = virtmemFindStack(2 << 20, 0x4000);
    const auto* Reservation = Target ? virtmemAddReservation(Target, 2 << 20) : nullptr;
    virtmemUnlock();
    if (Reservation && R_SUCCEEDED(svcMapMemory(Target, Source, 2 << 20))) {
      TryBuffer("map_memory_alias", static_cast<uint8_t*>(Target), Transfer, "heap aliased with svcMapMemory");
      svcUnmapMemory(Target, Source, 2 << 20);
    }
    if (Reservation) {
      virtmemLock();
      virtmemRemoveReservation(const_cast<VirtmemReservation*>(Reservation));
      virtmemUnlock();
    }
    std::free(Source);

    // The JIT's writable view (code memory).
    Jit Code {};
    if (R_SUCCEEDED(jitCreate(&Code, 2 << 20))) {
      jitTransitionToWritable(&Code);
      TryBuffer("jit_writable_view", static_cast<uint8_t*>(jitGetRwAddr(&Code)), Transfer);
      jitClose(&Code);
    }
  }
}

void StepSdSmallFiles() {
  ResetScratch();
  constexpr int Count = 200;
  std::vector<uint8_t> Data(4096, 0x5a);
  std::vector<double> Create, Hit, Miss, OpenRead, Delete, OpenClose, Flush, FlushOption, Rename;
  Result Status = 0;
  for (int I = 0; I < Count; ++I) {
    const Path Name("%s/small%04d.bin", Scratch, I);
    const uint64_t T0 = Tick();
    Status = fsFsCreateFile(&Sd, Name, 0, 0);
    FsFile F {};
    if (R_SUCCEEDED(Status)) Status = fsFsOpenFile(&Sd, Name, FsOpenMode_Write | FsOpenMode_Append, &F);
    if (R_SUCCEEDED(Status)) {
      Status = fsFileWrite(&F, 0, Data.data(), Data.size(), FsWriteOption_None);
      fsFileClose(&F);
    }
    Create.push_back(TickNs(Tick() - T0));
    if (R_FAILED(Status)) break;
  }
  for (int I = 0; I < Count; ++I) {
    FsDirEntryType Type {};
    const Path Name("%s/small%04d.bin", Scratch, I);
    const Path Missing("%s/missing%04d.bin", Scratch, I);
    uint64_t T0 = Tick();
    fsFsGetEntryType(&Sd, Name, &Type);
    Hit.push_back(TickNs(Tick() - T0));
    T0 = Tick();
    fsFsGetEntryType(&Sd, Missing, &Type);
    Miss.push_back(TickNs(Tick() - T0));
    T0 = Tick();
    FsFile F {};
    if (R_SUCCEEDED(fsFsOpenFile(&Sd, Name, FsOpenMode_Read, &F))) {
      u64 Got {};
      fsFileRead(&F, 0, Data.data(), Data.size(), FsReadOption_None, &Got);
      fsFileClose(&F);
    }
    OpenRead.push_back(TickNs(Tick() - T0));
  }
  std::vector<double> List;
  std::vector<FsDirectoryEntry> Entries(64);
  int Listed = 0;
  for (int Pass = 0; Pass < 5; ++Pass) {
    const uint64_t T0 = Tick();
    FsDir D {};
    Listed = 0;
    if (R_SUCCEEDED(fsFsOpenDirectory(&Sd, Scratch, FsDirOpenMode_ReadFiles | FsDirOpenMode_ReadDirs, &D))) {
      s64 Got = 0;
      while (R_SUCCEEDED(fsDirRead(&D, &Got, Entries.size(), Entries.data())) && Got > 0) Listed += int(Got);
      fsDirClose(&D);
    }
    List.push_back(TickNs(Tick() - T0));
  }
  {
    const Path Name("%s/small0000.bin", Scratch);
    for (int I = 0; I < 200; ++I) {
      const uint64_t T0 = Tick();
      FsFile F {};
      if (R_SUCCEEDED(fsFsOpenFile(&Sd, Name, FsOpenMode_Read, &F))) fsFileClose(&F);
      OpenClose.push_back(TickNs(Tick() - T0));
    }
    FsFile F {};
    if (R_SUCCEEDED(fsFsOpenFile(&Sd, Name, FsOpenMode_Write, &F))) {
      for (int I = 0; I < 50; ++I) {
        uint64_t T0 = Tick();
        fsFileWrite(&F, 0, Data.data(), Data.size(), FsWriteOption_None);
        fsFileFlush(&F);
        Flush.push_back(TickNs(Tick() - T0));
        T0 = Tick();
        fsFileWrite(&F, 0, Data.data(), Data.size(), FsWriteOption_Flush);
        FlushOption.push_back(TickNs(Tick() - T0));
      }
      fsFileClose(&F);
    }
    const Path Other("%s/renamed.bin", Scratch);
    for (int I = 0; I < 100; ++I) {
      const uint64_t T0 = Tick();
      fsFsRenameFile(&Sd, I % 2 ? Other : Name, I % 2 ? Name : Other);
      Rename.push_back(TickNs(Tick() - T0));
    }
  }
  for (int I = 0; I < Count; ++I) {
    const Path Name("%s/small%04d.bin", Scratch, I);
    const uint64_t T0 = Tick();
    fsFsDeleteFile(&Sd, Name);
    Delete.push_back(TickNs(Tick() - T0));
  }
  const auto Put2 = [](const char* Probe, const std::vector<double>& V, const char* Notes) {
    Json J = Record("fs", Probe);
    Write(Put(J, Summarize(V)).Str("notes", Notes));
  };
  Put2("sd.create_write_4k_close", Create, "fsFsCreateFile + open + 4 KiB write + close");
  Put2("sd.entry_type_hit", Hit, "fsFsGetEntryType of an existing file");
  Put2("sd.entry_type_miss", Miss, "fsFsGetEntryType of a missing file");
  Put2("sd.open_read_4k_close", OpenRead, "");
  Put2("sd.open_close", OpenClose, "");
  Put2("sd.write_4k_flush", Flush, "fsFileWrite + fsFileFlush");
  Put2("sd.write_4k_flush_option", FlushOption, "fsFileWrite with FsWriteOption_Flush");
  Put2("sd.rename", Rename, "");
  Put2("sd.delete", Delete, "");
  Json L = Record("fs", "sd.list_directory");
  Write(Put(L, Summarize(List)).Int("entries", Listed).Str("result", ResultText(Status)));
}

// How many files, directories and sessions can be open at once. Every handle is closed again.
void StepSdLimits() {
  ResetScratch();
  const Path File("%s/limit.bin", Scratch);
  fsFsCreateFile(&Sd, File, 4096, 0);
  {
    std::vector<FsFile> Files;
    Result Status = 0;
    while (Files.size() < 2048) {
      FsFile F {};
      Status = fsFsOpenFile(&Sd, File, FsOpenMode_Read, &F);
      if (R_FAILED(Status)) break;
      Files.push_back(F);
    }
    for (auto& F : Files) fsFileClose(&F);
    Write(Record("ipc", "limit.open_files").Int("opened", int64_t(Files.size())).Str("stopped_by", ResultText(Status)).Int("cap", 2048));
  }
  {
    std::vector<FsDir> Dirs;
    Result Status = 0;
    while (Dirs.size() < 1024) {
      FsDir D {};
      Status = fsFsOpenDirectory(&Sd, Scratch, FsDirOpenMode_ReadFiles, &D);
      if (R_FAILED(Status)) break;
      Dirs.push_back(D);
    }
    for (auto& D : Dirs) fsDirClose(&D);
    Write(Record("ipc", "limit.open_directories").Int("opened", int64_t(Dirs.size())).Str("stopped_by", ResultText(Status)).Int("cap", 1024));
  }
  {
    std::vector<FsFileSystem> Sessions;
    Result Status = 0;
    while (Sessions.size() < 64) {
      FsFileSystem S {};
      Status = fsOpenSdCardFileSystem(&S);
      if (R_FAILED(Status)) break;
      Sessions.push_back(S);
    }
    for (auto& S : Sessions) fsFsClose(&S);
    Write(Record("ipc", "limit.sd_sessions").Int("opened", int64_t(Sessions.size())).Str("stopped_by", ResultText(Status)).Int("cap", 64));
  }
}

// Names the SD card's exFAT takes: component length, path length, case, reserved characters and Unicode forms.
void StepSdNames() {
  ResetScratch();
  for (const int Length : {64, 128, 200, 255, 256, 300}) {
    const std::string Name(size_t(Length), 'n');
    const Path P("%s/%s", Scratch, Name.c_str());
    const Result Status = fsFsCreateFile(&Sd, P, 0, 0);
    if (R_SUCCEEDED(Status)) fsFsDeleteFile(&Sd, P);
    Write(Record("fs", "sd.name_length").Int("bytes", Length).Str("result", ResultText(Status)).Bool("ok", R_SUCCEEDED(Status)));
  }
  {
    std::string Dir = Scratch;
    Result Status = 0;
    size_t Longest = 0;
    while (Dir.size() + 51 < FS_MAX_PATH - 1) {
      const std::string Next = Dir + "/" + std::string(50, 'd');
      Status = fsFsCreateDirectory(&Sd, Path("%s", Next.c_str()));
      if (R_FAILED(Status)) break;
      Dir = Next;
      Longest = Dir.size();
    }
    Write(Record("fs", "sd.path_length").Int("longest_created", int64_t(Longest)).Str("stopped_by", ResultText(Status)).Int(
      "libnx_path_buffer", FS_MAX_PATH));
  }
  {
    const Path Upper("%s/CaseTest.bin", Scratch), Lower("%s/casetest.bin", Scratch);
    fsFsCreateFile(&Sd, Upper, 0, 0);
    FsDirEntryType Type {};
    const Result Lookup = fsFsGetEntryType(&Sd, Lower, &Type);
    const Result Create = fsFsCreateFile(&Sd, Lower, 0, 0);
    Write(Record("fs", "sd.case").Str("lookup_other_case", ResultText(Lookup)).Str("create_other_case", ResultText(Create)).Bool(
      "case_insensitive", R_SUCCEEDED(Lookup)));
  }
  const char* Names[] = {"colon:name", "star*name", "question?name", "quote\"name", "less<name", "greater>name", "pipe|name",
                         "backslash\\name", "trailing.", "trailing ", " leading", "tab\tname", "e\xcc\x81-decomposed",
                         "\xc3\xa9-composed"};
  for (const char* Name : Names) {
    const Path P("%s/%s", Scratch, Name);
    const Result Status = fsFsCreateFile(&Sd, P, 0, 0);
    FsDirEntryType Type {};
    const Result Lookup = fsFsGetEntryType(&Sd, P, &Type);
    if (R_SUCCEEDED(Status)) fsFsDeleteFile(&Sd, P);
    Write(Record("fs", "sd.name_characters").Str("name", Name).Str("create", ResultText(Status)).Str("lookup", ResultText(Lookup)));
  }
  {
    const Path Composed("%s/\xc3\xa9-form", Scratch), Decomposed("%s/e\xcc\x81-form", Scratch);
    fsFsCreateFile(&Sd, Composed, 0, 0);
    FsDirEntryType Type {};
    const Result Lookup = fsFsGetEntryType(&Sd, Decomposed, &Type);
    Write(Record("fs", "sd.unicode_normalization").Str("decomposed_lookup_of_composed", ResultText(Lookup)).Bool(
      "normalizes", R_SUCCEEDED(Lookup)));
    // Horizon does not list this non-ASCII name, so a recursive delete of the folder fails: delete it by name.
    fsFsDeleteFile(&Sd, Composed);
    fsFsDeleteFile(&Sd, Decomposed);
  }
}

// 1, 2, 4 and 6 threads reading their own 16 MiB file, then all of them the same file.
void StepSdConcurrency() {
  ResetScratch();
  constexpr size_t Bytes = 16 << 20, Transfer = 256 << 10;
  auto* Fill = static_cast<uint8_t*>(std::aligned_alloc(4096, Transfer));
  std::memset(Fill, 0x33, Transfer);
  const size_t Files = std::min<size_t>(6, Cores.size());
  for (size_t I = 0; I < Files; ++I) {
    const Path P("%s/c%zu.bin", Scratch, I);
    fsFsCreateFile(&Sd, P, 0, 0);
    FsFile F {};
    if (R_FAILED(fsFsOpenFile(&Sd, P, FsOpenMode_Write | FsOpenMode_Append, &F))) continue;
    for (size_t Offset = 0; Offset < Bytes; Offset += Transfer) fsFileWrite(&F, s64(Offset), Fill, Transfer, FsWriteOption_None);
    fsFileFlush(&F);
    fsFileClose(&F);
  }
  std::free(Fill);
  for (const bool SameFile : {false, true}) {
    for (const size_t Threads : {size_t(1), size_t(2), size_t(4), size_t(6)}) {
      if (Threads > Files) break;
      StartLine Line(Threads);
      std::vector<double> Ns(Threads);
      std::atomic<int> Errors {0};
      RunThreads(Threads, [&](size_t Index) {
        auto* Buffer = static_cast<uint8_t*>(std::aligned_alloc(4096, Transfer));
        const Path P("%s/c%zu.bin", Scratch, SameFile ? size_t(0) : Index);
        FsFile F {};
        const bool Open = R_SUCCEEDED(fsFsOpenFile(&Sd, P, FsOpenMode_Read, &F));
        Line.Wait();
        const uint64_t Start = Tick();
        for (size_t Offset = 0; Open && Offset < Bytes; Offset += Transfer) {
          u64 Got {};
          if (R_FAILED(fsFileRead(&F, s64(Offset), Buffer, Transfer, FsReadOption_None, &Got))) Errors.fetch_add(1);
        }
        Ns[Index] = TickNs(Tick() - Start);
        if (Open) fsFileClose(&F);
        else Errors.fetch_add(1);
        std::free(Buffer);
      });
      const double Slowest = *std::max_element(Ns.begin(), Ns.end());
      Json J = Record("fs", SameFile ? "sd.concurrent_read_same_file" : "sd.concurrent_read_own_files");
      J.Raw("config", "{\"threads\":" + std::to_string(Threads) + ",\"transfer_bytes\":262144,\"bytes_each\":16777216}");
      Write(J.Num("total_mb_per_s", double(Threads) * Bytes / Slowest * 1e3).Int("errors", Errors.load()));
    }
  }
  fsFsDeleteDirectoryRecursively(&Sd, Scratch);
}

// ---- newlib string functions ------------------------------------------------------------------------------------

const size_t LibcSizes[] = {8, 16, 32, 64, 128, 256, 1 << 10, 4 << 10, 16 << 10, 64 << 10, 256 << 10, 1 << 20, 4 << 20, 16 << 20, 64 << 20};

void StepLibc() {
  constexpr size_t Largest = 64 << 20;
  auto* A = static_cast<uint8_t*>(std::aligned_alloc(4096, Largest + 4096));
  auto* B = static_cast<uint8_t*>(std::aligned_alloc(4096, Largest + 4096));
  if (!A || !B) {
    Write(Record("libc", "memcpy").Str("status", "no memory"));
    std::free(A);
    std::free(B);
    return;
  }
  std::memset(A, 'a', Largest + 4096);
  std::memset(B, 'a', Largest + 4096);
  for (const size_t Align : {size_t(0), size_t(1)}) {
    for (const size_t Size : LibcSizes) {
      // About 16 MiB of work per sample, at least two calls (same as the guest suite).
      const uint64_t Calls = std::max<uint64_t>(2, (16 << 20) / Size);
      uint8_t* Src = A + Align;
      uint8_t* Dst = B + (Align ? 3 : 0);
      const auto Emit = [&](const char* Name, const Stats& S) {
        Json J = Record("libc", Name);
        J.Raw("config", "{\"bytes\":" + std::to_string(Size) + ",\"misalign\":" + std::to_string(Align) + "}");
        Write(Put(J, S).Num("gb_per_s", double(Size) / S.Median).Str("notes", "ns per call, newlib"));
      };
      Emit("memcpy", Measure(5, Calls, [&] {
        for (uint64_t I = 0; I < Calls; ++I) {
          std::memcpy(Dst, Src, Size);
          asm volatile("" : : "r"(Dst) : "memory");
        }
      }));
      Emit("memmove_overlap", Measure(5, Calls, [&] {
        for (uint64_t I = 0; I < Calls; ++I) {
          std::memmove(Dst + 1, Dst, Size - 1);
          asm volatile("" : : "r"(Dst) : "memory");
        }
      }));
      Emit("memset", Measure(5, Calls, [&] {
        for (uint64_t I = 0; I < Calls; ++I) {
          std::memset(Dst, int(I), Size);
          asm volatile("" : : "r"(Dst) : "memory");
        }
      }));
      std::memcpy(Dst, Src, Size);
      Emit("memcmp_equal", Measure(5, Calls, [&] {
        int Sum = 0;
        for (uint64_t I = 0; I < Calls; ++I) {
          Sum += std::memcmp(Dst, Src, Size);
          asm volatile("" : : "r"(Dst) : "memory");
        }
        Keep(Sum);
      }));
      Src[Size - 1] = 0;
      Emit("strlen", Measure(5, Calls, [&] {
        size_t Sum = 0;
        for (uint64_t I = 0; I < Calls; ++I) {
          Sum += std::strlen(reinterpret_cast<const char*>(Src));
          asm volatile("" : : "r"(Src) : "memory");
        }
        Keep(Sum);
      }));
      Src[Size - 1] = 'a';
    }
  }
  std::free(A);
  std::free(B);
}

// ---- Steps that can end the app ---------------------------------------------------------------------------------

uint64_t ReadCntvct() {
  uint64_t V;
  asm volatile("mrs %0, cntvct_el0" : "=r"(V));
  return V;
}

void StepCntvct() {
  const uint64_t Virtual = ReadCntvct(), Physical = ReadCntpct();
  constexpr uint64_t Ops = 100'000;
  const Stats Cost = Measure(11, Ops, [] {
    for (uint64_t I = 0; I < Ops; ++I) Keep(ReadCntvct());
  });
  Json J = Record("cpu", "counter.cntvct");
  Write(Put(J, Cost).Int("virtual_minus_physical", int64_t(Virtual - Physical)).Str("notes", "FEX's RDTSC reads CNTVCT_EL0"));
}

void StepCtr() {
  uint64_t Ctr;
  asm volatile("mrs %0, ctr_el0" : "=r"(Ctr));
  SaveValue("ctr_el0", Ctr);
  Write(Record("cpu", "register.ctr_el0").Hex("value", Ctr).Int("dcache_line_bytes", 4 << ((Ctr >> 16) & 15)).Int(
    "icache_line_bytes", 4 << (Ctr & 15)).Bool("idc", (Ctr >> 28) & 1).Bool("dic", (Ctr >> 29) & 1).Str("fex_field", "DCacheLineLog2"));
}

void StepDczid() {
  uint64_t Dczid;
  asm volatile("mrs %0, dczid_el0" : "=r"(Dczid));
  SaveValue("dczid_el0", Dczid);
  Write(Record("cpu", "register.dczid_el0").Hex("value", Dczid).Bool("zva_prohibited", (Dczid >> 4) & 1).Int("zva_bytes", 4 << (Dczid & 15)));
}

void StepZva() {
  const auto Found = Saved.find("dczid_el0");
  if (Found == Saved.end() || ((Found->second >> 4) & 1)) {
    Write(Record("cpu", "feature.dc_zva").Bool("executed", false).Str("notes", "DCZID_EL0 unknown or DZP set"));
    return;
  }
  const size_t Block = size_t(4) << (Found->second & 15);
  auto* Buffer = static_cast<uint8_t*>(std::aligned_alloc(4096, 1 << 20));
  std::memset(Buffer, 0xff, 1 << 20);
  asm volatile("dc zva, %0" : : "r"(Buffer) : "memory");
  bool Zeroed = true;
  for (size_t I = 0; I < Block; ++I) Zeroed &= Buffer[I] == 0;
  const bool Untouched = Buffer[Block] == 0xff;
  const Stats Zva = Measure(11, 1 << 20, [&] {
    for (size_t I = 0; I < (1 << 20); I += Block) asm volatile("dc zva, %0" : : "r"(Buffer + I) : "memory");
  });
  const Stats Memset = Measure(11, 1 << 20, [&] {
    std::memset(Buffer, 0, 1 << 20);
    asm volatile("" : : "r"(Buffer) : "memory");
  });
  std::free(Buffer);
  Json J = Record("cpu", "feature.dc_zva");
  J.Str("fex_field", "PreferZVAForVZero").Bool("executed", true).Bool("correct", Zeroed && Untouched).Int("block_bytes", int64_t(Block));
  Write(Put(J, Zva).Num("memset_ns_per_byte", Memset.Median).Str("notes", "ns per byte zeroed with dc zva over 1 MiB"));
}

#define READ_SYSREG(Name)                         \
  [] {                                            \
    uint64_t V;                                   \
    asm volatile("mrs %0, " #Name : "=r"(V));     \
    return V;                                     \
  }

void StepIdProbe() {
  const uint64_t Isar0 = READ_SYSREG(id_aa64isar0_el1)();
  SaveValue("id_aa64isar0_el1", Isar0);
  Write(Record("cpu", "register.id_aa64isar0_el1").Hex("value", Isar0).Str("notes", "EL0 can read the ID registers"));
}

void StepIdAll() {
  struct Reg {
    const char* Name;
    uint64_t (*Read)();
  };
  const Reg Regs[] = {
    {"midr_el1", READ_SYSREG(midr_el1)},
    {"mpidr_el1", READ_SYSREG(mpidr_el1)},
    {"revidr_el1", READ_SYSREG(revidr_el1)},
    {"id_aa64isar1_el1", READ_SYSREG(id_aa64isar1_el1)},
    {"id_aa64isar2_el1", READ_SYSREG(s3_0_c0_c6_2)},
    {"id_aa64pfr0_el1", READ_SYSREG(id_aa64pfr0_el1)},
    {"id_aa64pfr1_el1", READ_SYSREG(id_aa64pfr1_el1)},
    {"id_aa64mmfr0_el1", READ_SYSREG(id_aa64mmfr0_el1)},
    {"id_aa64mmfr1_el1", READ_SYSREG(id_aa64mmfr1_el1)},
    {"id_aa64mmfr2_el1", READ_SYSREG(s3_0_c0_c7_2)},
    {"id_aa64zfr0_el1", READ_SYSREG(s3_0_c0_c4_4)},
  };
  for (const auto& R : Regs) {
    const uint64_t V = R.Read();
    SaveValue(R.Name, V);
    Write(Record("cpu", std::string("register.") + R.Name).Hex("value", V));
  }
}

uint64_t Field(const char* Reg, int Shift) {
  return (Saved.at(Reg) >> Shift) & 15;
}

// Instructions the Cortex-A78C may lack. Each test executes the instruction; a missing one ends the app.
bool TestLrcpc2() {
  alignas(16) uint64_t Memory[4] = {1, 2, 3, 4};
  uint64_t Value;
  asm volatile(NEWER_ARCH "ldapur %x0, [%1, #-8]" : "=r"(Value) : "r"(&Memory[2]) : "memory");
  asm volatile(NEWER_ARCH "stlur %x0, [%1, #8]" : : "r"(uint64_t(99)), "r"(&Memory[0]) : "memory");
  return Value == 2 && Memory[1] == 99;
}
bool TestLse2() {
  alignas(16) uint8_t Bytes[32] = {};
  uint32_t Old;
  asm volatile("ldaddal %w2, %w0, [%1]" : "=&r"(Old) : "r"(Bytes + 1), "r"(uint32_t(0x01020304)) : "memory");
  return Bytes[1] == 4 && Bytes[4] == 1 && Old == 0;
}
bool TestJscvt() {
  const double Value = -3.75;
  uint32_t Out;
  asm volatile(NEWER_ARCH "fjcvtzs %w0, %d1" : "=r"(Out) : "w"(Value) : "cc");
  return int32_t(Out) == -3;
}
bool TestFcma() {
  const float In1[4] = {1, 2, 3, 4}, In2[4] = {10, 20, 30, 40};
  float32x4_t A = vld1q_f32(In1);
  const float32x4_t B = vld1q_f32(In2);
  asm volatile(NEWER_ARCH "fcadd %0.4s, %0.4s, %1.4s, #90" : "+w"(A) : "w"(B));
  // #90: real += -imag(B), imag += real(B)
  return vgetq_lane_f32(A, 0) == 1 - 20 && vgetq_lane_f32(A, 1) == 2 + 10;
}
bool TestFlagm() {
  uint64_t Before, After;
  asm volatile("cmp %2, #0\n mrs %0, nzcv\n" NEWER_ARCH "cfinv\n mrs %1, nzcv" : "=r"(Before), "=r"(After) : "r"(uint64_t(0)) : "cc");
  return ((Before ^ After) >> 29 & 1) == 1;
}
bool TestFlagm2() {
  uint64_t After;
  asm volatile("cmp %1, #0\n" NEWER_ARCH "axflag\n xaflag\n mrs %0, nzcv" : "=r"(After) : "r"(uint64_t(0)) : "cc");
  Keep(After);
  return true;
}
bool TestFrintts() {
  const double In = 2.5;
  double Out;
  asm volatile(NEWER_ARCH "frint32x %d0, %d1" : "=w"(Out) : "w"(In));
  return Out == 2.0;
}
bool TestSha3() {
  uint8x16_t A = vdupq_n_u8(1);
  const uint8x16_t B = vdupq_n_u8(2), C = vdupq_n_u8(4);
  asm volatile(NEWER_ARCH "eor3 %0.16b, %0.16b, %1.16b, %2.16b" : "+w"(A) : "w"(B), "w"(C));
  return Equal(A, vdupq_n_u8(7));
}
bool TestI8mm() {
  int32x4_t Acc = vdupq_n_s32(0);
  const int8x16_t A = vdupq_n_s8(1), B = vdupq_n_s8(2);
  asm volatile(NEWER_ARCH "smmla %0.4s, %1.16b, %2.16b" : "+w"(Acc) : "w"(A), "w"(B));
  return vgetq_lane_s32(Acc, 0) == 16;
}
bool TestBf16() {
  float32x4_t Acc = vdupq_n_f32(0);
  const uint16x8_t A = vdupq_n_u16(0x3f80), B = vdupq_n_u16(0x4000); // 1.0, 2.0 in bfloat16
  asm volatile(NEWER_ARCH "bfdot %0.4s, %1.8h, %2.8h" : "+w"(Acc) : "w"(A), "w"(B));
  return vgetq_lane_f32(Acc, 0) == 4.0f;
}
bool TestRng() {
  uint64_t V;
  asm volatile(NEWER_ARCH "mrs %0, rndr" : "=r"(V) : : "cc");
  Keep(V);
  return true;
}
bool TestSve() {
  uint64_t Bytes;
  asm volatile(NEWER_ARCH "rdvl %0, #1" : "=r"(Bytes));
  SaveValue("sve_vector_bytes", Bytes);
  return Bytes >= 16;
}
bool TestCssc() {
  int64_t Out;
  asm volatile(NEWER_ARCH "abs %x0, %x1" : "=r"(Out) : "r"(int64_t(-5)));
  return Out == 5;
}
bool TestMops() {
  char Source[64], Destination[64] = {};
  for (int I = 0; I < 64; ++I) Source[I] = char(I);
  char* D = Destination;
  const char* S = Source;
  uint64_t N = 64;
  asm volatile(NEWER_ARCH "cpyfp [%0]!, [%1]!, %2!\n cpyfm [%0]!, [%1]!, %2!\n cpyfe [%0]!, [%1]!, %2!"
               : "+r"(D), "+r"(S), "+r"(N)
               :
               : "memory", "cc");
  return !std::memcmp(Source, Destination, 64);
}
bool TestEcv() {
  uint64_t V;
  asm volatile(NEWER_ARCH "mrs %0, cntvctss_el0" : "=r"(V));
  return V != 0;
}
bool TestWfxt() {
  const uint64_t Deadline = ReadCntpct() + 100;
  asm volatile(NEWER_ARCH "wfet %0" : : "r"(Deadline));
  return true;
}

struct Risky {
  const char* Step;
  const char* FexField;
  bool (*Test)();
  bool Default;                      // tried without the ID registers and without the speculative sidecar
  const char* Reg;                   // ID register field that reports it
  int Shift;
  uint64_t Minimum;
};

const Risky RiskyFeatures[] = {
  {"feature.lrcpc2", "SupportsTSOImm9", TestLrcpc2, true, "id_aa64isar1_el1", 20, 2},
  {"feature.lse2_unaligned_atomic", "", TestLse2, true, "id_aa64mmfr2_el1", 32, 1},
  {"feature.jscvt", "", TestJscvt, true, "id_aa64isar1_el1", 12, 1},
  {"feature.fcma", "SupportsFCMA", TestFcma, true, "id_aa64isar1_el1", 16, 1},
  {"feature.flagm", "SupportsFlagM", TestFlagm, true, "id_aa64isar0_el1", 52, 1},
  {"feature.flagm2", "SupportsFlagM2", TestFlagm2, false, "id_aa64isar0_el1", 52, 2},
  {"feature.frintts", "SupportsFRINTTS", TestFrintts, false, "id_aa64isar1_el1", 32, 1},
  {"feature.sha3", "", TestSha3, false, "id_aa64isar0_el1", 32, 1},
  {"feature.i8mm", "SupportsI8MM", TestI8mm, false, "id_aa64isar1_el1", 52, 1},
  {"feature.bf16", "SupportsBF16", TestBf16, false, "id_aa64isar1_el1", 44, 1},
  {"feature.rng", "SupportsRAND", TestRng, false, "id_aa64isar0_el1", 60, 1},
  {"feature.sve", "SupportsSVE128", TestSve, false, "id_aa64pfr0_el1", 32, 1},
  {"feature.cssc", "SupportsCSSC", TestCssc, false, "id_aa64isar2_el1", 52, 1},
  {"feature.mops", "SupportsMOPS", TestMops, false, "id_aa64isar2_el1", 16, 1},
  {"feature.ecv", "SupportsECV", TestEcv, false, "id_aa64mmfr0_el1", 60, 1},
  {"feature.wfxt", "SupportsWFXT", TestWfxt, false, "id_aa64isar2_el1", 0, 2},
};

void RunRiskyFeatures() {
  const bool HaveIds = Saved.count("id_aa64isar1_el1") != 0;
  for (const auto& F : RiskyFeatures) {
    if (DoneSteps.count(F.Step) || CrashedSteps.count(F.Step)) continue;
    if (HaveIds && Saved.count(F.Reg)) {
      const uint64_t Value = Field(F.Reg, F.Shift);
      if (Value < F.Minimum) {
        Step(F.Step, [&] {
          Write(Record("cpu", F.Step).Str("fex_field", F.FexField).Bool("executed", false).Bool("present", false).Int(
            "id_field", int64_t(Value)).Str("notes", "absent per ID register, not executed"));
        });
        continue;
      }
    } else if (!F.Default && !Speculative) {
      Step(F.Step, [&] {
        Write(Record("cpu", F.Step).Str("fex_field", F.FexField).Bool("executed", false).Str(
          "notes", "not tried: no ID registers; native.speculative sidecar absent"));
      });
      continue;
    }
    Step(F.Step, [&] {
      const bool Ok = F.Test();
      Json J = Record("cpu", F.Step);
      J.Str("fex_field", F.FexField).Bool("executed", true).Bool("present", true).Bool("correct", Ok);
      if (HaveIds && Saved.count(F.Reg)) J.Int("id_field", int64_t(Field(F.Reg, F.Shift)));
      Write(J);
    });
  }
}

} // namespace

int main() {
  consoleInit(nullptr);
  padConfigureInput(1, HidNpadStyleSet_NpadStandard);
  PadState Pad {};
  padInitializeDefault(&Pad);
  if (!fsdevGetDeviceFileSystem("sdmc")) fsdevMountSdmc();
  mkdir("sdmc:/fex", 0777);
  mkdir("sdmc:/fex/perf", 0777);
  Say("--- FEX Switch 2 %s (EXPERIMENT, M8 Perf 0), commit %s ---", Version, PERF_COMMIT);
  if (FILE* Sidecar = std::fopen(SpeculativePath, "r")) {
    Speculative = true;
    std::fclose(Sidecar);
  }
  LoadProgress();
  const uint64_t Mask = Info(InfoType_CoreMask);
  for (int Core = 0; Core < 64; ++Core)
    if (Mask != ~0ULL && ((Mask >> Core) & 1)) Cores.push_back(Core);
  if (Cores.empty()) Cores.push_back(-2);
  const Result SdStatus = fsOpenSdCardFileSystem(&Sd);
  if (R_FAILED(SdStatus)) Say("fsOpenSdCardFileSystem failed: %s", ResultText(SdStatus).c_str());

  Step("info", StepInfo);
  Step("cpu.counters", StepCounters);
  Step("cpu.base_features", StepBaseFeatures);
  Step("cpu.bench", StepCpuBench);
  Step("memory.bench", StepMemoryBench);
  Step("memory.mapping", StepMapping);
  Step("jit.publish", StepJit);
  Step("threads.bench", StepThreads);
  if (R_SUCCEEDED(SdStatus)) {
    Step("fs.sd_sequential", StepSdSequential);
    Step("ipc.fs_buffer_states", StepSdBufferStates);
    Step("fs.sd_small_files", StepSdSmallFiles);
    Step("ipc.fs_limits", StepSdLimits);
    Step("fs.sd_names", StepSdNames);
    Step("fs.sd_concurrency", StepSdConcurrency);
  }
  Step("libc.newlib", StepLibc);
  // From here on a step can end the app.
  Step("cpu.cntvct", StepCntvct);
  Step("cpu.dczid", StepDczid);
  Step("cpu.ctr_el0", StepCtr);
  Step("cpu.dc_zva", StepZva);
  Step("cpu.id_registers_probe", StepIdProbe);
  if (!Crashed("cpu.id_registers_probe")) Step("cpu.id_registers", StepIdAll);
  RunRiskyFeatures();
  if (R_SUCCEEDED(SdStatus)) {
    fsFsDeleteDirectoryRecursively(&Sd, Scratch);
    fsFsClose(&Sd);
  }

  Append(ProgressPath, "finished");
  Say("--- finished: %zu steps done, %zu crashed. Results: %s. Press + to exit. ---", DoneSteps.size(), CrashedSteps.size(), ResultsPath);
  while (appletMainLoop()) {
    padUpdate(&Pad);
    if (padGetButtonsDown(&Pad) & HidNpadButton_Plus) break;
    consoleUpdate(nullptr);
  }
  consoleExit(nullptr);
  return 0;
}
