/* bench/perf_guard/maxrss.c -- Peak-RSS wrapper for tools/scripts/check_perf_guard.aln.
 * Usage: maxrss <out-file> <program> [args...]. Runs the program (execvp), waits with wait4, writes the child's
 * ru_maxrss in KiB to <out-file> and exits with the child's status (128 + signal when it was killed). The guard builds
 * it with the host C compiler; GNU time is not used because its %M is unreliable across versions. */
#define _DEFAULT_SOURCE
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/resource.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
int main(int argc, char **argv) {
  if (argc < 3) return 125;
  pid_t pid = fork();
  if (pid < 0) return 126;
  if (pid == 0) {
    execvp(argv[2], argv + 2);
    _exit(127);
  }
  int st = 0;
  struct rusage ru;
  pid_t w;
  do { w = wait4(pid, &st, 0, &ru); } while (w < 0 && errno == EINTR);
  if (w != pid) return 126;
  FILE *f = fopen(argv[1], "w");
  if (!f) return 126;
  fprintf(f, "%ld\n", (long)ru.ru_maxrss);
  if (fclose(f) != 0) return 126;
  if (WIFEXITED(st)) return WEXITSTATUS(st);
  if (WIFSIGNALED(st)) return 128 + WTERMSIG(st);
  return 126;
}
