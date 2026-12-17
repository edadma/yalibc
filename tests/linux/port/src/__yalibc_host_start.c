/* The program's C entry on aarch64 Linux and the errno yalibc's errno.h names. The services' _start
   (sys/host_sys.c) reads the initial stack, keeps the environment for the services and calls this as
   it would call main, so that what main returns goes to yalibc's exit — which flushes yalibc's
   streams and runs its atexit functions. The program starts with no environment, as yalibc's getenv
   has it; the process's is read only by the services. */
#include <stdlib.h>

int __yalibc_host_errno;

int main(int argc, char **argv);

void __yalibc_host_start(int argc, char **argv)
{
    exit(main(argc, argv));
}
