// SPDX-License-Identifier: MIT
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace Switch2Guest {
constexpr uint32_t SignalXstateMagic1 = 0x46505853;
constexpr uint32_t SignalXstateMagic2 = 0x46505845;
constexpr uint32_t SignalXstateSize = 832;
constexpr uint32_t SignalXstateBytes = SignalXstateSize + sizeof(uint32_t);
constexpr uint32_t SignalXstateSoftwareOffset = 464;
constexpr uint32_t SignalCompatFsaveBytes = 112;
constexpr uint32_t SignalUcFpXstate = 1;

struct SignalXstateSoftware {
  uint32_t Magic, ExtendedSize;
  uint64_t Features;
  uint32_t StateSize, Padding[7];
};
static_assert(sizeof(SignalXstateSoftware) == 48);

struct SignalXstateExtension {
  uint64_t Features;
  uint64_t Compaction;
  uint64_t Reserved[6];
  std::array<__uint128_t, 16> YMM;
  uint32_t Magic;

  constexpr bool HasValidHeader() const {
    if (Compaction || (Features & ~uint64_t {7})) return false;
    for (const auto Word : Reserved) {
      if (Word) return false;
    }
    return true;
  }
};
static_assert(offsetof(SignalXstateExtension, YMM) == 64);
static_assert(512 + offsetof(SignalXstateExtension, Magic) == SignalXstateSize);

constexpr SignalXstateSoftware SignalXstateMetadata(bool Compat) {
  return {SignalXstateMagic1, SignalXstateBytes + (Compat ? SignalCompatFsaveBytes : 0), 7, SignalXstateSize, {}};
}
}
