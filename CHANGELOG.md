# Changelog

## Unreleased

- **A binary128 `long double`, opt-in.** Where the configuration header defines
  `__YALIBC_LDBL_BINARY128` (aarch64, riscv64), the core builds `strtold`, `wcstold`, `printf`'s and
  `scanf`'s `L` conversions (exact, rounded once), the classification macros, `HUGE_VALL`, the exact
  `l` functions (`sqrtl` correctly rounded, `fmal` and `fdiml` rounded once, `fmodl`, `remainderl`
  and `remquol` exact), `nexttoward`, `nexttowardf`, `creall`, `cimagl`, `conjl` and `cprojl` on the
  value's bits in `unsigned __int128`, calling no soft-float routine; with
  `__YALIBC_LDBL_MATH_DOUBLE` too, the transcendental `l` functions of `math.h` and `complex.h` are
  computed through `double`, to `double`'s accuracy, and scaled past its range (README § Porting
  states the limits). Without the switches every member is as before. The `aarch64-none-elf` preset
  turns both on and compiles every member; `tests/linux/` runs the suite on aarch64 Linux, whose
  `long double` is binary128, against `.ldbl128.out` expectations computed by `tests/gen/ldbl128.sysl`.
- **`lround`, `lrint`, `lroundf` and `lrintf` take `long`'s own range.** They were a range error from
  2^31 whatever the width of `long`; they now are only past `LONG_MIN`'s magnitude.
- **Presets for the common target shapes, and a check of every member against each.** `presets/`
  holds values files for `msp430-none-elf` (16-bit), `armv7-none-eabi` and `i386-linux` (ILP32) and
  `x86_64-linux` and `aarch64-linux` (LP64), taken from clang's predefined macros for each target.
  The test runner compiles every member of the core with `-fsyntax-only` against each preset for its
  target and prints a line for each; the `long double` members of the three targets with a wider
  `long double` are listed as expected failures in `tests/host/preset-failures`.
- **`pthread_getconcurrency` and `pthread_setconcurrency` are removed.** POSIX.1-2024 removed them,
  and yalibc targets POSIX.1-2024.
- **The exec functions and `fexecve` fail EACCES for a file that is there, not ENOEXEC.** No file is
  executable here, which is what `access(path, X_OK)` already answered; the two now agree. ENOENT
  for a missing file or empty path, EACCES for a directory and EBADF for `fexecve` are unchanged.
- **`fopen`, `freopen`, `mkstemp` and `mkostemp` apply the file mode creation mask.** A file they
  create is born with mode 0666 (`fopen`, `freopen`) or 0600 (`mkstemp`, `mkostemp`) less the bits
  `umask` set, as `open` and `creat` do. `tmpfile` is unchanged.
- **`docs/BUILDING.md` specifies how to build the library with any tool.** The formats of
  `src/manifest` and of a port's values file, every `@NAME@` placeholder and config macro, how the
  headers are instantiated, the include paths and flags, and the steps of a build.
- **`fcntl` answers `F_GETFD`, `F_SETFD`, `F_GETFL` and `F_SETFL`.** The descriptor flags
  (`FD_CLOEXEC`, `FD_CLOFORK`) and the access mode and status flags are recorded when a descriptor
  is opened and cleared when it is closed. Descriptors 0, 1 and 2 start as `O_RDONLY`, `O_WRONLY`
  and `O_WRONLY`. The table holds `__YALIBC_CONFIG_FD_FLAGS` descriptors (default 20); a port may
  set it.
- **Known limit**: `F_SETFL` cannot change `O_APPEND` from what the descriptor was opened with; it
  fails with `EINVAL`.
- **Errors checked against the POSIX.1-2024 lists.** `getcwd` with a size of 0 fails with `EINVAL`
  (was `EACCES`). `sigaltstack` fails with `EINVAL` (was `ENOMEM`) when `ss_flags` has `SS_ONSTACK`
  or a bit other than `SS_DISABLE`.
- **`sigaltstack` can be queried and told to disable.** With `ss` null or `ss_flags` of `SS_DISABLE`
  it succeeds and reports no alternate stack (`SS_DISABLE`, null `ss_sp`, size 0) in `oss`; it used
  to fail with `ENOMEM`. Setting a stack still fails with `ENOMEM`.
- **Known limit**: `system(NULL)` returns 0, saying no command processor is available, as C allows.
  POSIX requires non-zero, since it assumes a shell is always there; yalibc has none.

## 0.1.0 — 2026-12-12

The first release.

### What it is

yalibc is a C library written from the standards, for small and unusual targets as well as
ordinary ones. It assumes one process and one thread, and it needs no operating system: a target
supplies a handful of system stubs, a values file for the header templates, and `setjmp`/`longjmp`,
from its own repository (README § Porting).

- **C17**: the whole library, with every optional part: `complex.h`, `stdatomic.h`, `threads.h`,
  `tgmath.h`, `uchar.h`, `fenv.h`, `stdalign.h`, `stdnoreturn.h`.
- **POSIX.1-2024**: every header, and every function in the standard's index except the three
  typed-memory functions (`posix_mem_offset`, `posix_typed_mem_get_info`, `posix_typed_mem_open`).
  Where a target has nothing beneath a function, it fails with an error number from that
  function's own POSIX error list.
- **Timers**: `timer_create` and its family work, on the same mechanism as `alarm`, with
  `TIMER_MAX` 32.
- **Tests**: 973 test programs, run from this repository with `sysl run tests/run.sysl`.

### Known limits

- **Tested on one machine shape only**: arm64 macOS with clang (32-bit `int`, 64-bit `long` and
  pointers, little-endian). Expected outputs for a 16-bit `int` and a 32-bit `double` are in the
  repository, but nothing in it runs them yet.
- **No big-endian targets**: about 40 math files read a float's bytes in little-endian order.
- **The "C" locale only**: there are no Unicode width or case tables, so `wcwidth` of an emoji is
  -1 and letters outside ASCII have no case mapping.
- **`long double` wider than `double`** is not converted by `printf` or `scanf`.
- **`fcntl`'s `F_GETFD`, `F_SETFD`, `F_GETFL` and `F_SETFL`** fail with `EINVAL`.
- **Terminal calls** fail with `ENOTTY` on every descriptor.
- **`fenv.h`** is minimal (README § fenv.h).
- **No real threads**: `threads.h` and `pthread.h` run on the one thread; starting another
  fails (`pthread_create` with `EAGAIN`), and timers cannot notify by thread (`SIGEV_THREAD`).
