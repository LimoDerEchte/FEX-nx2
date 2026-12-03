// SPDX-License-Identifier: MIT
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <memory>
#include <span>
#include <string>

namespace Switch2Guest {
constexpr size_t PageSize = 4096;
constexpr size_t MaxElfSize = 16 * 1024 * 1024;
// The guest address space of a 32-bit (compat) process, as Linux lays it out on x86-64: TASK_SIZE for compat tasks, the base of
// an i386 PIE executable, and the top of the mmap area (the stack sits above it, below TASK_SIZE).
constexpr uint64_t CompatTaskSize = 0xFFFFE000;
constexpr uint64_t CompatPieBase = 0x56555000;
constexpr uint64_t CompatMmapTop = 0xF7FFE000;

class GuestArena;
class GuestMemoryView;

struct Segment {
  uint64_t Start;
  uint64_t Size;
  uint32_t Flags;
  uint64_t Offset {};
  uint64_t FileSize {};
};

struct ElfImage {
  std::unique_ptr<uint8_t, decltype(&std::free)> Storage {nullptr, &std::free};
  std::shared_ptr<GuestMemoryView> View; // owns the checked image mappings
  std::array<Segment, 16> Segments {};
  size_t SegmentCount {};
  uint64_t Entry {};
  uint64_t Base {};
  uint64_t ProgramHeaders {};
  uint16_t ProgramHeaderCount {};
  bool Is32 {}; // ELFCLASS32 / EM_386: placed below 4 GiB, 4-byte auxv words and program headers
  std::string Interpreter;
  std::string Path;
  uint64_t Inode {};
  uint64_t Device {};

  std::span<const Segment> GetSegments() const {
    return {Segments.data(), SegmentCount};
  }
};

// The legacy launcher uses only position-independent images until it enables checked translation.
const char* LoadElf(std::span<const uint8_t> File, ElfImage& Image);
// Prepares either image type without changing Image on failure. The arena must outlive the image.
const char* PrepareElf(std::span<const uint8_t> File, GuestArena& Arena, ElfImage& Image);
// Add the interpreter to the unpublished program view. The view and Image
// remain unchanged on failure.
const char* PrepareElfInterpreter(std::span<const uint8_t> File, const ElfImage& Program, ElfImage& Image);
} // namespace Switch2Guest
