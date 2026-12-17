# The aarch64-Linux test port

The port directory `tests/run.sysl` builds yalibc over to run the suite on aarch64 Linux, where
`long double` is IEEE binary128 (`tests/README.md` § Running the suite on aarch64 Linux). It is
`tests/host/port/` (whose `README.md` this one follows) made for a statically linked ELF program with
no C library beneath yalibc: test support, not a shipped port.

| | |
|---|---|
| `include/` | `errno.h` (Linux's numbers, the system calls' own), `fcntl.h`, `setjmp.h`, `yalibc_linux.h` (the configuration header: `__YALIBC_LDBL_BINARY128` and `__YALIBC_LDBL_MATH_DOUBLE`, each 1) |
| `src/` | as the host port's: `__port.h`, one stub a member, `setjmp.S` and `sigsetjmp.S` for aarch64, and `__yalibc_host_start.c`, the C entry and `errno` |
| `values` | `presets/aarch64-linux` and the port's `CONFIG_HEADER`, `BUFSIZ`, `FOPEN_MAX` and `FILENAME_MAX`: plain `char` and `wchar_t` unsigned |
| `sys/host_sys.c`, `sys/host_sys.h` | the services, and the program's entry |

## How a stub reaches the system

The services are the host port's `__yalibc_host_sys_*` functions over the system calls themselves
(`svc #0`, the number in x8), in an object `tests/linux/toolchain`'s `services` compiles with no
header of any C library's and the program is linked with. They call nothing of yalibc's, so no name
of theirs binds to a member. Their `_start` is the ELF entry: it reads argc, argv and the environment
from the initial stack, keeps the environment for the services, and calls `__yalibc_host_start`,
which hands what `main` returns to yalibc's `exit`.

What a test controls, the descriptors, the console and the clock are the host port's, to the byte:
the same `YALIBC_TEST_` variables, a path with a `..` `EACCES`, a directory neither opened nor
unlinked (`EISDIR`), the standard streams never seeking, and `_clock` a count of readings at 300,000 a
second. An error number the system answers reaches the program as it is.
