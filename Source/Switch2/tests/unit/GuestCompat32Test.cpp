// SPDX-License-Identifier: MIT
// Host checks of the i386 syscall layer (runtime/process/GuestCompat32.h): the number table with the kernel's names, argument
// widening, the register-pair and page-unit rules, the Own/Native routes and the i386 structure layouts.
#include "GuestCompat32.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

#define CHECK(Expression)                                                        \
  do {                                                                           \
    if (!(Expression)) {                                                         \
      std::fprintf(stderr, "FAIL %s:%d %s\n", __FILE__, __LINE__, #Expression);    \
      std::exit(1);                                                              \
    }                                                                            \
  } while (0)

using namespace Switch2Guest::Compat32;

namespace {
void CheckDescriptors() {
  const UserDesc Input {12, 0xab123456, 0xfedcba, Desc32 | DescPages | DescUseable | DescLong};
  const auto Raw = EncodeUserDesc<uint64_t>(Input);
  CHECK(Raw == 0xabdef3123456dcbaULL);
  const auto Decoded = DecodeUserDesc(12, Raw);
  CHECK(Decoded.EntryNumber == 12 && Decoded.BaseAddress == Input.BaseAddress && Decoded.Limit == 0xedcba);
  CHECK(Decoded.Flags == (Desc32 | DescPages | DescUseable));
  CHECK(DecodeUserDesc(12, uint64_t {}).Flags == (DescReadOnly | DescNotPresent));
  CHECK(ValidTLSDesc(Input) && !ValidTLSDesc({12, 1, 0, Desc32 | DescNotPresent}));
  CHECK(!ValidTLSDesc({12, 1, 0, Desc32 | 4}) && !ValidTLSDesc({12, 1, 0, 0}));
  CHECK(EmptyTLSDesc({12, 0, 0, DescLong}) && EmptyTLSDesc({12, 0, 0, DescReadOnly | DescNotPresent | DescLong}));
  CHECK(!EmptyUserDesc({12, 0, 0, 0}) && !EmptyTLSDesc({12, 0, 0, DescUseable}));
  CHECK(!ValidTLSEntry(11) && ValidTLSEntry(12) && ValidTLSEntry(14) && !ValidTLSEntry(15));
  uint64_t TLS[3] {};
  for (int Entry = 12; Entry <= 14; ++Entry) {
    CHECK(FreeTLSEntry(TLS) == Entry);
    TLS[Entry - 12] = Raw;
  }
  CHECK(FreeTLSEntry(TLS) == -3);
  TLS[1] = 0;
  CHECK(FreeTLSEntry(TLS) == 13);

  uint64_t LDT {};
  CHECK(ValidLDTWrite(1, 16) && ValidLDTWrite(0x11, 16) && !ValidLDTWrite(1, 15) && !ValidLDTWrite(2, 16));
  CHECK(DecodeLDTWrite(1, Input, LDT) && !(DecodeUserDesc(12, LDT).Flags & DescUseable));
  CHECK(DecodeLDTWrite(0x11, Input, LDT) && LDT == Raw);
  CHECK(!DecodeLDTWrite(0x11, {8192, 0, 0, 0}, LDT));
  CHECK(!DecodeLDTWrite(1, {8191, 1, 1, DescContents | DescNotPresent}, LDT));
  CHECK(!DecodeLDTWrite(0x11, {8191, 1, 1, DescContents}, LDT));
  CHECK(DecodeLDTWrite(0x11, {8191, 1, 1, DescContents | DescNotPresent}, LDT) && LDT);
  CHECK(DecodeLDTWrite(1, {8191, 0, 0, Desc32}, LDT) && !LDT);
  CHECK(DecodeLDTWrite(0x11, {8191, 0, 0, DescReadOnly | DescNotPresent}, LDT) && !LDT);
  CHECK(DecodeLDTWrite(0x11, {8191, 0, 0, 0}, LDT) && LDT);
  CHECK(LDTReadSize(0, 9, false) == 0 && LDTReadSize(0, 9, true) == 9);
  CHECK(LDTReadSize(0, UINT64_MAX, true) == 65536 && LDTReadSize(0, 0, true) == 0);
  CHECK(LDTReadSize(2, 9, false) == 9 && LDTReadSize(2, 1000, true) == 128);
}

void CheckNames() {
  static_assert(SyscallCount == 472);
  static_assert(SyscallNames.size() == SyscallCount);
  CHECK(!std::strcmp(NameOf(0), "restart_syscall") && !std::strcmp(NameOf(1), "exit") && !std::strcmp(NameOf(3), "read"));
  CHECK(!std::strcmp(NameOf(4), "write") && !std::strcmp(NameOf(11), "execve") && !std::strcmp(NameOf(102), "socketcall"));
  CHECK(!std::strcmp(NameOf(119), "sigreturn") && !std::strcmp(NameOf(120), "clone") && !std::strcmp(NameOf(173), "rt_sigreturn"));
  CHECK(!std::strcmp(NameOf(192), "mmap2") && !std::strcmp(NameOf(195), "stat64") && !std::strcmp(NameOf(243), "set_thread_area"));
  CHECK(!std::strcmp(NameOf(252), "exit_group") && !std::strcmp(NameOf(295), "openat") && !std::strcmp(NameOf(383), "statx"));
  CHECK(!std::strcmp(NameOf(403), "clock_gettime64") && !std::strcmp(NameOf(435), "clone3") && !std::strcmp(NameOf(462), "mseal"));
  CHECK(!std::strcmp(NameOf(471), "rseq_slice_yield"));
  // Numbers the kernel leaves unused have no name; numbers past the table are unknown.
  CHECK(!std::strcmp(NameOf(222), "unknown") && !std::strcmp(NameOf(223), "unknown") && !std::strcmp(NameOf(251), "unknown"));
  CHECK(!std::strcmp(NameOf(472), "unknown") && !std::strcmp(NameOf(~0ULL), "unknown"));
  // Every name is a plain identifier.
  size_t Named = 0;
  for (size_t Number = 0; Number < SyscallCount; ++Number) {
    const auto* Name = SyscallNames[Number];
    CHECK(Name);
    for (const auto* C = Name; *C; ++C) CHECK((*C >= 'a' && *C <= 'z') || (*C >= '0' && *C <= '9') || *C == '_');
    Named += Name[0] != 0;
  }
  CHECK(Named >= 440 && Named <= SyscallCount);
}

void CheckWidening() {
  CHECK(SignExtend32(0xffffffff) == UINT64_MAX && SignExtend32(0x80000000) == 0xffffffff80000000ULL);
  CHECK(SignExtend32(0x7fffffff) == 0x7fffffff && SignExtend32(0xdeadbeef00000005ULL) == 5);
  CHECK(ZeroExtend32(0xffffffff) == 0xffffffffULL && ZeroExtend32(0xdeadbeef00000005ULL) == 5);
  CHECK(Join(0x11223344, 0x55667788) == 0x5566778811223344ULL);
  CHECK(Join(0xffffffffaaaaaaaaULL, 1) == 0x1aaaaaaaaULL); // the upper register bits are ignored
}

void CheckRoutes() {
  const uint64_t Raw[6] {0xffffff9c, 0x08049000, 0x80000, 0xfffffff0, 0x12345678, 0x20};
  // openat: dirfd is an int (AT_FDCWD = -100 arrives sign-extended), flags an int, the rest unsigned.
  auto T = Translate(295, Raw);
  CHECK(T.How == Handling::Native && T.Native == 257 && T.Args[0] == static_cast<uint64_t>(-100) && T.Args[1] == 0x08049000);
  CHECK(T.Args[2] == 0x80000 && T.Args[3] == 0xfffffff0);
  // mmap2 widens the fd and converts the page offset into bytes.
  const uint64_t Map[6] {0, 0x1000, 3, 0x22, 0xffffffff, 0x10};
  T = Translate(192, Map);
  CHECK(T.How == Handling::Native && T.Native == 9 && T.Args[4] == UINT64_MAX && T.Args[5] == 0x10000 && T.Args[1] == 0x1000);
  const uint32_t OldMap[6] {0xf0000000, 0x1000, 3, 0x22, UINT32_MAX, 0x1000};
  uint64_t Mapped[6] {};
  DecodeOldMmap(OldMap, Mapped);
  CHECK(Mapped[0] == 0xf0000000 && Mapped[4] == UINT64_MAX && Mapped[5] == 0x1000);
  // pread64: esi and edi form the 64-bit offset.
  const uint64_t Pread[6] {5, 0x1000, 16, 0x89abcdef, 0x01234567, 0};
  T = Translate(180, Pread);
  CHECK(T.How == Handling::Native && T.Native == 17 && T.Args[3] == 0x0123456789abcdefULL && T.Args[0] == 5 && T.Args[2] == 16);
  const uint64_t Pair[6] {5, 0x11223344, 0x55667788, 0x99aabbcc, 0xddeeff00, 0xffffffff};
  for (const auto Number : {272u, 314u}) {
    T = Translate(Number, Pair);
    CHECK(T.Args[1] == 0x5566778811223344ULL && T.Args[2] == 0xddeeff0099aabbccULL);
  }
  T = Translate(324, Pair);
  CHECK(T.Args[1] == 0x11223344 && T.Args[2] == 0x99aabbcc55667788ULL && T.Args[3] == 0xffffffffddeeff00ULL);
  T = Translate(378, Pair);
  CHECK(T.Args[3] == 0xddeeff0099aabbccULL && T.Args[4] == 0 && T.Args[5] == UINT64_MAX);
  T = Translate(120, Pair);
  CHECK(T.Args[3] == 0xddeeff00 && T.Args[4] == 0x99aabbcc);
  T = Translate(198, Pair);
  CHECK(T.Args[1] == 0x11223344);
  T = Translate(16, Pair);
  CHECK(T.Args[1] == 0x3344 && T.Args[2] == 0x7788);
  // exit_group takes an int status.
  const uint64_t Exit[6] {0xffffffff};
  T = Translate(252, Exit);
  CHECK(T.Native == 231 && T.Args[0] == UINT64_MAX);
  // A 64-bit caller of int 0x80 leaves garbage above bit 31: it is dropped.
  const uint64_t Garbage[6] {0xdeadbeef00000042ULL, 0xcafe000000001000ULL};
  T = Translate(4, Garbage);
  CHECK(T.Native == 1 && T.Args[0] == 0x42 && T.Args[1] == 0x1000);
  // Own calls are marked with the call they resemble; unrouted and out-of-range numbers are not routed.
  CHECK(Translate(195, Raw).How == Handling::Own && Translate(195, Raw).Native == 4);
  CHECK(Translate(197, Raw).How == Handling::Own && Translate(197, Raw).Native == 5);
  CHECK(Translate(300, Raw).How == Handling::Own && Translate(300, Raw).Native == 262);
  CHECK(Translate(174, Raw).How == Handling::Own && Translate(243, Raw).How == Handling::Own && Translate(265, Raw).How == Handling::Own);
  CHECK(Translate(243, Raw).Native == NoNative);
  CHECK(Translate(2, Raw).How == Handling::Native && Translate(2, Raw).Native == 57);
  CHECK(Translate(102, Raw).How == Handling::Native);    // socketcall
  CHECK(Translate(5000, Raw).How == Handling::Unrouted);
  // Every Native route names an x86-64 number below 512; every Own route has a signature.
  size_t Routed = 0;
  for (size_t Number = 0; Number < SyscallCount; ++Number) {
    const auto& Route = Routes[Number];
    if (Route.How == Handling::Unrouted) continue;
    ++Routed;
    CHECK(SyscallNames[Number][0]);
    CHECK(Route.Native < 512 || Route.Native == NoNative);
    CHECK(std::strlen(Route.Signature) <= 6);
    size_t Registers = 0;
    for (const auto* C = Route.Signature; *C; ++C) {
      CHECK(*C == 'i' || *C == 'u' || *C == 'q' || *C == 'w');
      Registers += *C == 'q' ? 2 : 1;
    }
    CHECK(Registers <= 6 && Route.PageUnits < 6);
  }
  CHECK(Routed == 436);
  // Every number left unrouted is one Linux x86-64 answers with -ENOSYS for i386 callers too, or one without a name.
  for (uint32_t Number = 0; Number < SyscallCount; ++Number) {
    if (Routes[Number].How == Handling::Unrouted) CHECK(LinuxEnosys(Number) || !SyscallNames[Number][0]);
  }
  CHECK(Translate(354, Raw).Native == 317 && Translate(275, Raw).Native == 239 && Translate(18, Raw).How == Handling::Own);
  // __old_kernel_stat: 16-bit device numbers (MAJOR << 8 | MINOR) from the stat encoding.
  CHECK(OldEncodeDevice(0x0801) == 0x0801 && OldEncodeDevice((uint64_t {259} << 8) | 3) == 0x0303);
  // coreutils `ls -l` reads ACLs and SELinux labels with lgetxattr and getxattr.
  CHECK(Translate(229, Raw).Native == 191 && Translate(230, Raw).Native == 192 && Translate(237, Raw).Native == 199);
  CHECK(Translate(374, Raw).Native == 323 && Translate(380, Raw).Native == 329 && Translate(464, Raw).Native == 464);
  CHECK(DecodeSocketSubcall(0).Words == 0 && DecodeSocketSubcall(21).Words == 0);
  CHECK(DecodeSocketSubcall(9).Native == 44 && DecodeSocketSubcall(9).Words == 4);
  CHECK(DecodeSocketSubcall(12).Native == 45 && DecodeSocketSubcall(12).Words == 6);
  CHECK(DecodeSocketSubcall(19).Native == 299 && DecodeSocketSubcall(20).Native == 307);
  CHECK(SplitIpcTime(0x0123456789abcdefULL) == (std::array<uint32_t, 2> {0x89abcdef, 0x01234567}));
  CHECK(Translate(240, Raw).Native == 202 && Translate(422, Raw).Native == 202);
  CHECK(Translate(117, Raw).How == Handling::Own && Translate(397, Raw).Native == 30);
  // Required by the hello world programs: the calls glibc makes while it starts a static and a dynamic i386 program.
  for (const uint32_t Number : {1u, 3u, 4u, 5u, 6u, 20u, 33u, 45u, 54u, 85u, 91u, 122u, 125u, 145u, 146u, 174u, 175u, 180u, 192u, 195u,
                                196u, 197u, 199u, 200u, 201u, 202u, 224u, 243u, 252u, 258u, 265u, 295u, 300u, 311u, 340u, 355u, 383u,
                                386u, 403u}) {
    CHECK(Routes[Number].How != Handling::Unrouted);
  }
  CHECK(StrictAllows(3) && StrictAllows(4) && StrictAllows(1) && StrictAllows(119) && !StrictAllows(0) && !StrictAllows(252));
  CHECK(AuditArchI386 == 0x40000003);
}

// The kernel's struct stat64 of i386 (arch/x86/include/uapi/asm/stat.h, #ifdef __i386__).
struct FakeTime {
  int64_t Seconds, Nanoseconds;
};
struct FakeTimes {
  FakeTime Access, Modify, Change;
};
struct FakeStat {
  uint64_t Device, Inode, Links;
  uint32_t Mode, Uid, Gid, Pad;
  uint64_t Rdev;
  int64_t Size, BlockSize, Blocks;
  FakeTimes Times;
};

void CheckLayouts() {
  static_assert(sizeof(Stat64) == 96 && offsetof(Stat64, ShortInode) == 12 && offsetof(Stat64, Size) == 44);
  static_assert(offsetof(Stat64, Inode) == 88 && offsetof(Stat64, Blocks) == 56 && offsetof(Stat64, ChangeNanoseconds) == 84);
  static_assert(sizeof(Timespec32) == 8 && sizeof(Iovec32) == 8 && sizeof(SigAction32) == 20 && sizeof(UserDesc) == 16);
  FakeStat Source {};
  Source.Device = 0x0000000100000002ULL;
  Source.Inode = 0x1122334455667788ULL;
  Source.Links = 3;
  Source.Mode = 0100644;
  Source.Uid = 1000;
  Source.Gid = 1001;
  Source.Rdev = 0x501;
  Source.Size = 0x123456789ULL;
  Source.BlockSize = 4096;
  Source.Blocks = 77;
  Source.Times = {{10, 11}, {20, 21}, {30, 31}};
  const auto Out = MakeStat64(Source);
  uint8_t Bytes[sizeof(Out)];
  std::memcpy(Bytes, &Out, sizeof(Out));
  const auto Word = [&](size_t Offset, size_t Size) {
    uint64_t Value {};
    std::memcpy(&Value, Bytes + Offset, Size);
    return Value;
  };
  CHECK(Word(0, 8) == Source.Device && Word(8, 4) == 0 && Word(12, 4) == 0x55667788 && Word(16, 4) == 0100644);
  CHECK(Word(20, 4) == 3 && Word(24, 4) == 1000 && Word(28, 4) == 1001 && Word(32, 8) == 0x501 && Word(40, 4) == 0);
  CHECK(Word(44, 8) == 0x123456789ULL && Word(52, 4) == 4096 && Word(56, 8) == 77);
  CHECK(Word(64, 4) == 10 && Word(68, 4) == 11 && Word(72, 4) == 20 && Word(76, 4) == 21 && Word(80, 4) == 30 && Word(84, 4) == 31);
  CHECK(Word(88, 8) == 0x1122334455667788ULL);
  Stat32 Small {};
  CHECK(!MakeStat32(Source, Small));
  Source.Device = 1;
  Source.Inode = 42;
  Source.Uid = 65536;
  Source.Size = INT32_MAX;
  CHECK(MakeStat32(Source, Small) && Small.Inode == 42 && Small.Uid == 65534 && Small.Size == INT32_MAX);
  ++Source.Size;
  CHECK(!MakeStat32(Source, Small));
  CHECK(WidenRlimit(UINT32_MAX) == UINT64_MAX && WidenRlimit(INT32_MAX) == INT32_MAX);
  const auto Old = NarrowRlimit(1, UINT64_MAX, INT32_MAX);
  const auto Modern = NarrowRlimit(uint64_t{INT32_MAX} + 1, UINT64_MAX, UINT32_MAX);
  CHECK(Old.Current == 1 && Old.Maximum == INT32_MAX);
  CHECK(Modern.Current == uint64_t{INT32_MAX} + 1 && Modern.Maximum == UINT32_MAX);
  CHECK(WidenId(65535) == UINT32_MAX && WidenId(65534) == 65534);
  CHECK(NarrowId(65535) == 65535 && NarrowId(UINT32_MAX) == 65534);
  CHECK(FitsSigned32(INT32_MIN, INT32_MAX, 0u));
  CHECK(!FitsSigned32(uint64_t {INT32_MAX} + 1) && !FitsSigned32(int64_t {INT32_MIN} - 1));
  struct {
    uint64_t Type, BlockSize, Blocks, Free, Available, Files, FreeFiles;
    int32_t ID[2];
    uint64_t NameLength, FragmentSize, Flags;
  } Fs {0x858458f6, 4096, UINT32_MAX, 10, 9, UINT64_MAX, 8, {1, 2}, 255, 4096, 32};
  StatFs32 Fs32 {};
  StatFs64 Fs64 {};
  CHECK(MakeStatFs(Fs, Fs32) && Fs32.Type == Fs.Type && Fs32.Files == UINT32_MAX && Fs32.Id[1] == 2);
  ++Fs.Blocks;
  CHECK(!MakeStatFs(Fs, Fs32));
  CHECK(MakeStatFs(Fs, Fs64) && Fs64.Blocks == Fs.Blocks && Fs64.Files == UINT64_MAX);
  CHECK(SelectorUser64Code == 0x33 && SelectorUser32Code == 0x23 && SelectorUserData == 0x2b);
  CHECK(GdtUser32Code << 3 == (SelectorUser32Code & ~7u) && GdtUserData << 3 == (SelectorUserData & ~7u) &&
        GdtUser64Code << 3 == (SelectorUser64Code & ~7u) && GdtTlsFirst == 12 && GdtTlsCount == 3);
}
} // namespace

int main() {
  CheckNames();
  CheckDescriptors();
  CheckWidening();
  CheckRoutes();
  CheckLayouts();
  std::puts("i386 syscall layer checks passed");
}
