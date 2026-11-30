# Linux user space, library calls and the system-call boundary

## Research question
How does a regular C library operation differ from a system call, and why is an OS credential not a CPU privilege level?

## Mechanism
On x86-64 Linux, ordinary application code executes in user mode (ring 3). The kernel executes privileged operations in ring 0. A process with effective UID 0 is still a user-mode process when executing ordinary application instructions; UID is an OS credential, not a CPU execution mode. Capabilities and security policy may constrain it further.

The C library exposes both computations such as strlen and wrappers for kernel services such as getpid. strlen can calculate the length of an accessible NUL-terminated string without requesting a kernel service. getpid returns the caller's PID; syscall(SYS_getpid) explicitly requests the corresponding kernel service through the generic libc syscall wrapper. Modern glibc no longer caches getpid. The demonstration does not inspect the CPU ring directly.

## Reproduce (Linux x86-64)
```sh
cc -std=c11 -O0 -fno-builtin-strlen -Wall -Wextra -Werror syscall-boundary.c -o syscall-boundary
./syscall-boundary telemetry
./syscall-boundary ''
# Optional when strace is installed:
strace -e trace=getpid,write ./syscall-boundary telemetry
```

## Validation
Assistant-generated example compiled and executed in an isolated x86-64 Linux environment; not a claim that the portfolio owner personally ran it.
Observed: strlen 9 for telemetry, strlen 0 for an empty argument; PID agreement yes in both runs. Compiler warnings treated as errors. strace unavailable in that environment, so syscall trace remains unverified. A getpid agreement test alone does not establish the absence of syscalls in strlen; a separate trace/disassembly experiment is needed.

## Defensive implications
System-call telemetry provides evidence of kernel-facing actions, not every user-space computation. PID namespaces affect attribution. A syscall is not inherently malicious; correlate executable provenance, parent process, identity, behavior, timing and environment. Syscall visibility depends on the collector and configuration. No production data was used.

## References
- Linux man-pages: https://www.man7.org/linux/man-pages/man2/getpid.2.html
- https://www.man7.org/linux/man-pages/man2/syscalls.2.html
- https://www.man7.org/linux/man-pages/man2/getuid.2.html
