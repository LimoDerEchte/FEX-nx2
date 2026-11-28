#!/usr/bin/env bash
set -euo pipefail

root=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../../.." && pwd)
build=$(mktemp -d "${TMPDIR:-/tmp}/fex-guest-jit.XXXXXX")
trap 'rm -rf -- "$build"' EXIT

cmake -S "$root" -B "$build" -G Ninja   -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_BUILD_TYPE=Release   -DENABLE_X86_HOST_DEBUG=ON -DENABLE_CCACHE=OFF -DBUILD_TESTING=OFF   -DENABLE_FEX_ALLOCATOR=OFF -DENABLE_JEMALLOC_GLIBC_ALLOC=OFF
cmake --build "$build" --target FEXCore FEXCore_Base --parallel "${FEX_TEST_JOBS:-4}"

clang++ -std=c++20 -flto=thin -fuse-ld=lld   -DARCHITECTURE_x86_64=1 -DFEXCORE_HAS_PRESERVE_ALL_ATTR=0 -DFEXCORE_PRESERVE_ALL_ATTR=   -I "$root/FEXCore/Source" -I "$root/FEXCore/include" -I "$root/Source" -I "$build/include"   -I "$root/FEXHeaderUtils" -I "$root/CodeEmitter" -I "$root/External/unordered_dense/include"   "$root/Source/Switch2/tests/unit/GuestJITEmissionTest.cpp"   "$root/Source/Tools/CommonTools/DummyHandlers.cpp"   "$root/FEXCore/Source/Utils/AllocatorHooks.cpp"   -Wl,--start-group "$build/FEXCore/Source/libFEXCore.a" "$build/FEXCore/Source/libFEXCore_Base.a"   "$build/External/cephes/libcephes_128bit.a" "$build/External/SoftFloat-3e/libsoftfloat_3e.a"   -Wl,--end-group -lxxhash -lfmt -pthread -o "$build/guest-jit-emission"

"$build/guest-jit-emission"
