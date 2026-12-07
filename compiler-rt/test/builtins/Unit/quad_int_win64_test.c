// RUN: %clang_builtins -mlong-double-128 %s %librt -o %t && %run %t
// REQUIRES: target=x86_64-{{.*}}-windows-msvc{{.*}}

// Use casts rather than explicit builtin declarations to exercise the ABI
// between LLVM-generated calls and the linked compiler-rt definitions.
#define CHECK(Type, Integer, Quad)                                             \
  do {                                                                         \
    volatile Type i = (Integer);                                               \
    volatile long double q = (Quad);                                           \
    if ((long double)i != q || (Type)q != i)                                   \
      return __LINE__;                                                         \
  } while (0)

int main(void) {
  CHECK(int, -2147483647, -2147483647.0L);
  CHECK(unsigned, 0x80000001U, 2147483649.0L);
  CHECK(long long, -9007199254740993LL, -9007199254740993.0L);
  CHECK(unsigned long long, 0x8000000000000001ULL, 9223372036854775809.0L);
  CHECK(__int128, 9007199254740993LL, 9007199254740993.0L);
  CHECK(__int128, -9007199254740993LL, -9007199254740993.0L);
  CHECK(unsigned __int128, ((unsigned __int128)1 << 127) + (1U << 15),
        0x1.0000000000000000000000000001p127L);
  return 0;
}
