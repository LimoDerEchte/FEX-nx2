// SPDX-License-Identifier: MIT
// The compile stack pool of FEXCore/Utils/Switch2/CompileStack.h. Guest threads have small host stacks; a block
// translation (frontend, IR passes, register allocation, emission) runs on one of these 4 MiB stacks instead. The
// pool holds about as many stacks as threads compile at the same time (one per core in practice), instead of 4 MiB
// on every guest thread.
#include <FEXCore/Utils/Allocator.h>
#include <FEXCore/Utils/LogManager.h>
#include <FEXCore/Utils/Switch2/CompileStack.h>
#include <FEXCore/Utils/TypeDefines.h>

#include <atomic>
#include <cstdint>
#include <cstdlib>
#include <mutex>
#include <vector>

extern "C" void FEXSwitch2CallOnStack(void* Argument, void (*Function)(void*), void* StackTop);

// Switches sp to StackTop, calls Function(Argument), switches back. x19 keeps the caller's sp across the call (it is
// callee-saved, so Function preserves it); the frame record keeps the backtrace intact for debuggers.
asm(R"(
  .text
  .global FEXSwitch2CallOnStack
  .type FEXSwitch2CallOnStack, %function
  .p2align 4
FEXSwitch2CallOnStack:
  stp x29, x30, [sp, #-32]!
  str x19, [sp, #16]
  mov x29, sp
  mov x19, sp
  mov sp, x2
  blr x1
  mov sp, x19
  ldr x19, [sp, #16]
  ldp x29, x30, [sp], #32
  ret
  .size FEXSwitch2CallOnStack, . - FEXSwitch2CallOnStack
)");

namespace FEXCore::Switch2 {
namespace {
std::mutex PoolMutex;
std::vector<uint8_t*> FreeStacks;
std::atomic<size_t> Allocated {};
thread_local uint8_t* HeldStack {};

uint8_t* TakeStack() {
  {
    std::lock_guard Lock {PoolMutex};
    if (!FreeStacks.empty()) {
      auto* Stack = FreeStacks.back();
      FreeStacks.pop_back();
      return Stack;
    }
  }
  auto* Stack = static_cast<uint8_t*>(FEXCore::Allocator::VirtualAlloc(CompileStackSize, false, false));
  if (!Stack) {
    LogMan::Msg::EFmt("Could not allocate a {} byte compile stack", CompileStackSize);
    std::abort();
  }
  // The lowest page faults on overflow instead of overwriting the heap below.
  FEXCore::Allocator::VirtualProtect(Stack, FEXCore::Utils::FEX_PAGE_SIZE, FEXCore::Allocator::ProtectOptions::None);
  ++Allocated;
  return Stack;
}

void GiveBack(uint8_t* Stack) {
  std::lock_guard Lock {PoolMutex};
  FreeStacks.push_back(Stack);
}
} // namespace

bool OnCompileStack() {
  return HeldStack != nullptr;
}

void RunOnCompileStack(void (*Function)(void*), void* Argument) {
  auto* Stack = TakeStack();
  HeldStack = Stack;
  FEXSwitch2CallOnStack(Argument, Function, Stack + CompileStackSize);
  HeldStack = nullptr;
  GiveBack(Stack);
}

void ReleaseCompileStack() {
  if (auto* Stack = HeldStack) {
    HeldStack = nullptr;
    GiveBack(Stack);
  }
}

size_t CompileStackCount() {
  return Allocated.load(std::memory_order_relaxed);
}

size_t FreeCompileStacks() {
  std::lock_guard Lock {PoolMutex};
  for (auto* Stack : FreeStacks) {
    FEXCore::Allocator::VirtualFree(Stack, CompileStackSize); // gives the guard page its RW back first
  }
  const size_t Held = Allocated.load(std::memory_order_relaxed) - FreeStacks.size();
  Allocated -= FreeStacks.size();
  FreeStacks.clear();
  return Held;
}
} // namespace FEXCore::Switch2
