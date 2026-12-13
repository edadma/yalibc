/* A program of open and close links their members and the table of descriptor flags they record
   into, and not fcntl, which alone reads it: open-and-close.links names them. */
#include <fcntl.h>
#include <unistd.h>

int main(void) {
    int fd = open("absent", O_RDONLY | O_CLOEXEC);

    return fd < 0 || close(fd) == 0 ? 0 : 1;
}
