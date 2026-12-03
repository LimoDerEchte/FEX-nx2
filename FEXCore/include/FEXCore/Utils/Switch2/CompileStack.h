// SPDX-License-Identifier: MIT
#pragma once

#include <cstddef>

// Switch 2: guest threads run on small host stacks (Horizon commits every stack byte from the heap up front), and
// the deep part, translating a block, runs on a shared pool of large stacks. Implemented by the Switch 2 host
// (Source/Switch2/host/HostCompileStack.cpp).
namespace FEXCore::Switch2 {
// Bytes of each pooled compile stack.
inline constexpr size_t CompileStackSize = 4 * 1024 * 1024;

// True while the calling thread runs on a pooled compile stack.
bool OnCompileStack();

// Runs Function(Argument) on a pooled compile stack and returns when it returns. A thread that leaves the call by
// longjmp must call ReleaseCompileStack first.
void RunOnCompileStack(void (*Function)(void*), void* Argument);

// Returns the compile stack the calling thread holds, if any, to the pool. For a longjmp out of RunOnCompileStack.
void ReleaseCompileStack();

// Compile stacks allocated so far (each CompileStackSize bytes); for the memory report.
size_t CompileStackCount();
// Frees the pooled stacks (at exit: their guard pages must not outlive the launcher, since the loader reuses the
// heap for the next NRO). Returns how many stacks are still held by a thread and were not freed.
size_t FreeCompileStacks();
} // namespace FEXCore::Switch2
