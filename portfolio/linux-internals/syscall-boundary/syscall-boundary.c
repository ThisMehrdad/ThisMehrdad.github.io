#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <errno.h>

int main(int argc, char **argv) {
    const char *input = argc > 1 ? argv[1] : "telemetry";
    size_t length = strlen(input);
    pid_t wrapped = getpid();
    long direct = syscall(SYS_getpid);
    if (direct == -1) { perror("syscall"); return 1; }
    printf("strlen: %zu\n", length);
    printf("PID agreement: %s\n", (long)wrapped == direct ? "yes" : "no");
    return (long)wrapped == direct ? 0 : 1;
}
