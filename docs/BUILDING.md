# Building yalibc with your own tool

yalibc is a set of C sources and header templates. It carries no build script of its own: a consumer
(a build tool of any kind) reads the layout of `src/`, the list `src/manifest` and the port's values
file, instantiates the headers, compiles one object per member and archives them. This page says
exactly what such a tool must do. The one build that is kept honest against it is the test runner,
`tests/run.sysl`; where this page says "the runner", that is the file read, and every statement here
was checked against it and against the sources. Porting itself (what a port must write) is in
README.md § Porting and is not repeated here.

## 1. The members

A **member** is one object file in the archive, compiled from one source file, and holds one function
(or one internal helper): the archive is linked by member, so a program pulls in only the members whose
names it uses. There is no further splitting rule than this; "one function per member" is how the
sources are written, not something a build tool enforces.

The layout names the members, the manifest names the exceptions:

- **Every `.c` file directly under a directory of `src/`** (`src/<dir>/<name>.c`) is a member. Its name
  is the file's name, `<name>.c`. Files in a deeper directory (`src/math/small/`) are not members by
  this rule. Only `.c` files count; a `.s` or `.S` under yalibc's own `src/` is not a member.
- **Every `.h` under `src/`** is an internal header, included by its bare name (`#include "__stdio.h"`
  style, found through `-I`; section 3).
- **Two members must not share a name** up to the `.c` (the runner stops with "two members are named
  ..." when they do). That check covers the core's, the second builds below and the port's together.

### `src/manifest`

A text file of lines. The reader (`data_lines` and `manifest()` in the runner) works like this:

- Each line is trimmed of blanks at both ends. An empty line, or one whose first character after the
  trim is `#`, is skipped. A `#` after other text is **not** a comment: there are no trailing comments.
- A line is a **kind** word and its words, separated by blanks (runs of blanks count as one). A line of
  any other kind, or of the right kind with the wrong number of words, is an error.
- Order of lines does not matter, except that the order of the `twice` lines is the order those members
  are added in, and a later `tier` line replaces an earlier one. Lines of one kind may repeat
  (`exact` and `binary64` accumulate).

The five kinds the file uses:

| Line | Words | Meaning |
|---|---|---|
| `twice` | `<path> <member> <macro>` (exactly 4 words) | Build the source `<path>` a second time as another member named `<member>`, with `-D<macro>=1`. The source is also built once as an ordinary member by the layout rule, with no macro. `<path>` is relative to yalibc's root and must exist. |
| `unless` | `<macro> <dir>` (exactly 3 words) | Build the directory `<dir>` only with a compiler that does not predefine `<macro>`. The runner decides this from the compiler's predefined macros (`#define <macro> ` appearing in the output of `clang -dM -E`); a directory with such a macro defined is left out whole. `<dir>` must exist. |
| `tier` | `small <dir>` (exactly 3 words, the first `small`) | The directory of the small math tier's members. Must exist. |
| `exact` | one or more member file names | Members only the exact math tier reaches; a small-tier build leaves them out. |
| `binary64` | one or more member file names | Members built only where `double` is IEEE binary64. See section 5 for what the runner does with them, which is nothing. |

### The two math tiers

The manifest's `tier`/`exact` lines make two member sets; a build picks one:

- **exact** (what the runner calls the default and `portable` builds): the members of the layout as
  above. `src/math/small/` is not a direct child of `src/`, so it is not part of this set.
- **small**: the layout's members, except (a) any whose name is in an `exact` line and (b) any
  `src/math/<name>.c` for which `src/math/small/<name>.c` exists; then every `.c` directly in the tier
  directory is added. (Rule (b) is written in the runner for a tier directory that is exactly
  `<dir>/small`, as it is.)

A consumer that wants one tier builds one set; the runner builds both into separate archives.

### How a port adds, replaces or omits members

- **Adds**: every `.c`, `.s` or `.S` file directly in the port's `src/` directory is a member. The
  runner adds them last and compiles them with the same command as the core's, so the compiler must
  accept assembly through that command (a `.S` needs preprocessing; the runner relies on clang doing
  that). This is where the system stubs (`_read`, `_write`, ...), `setjmp` and `sigsetjmp` come from.
- **Replaces**: a port file whose stem equals a core member's stem (`<member>.c`, `<member>.s` or
  `<member>.S`) takes that member's place: the core's file is not compiled. This applies to the layout's
  members, to the `twice` members (matched by the second member's name, e.g. `wcsftime.c`) and to the
  small tier's. The runner does this when asked for overrides, which it is for the default and
  math-small archives.
- **Omits**: the runner has no omission list. A port cannot leave a core member out except by replacing
  it with a port member of the same name (which can be an empty or alternative implementation), by the
  `unless` directories, or by a consumer's own tool honouring `binary64` (section 5).

## 2. The values file

The values file is `values` in the port directory (the runner reads `${PORT}/values`, `PORT` being
`tests/host/port` by default). Its syntax, from `settings()` in the runner:

- Lines are trimmed. An empty line or a line beginning `#` is skipped. There are no trailing comments:
  a `#` inside a line is part of the value, which is why `UINT32_C=c ## U` is valid (token pasting).
- A line is `NAME=value`: the name is the text before the **first** `=`, the value is everything after
  it, up to the end of the line after trimming. A value may be empty (`LEN32=`), may contain blanks
  and may contain `=`. A line with no `=` is an error.
- Names are case-sensitive. A name repeated takes its **last** value. A name no template uses is
  harmless.

### How a template is filled

Every file under yalibc's `include/` and under the port's `include/` is passed through the same filter
(not only the ones that are obviously templates): each `@NAME@` is replaced by the value of `NAME`, as
plain text, nothing evaluated. An `@` with no partner is an error, as is an `@NAME@` with no entry in
the values file (the error names the file and the missing name). So **no header, yalibc's or the
port's, may contain an `@` that is not a placeholder**, and a port's own headers may use placeholders
of the same file's names. The comment in a header that mentions a placeholder is filled too.

### The placeholders

Found by listing every `@NAME@` in `include/` and `src/` (the only other hit, `@NAME@` in
`src/manifest`'s comment, is a mention in prose, and that file is not filtered). Each must be present.
Types are C type names written as the compiler spells them. `WCHAR_MAX` is used in `#if` (`limits.h`,
`stdlib.h`), so it must be a constant the preprocessor can evaluate; the others are written into
`#define`s, and whether each is also used in `#if` was not checked.

| Name | Meaning | Type or range | Used by |
|---|---|---|---|
| `CONFIG_HEADER` | File name of the port's configuration header, included as `<NAME>` | a file name found on the include path (in the port's `include/` or elsewhere in the instantiated tree) | `stdlib.h`, `time.h`, `limits.h`, `pwd.h`, `stddef.h`, `strings.h`, `grp.h`, `wchar.h`, `iconv.h`, `regex.h`, `monetary.h`, `uchar.h`, `stdio.h`, `search.h`, `stdint.h`, `ndbm.h`, `string.h` |
| `INT_BITS` | Width of `int` in bits | an integer; it is `WORD_BIT`'s value in `limits.h` and appears in comments of `stddef.h` and `stdint.h`; no other range is stated | `limits.h`, `stddef.h`, `stdint.h` |
| `INT16_TYPE`, `UINT16_TYPE` | The 16-bit signed and unsigned types | C types | `stdint.h`, `uchar.h` |
| `INT32_TYPE`, `UINT32_TYPE` | The 32-bit signed and unsigned types | C types | `stdint.h`, `stdio.h`, `wchar.h`, `uchar.h` |
| `INTPTR_TYPE`, `UINTPTR_TYPE` | The pointer-sized integer types | C types | `stdint.h` and others |
| `SIZE_TYPE`, `PTRDIFF_TYPE` | `size_t`, `ptrdiff_t` | C types | `stddef.h`, `stdio.h`, `string.h`, `stdlib.h`, `wchar.h` and others |
| `WCHAR_TYPE` | `wchar_t` | C type | `stddef.h`, `stdint.h`, `stdlib.h`, `wchar.h`, `inttypes.h` |
| `VA_LIST_TYPE` | `va_list`'s underlying type | C type; the host port uses the compiler's `__builtin_va_list` | `stdarg.h`, `wchar.h`, `stdio.h` |
| `INT_MIN`, `INT_MAX`, `UINT_MAX`, `USHRT_MAX`, `LONG_MIN`, `LONG_MAX`, `ULONG_MAX` | The `limits.h` values for `int`, `unsigned short`, `long` | constant expressions with the right suffixes | `limits.h` |
| `INT32_MIN`, `INT32_MAX`, `UINT32_MAX`, `UINT16_MAX` | `stdint.h` limits | constants | `stdint.h` |
| `INTPTR_MIN`, `INTPTR_MAX`, `UINTPTR_MAX`, `PTRDIFF_MIN`, `PTRDIFF_MAX`, `SIZE_MAX` | Limits of the pointer-sized types | constants | `stdint.h` (`PTRDIFF_MAX` also in `limits.h`) |
| `WCHAR_MIN`, `WCHAR_MAX`, `WINT_MIN`, `WINT_MAX` | Limits of `wchar_t` and `wint_t` | constants | `stdint.h`, `wchar.h`; `WCHAR_MAX` also in `limits.h`, `stdlib.h`, `stdio.h`, `uchar.h` |
| `UINT16_C`, `INT32_C`, `UINT32_C` | The tail of the `*_C(c)` macros: text placed after `#define UINT16_C(c) ` | token text using the macro parameter `c`, e.g. `c`, or `c ## U` | `stdint.h` |
| `LEN32` | Length modifier text written before the conversion letter in `PRId32`, `SCNd32` and the rest of the 32-bit macros (`"@LEN32@d"`) | a string fragment: empty in the host port (`int` is 32 bits) | `inttypes.h` |
| `SCN16` | The same for the 16-bit `SCN` macros (`SCNd16`) | a string fragment: `h` in the host port | `inttypes.h` |
| `PRIPTR`, `SCNPTR` | The same for the `intptr_t` macros (`PRIdPTR`, `SCNdPTR`) | a string fragment: `l` in the host port (`intptr_t` is `long`) | `inttypes.h` |
| `BUFSIZ`, `FOPEN_MAX`, `FILENAME_MAX` | The `stdio.h` constants | positive integer constants | `stdio.h` |

The "used by" column names the clearest users, not all of them: further headers (`time.h`, `pwd.h`,
`dirent.h`, `string.h`, `sys/types.h`, `unistd.h` and others) use `SIZE_TYPE`, `PTRDIFF_TYPE` and the
like. The full list for a name is `grep -rl "@NAME@" include`. The names above are every placeholder
in `include/` and `src/`.

A value is written wherever its template put the placeholder and is not otherwise checked, with one
exception: the runner reads `WCHAR_MAX` itself, as one decimal or hexadecimal constant (parentheses
and a `u` or `l` suffix allowed), to learn whether `wchar_t` is wider than 16 bits (a hexadecimal
constant of more than 4 digits, or a decimal one of more than 5, is). A `WCHAR_MAX` it cannot read
that way stops the runner with an error. This is the runner's test selection, not a requirement of the
headers.

### Config macros the port may define

These are macros the library's sources read, not placeholders; the port defines them in its
`__port.h` (README § Porting item 1):

| Macro | Meaning | Default |
|---|---|---|
| `__YALIBC_CONFIG_STREAM_BUFFER` | Bytes of each stream's buffer | none: the build fails without it |
| `__YALIBC_CONFIG_SINK_BUFFER` | Bytes of `printf`'s sink buffer | none: the build fails without it |
| `__YALIBC_CYCLES_PER_SECOND` | What `_clock` counts per second (2 to 18,446,744,073) | none: the build fails without it |
| `__YALIBC_CONFIG_FD_FLAGS` | How many descriptors, from 0, have their flags kept for `fcntl` (at least 3) | 20 |
| `__YALIBC_MACHINE` | The string `uname` gives as the machine (at most 15 characters) | `""` |

(`__YALIBC_SYS_INT` and `__YALIBC_SYS_UINT` are also `__port.h`'s, per README § Porting item 2.)

Two are the configuration header's (`CONFIG_HEADER`), not `__port.h`'s, because public headers read
them too (`math.h`'s `fpclassify`, `signbit` and `HUGE_VALL`):

| Macro | Meaning | Default |
|---|---|---|
| `__YALIBC_LDBL_BINARY128` | 1 where `long double` is IEEE binary128: the core's `strtold`, `wcstold`, `printf`'s and `scanf`'s `L` conversions, the classification of a `long double`, `math.h`'s exact `l` functions, `nexttoward`, `nexttowardf` and `complex.h`'s `creall`, `cimagl`, `conjl` and `cprojl` are built for it, over `unsigned __int128`, with no soft-float call (README § Porting). Static assertions refuse it where the compiler's `long double` is not binary128, `double` not binary64 or `__int128` missing | undefined: off, and the members it would build compile to nothing |
| `__YALIBC_LDBL_MATH_DOUBLE` | 1, with `__YALIBC_LDBL_BINARY128`, to build the transcendental `l` functions of `math.h` and `complex.h` through `double`: an argument rounded to `double`, the `double` function's result converted exactly, scaled past `double`'s range (README § Porting) | undefined: those members stop with a static assertion where `long double` is wider than `double`, for the port to supply |

## 3. Instantiating the headers, include paths and flags

1. Pick an output directory `inc`. For each file under yalibc's `include/`, then each under the
   port's `include/` (in that order; the same relative path from the port overwrites yalibc's), write
   `inc/<relative path>` with its `@NAME@` placeholders filled (section 2). Make the directories.
2. The instantiated tree is the library's whole public header set: the runner puts it on the compiler's
   system include path (`-isystem inc`) and nothing else.
3. Internal headers are found through `-I`: every directory under yalibc's `src/` that directly holds
   a `.h` file gets a `-I` (the runner finds them by walking `src/`, sorted), then the port's `src/`
   and the port's `sys/`, always, in that order. The port's `__port.h` is therefore
   `<PORT>/src/__port.h`: yalibc has no `__port.h` of its own, and the core's `__stdio.h` and
   `__fd.h` do `#include "__port.h"`, which the `-I` of the port's `src/` answers.
4. Flags the runner compiles every member with, which a consumer should keep unless it knows better:
   `-std=c17 -nostdinc -fno-builtin -ffp-contract=off -O1 -Wall -Werror`.
   - `-nostdinc`: the host's own headers must not be seen; yalibc's headers alone are used. This also
     removes the compiler's own freestanding headers, which is why `VA_LIST_TYPE` is given as the
     compiler's built-in type and why `stdarg.h` is yalibc's.
   - `-fno-builtin` and `-ffp-contract=off`: no compiler-substituted calls, and no product and sum
     fused where the source rounds twice (the latter matters for the math members' results).
   - The runner does **not** pass `-ffreestanding` when compiling members; it does pass it for one
     syntax-only check of `va_list` against other targets. `-O1` is the runner's choice, not a
     documented requirement.
   - Any macro a `twice` line gives is passed as `-D<macro>=1`.
5. A member is built to an object with `<cc> <flags> -isystem inc <-I dirs> [-D...] -c <source> -o <object>`.
   The runner names the object `<source path with / replaced by _><macro>.o`, e.g.
   `src_stdio___format.c.o` for an ordinary member and `src_stdio___format.c__YALIBC_WIDE_BUILD.o`
   for its `twice` build; the archive member name is that object's name. Nothing reads the name back
   apart from the runner's own `.links` tests, so a consumer is free to name objects otherwise provided
   each is unique.

What a port must supply beyond the values file is in README § Porting: `__port.h`, the system stubs,
`errno.h` and `fcntl.h`, `setjmp.h` with `setjmp` and `sigsetjmp`, and the configuration header named
by `CONFIG_HEADER`. The port directory layout the runner expects is
`tests/host/port/README.md`: `include/`, `src/`, `sys/` (host-only, for the test services), `values`
and `tests/` for programs of its own.

## 4. A worked example

The steps a tool performs, in the order the runner's `build()` does them. Shell-like pseudo-steps;
`$ROOT` is yalibc's root, `$PORT` the port directory, `$OUT` a scratch directory, `$CC` the compiler.

```
step 1: read the compiler's predefined macros (for `unless`)
    probe = output of: $CC -dM -E -x c /dev/null

step 2: read src/manifest into
    twice[]   (path, member, macro)
    unless[]  (macro, dir)
    small_dir (the `tier small` word), exact[] , binary64[]

step 3: instantiate the headers
    values = parse $PORT/values            # NAME=value lines
    for from in ($ROOT/include, $PORT/include):
        for each file f under from:
            write $OUT/include/f = from/f with each @NAME@ replaced by values[NAME]
            (error on an '@' with no partner, or a NAME not in values)

step 4: the member list (exact tier, with overrides)
    members = []
    for each dir d directly under $ROOT/src, sorted:
        skip d if any `unless` line names d and its macro is in probe
        for each file f in d, sorted: if f ends in .c and is a plain file:
            skip f if $PORT/src has f, or its .s or .S spelling
            members += (name f, file d/f, define none)
    for each `twice` line (path, member, macro):
        skip if $PORT/src has member (as .c, .s or .S)
        members += (name member, file path, define macro)
    for each .c, .s, .S file f directly in $PORT/src, sorted:
        members += (name f, file $PORT/src/f, define none)
    stop if two members have the same name without the extension

step 5: the -I list
    internal = every directory under $ROOT/src that directly holds a .h file, sorted,
               then $PORT/src, then $PORT/sys

step 6: compile
    for each member m:
        $CC -std=c17 -nostdinc -fno-builtin -ffp-contract=off -O1 -Wall -Werror \
            -isystem $OUT/include  -I d for each d in internal \
            [-D<m.define>=1]  -c m.file  -o $OUT/obj/<unique object name>

step 7: archive
    ar rcs $OUT/libyalibc.a $OUT/obj/*.o      # in the member list's order
```

For the small math tier, step 4 gains: skip every `exact` name and every `src/math/<name>.c` that has
a `src/math/small/<name>.c`, and add every `.c` directly in the tier directory (skipping those the
port replaces) after the layout's members and before the `twice` lines.

The runner then links each test with `-isystem $OUT/include`, the archive and the port's host
services; that is the test suite's, not the library's, build.

## 5. What the runner does not do, and where this page cannot say

- **`binary64`**: the manifest's `binary64` line is parsed by the runner and then never used: every
  member in it is built. The manifest's own comment says a port with a binary32 `double` leaves them
  out and gives the float function the `double` name; no code in the repository does that omission,
  so a consumer doing it must read the list itself.
- **A port replacing a core member in the runner's `portable` build**: the runner builds a third
  archive that includes the core's version of every member and the port's own files together; if the
  port has a file named as a core member, the two names collide and the runner reports "two members
  are named ...". The code compares the sizes of the two member lists only to reuse one archive, so
  with no overrides it is harmless; with an override the `portable` build is refused. Whether a port
  is meant to be able to override and still be built `portable` is not stated anywhere.
- **`-ffreestanding` for members, `-O` level, and the objects' names** are the runner's choices; the
  sources state no requirement on them.
- **Types and ranges of the `@NAME@` values** are the headers' own text, not checked. `INT_BITS` is
  written into comments and `#if`s of `limits.h`, `stddef.h` and `stdint.h`; the values it may take
  beyond 16 and 32 are not stated.
