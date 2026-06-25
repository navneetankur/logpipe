#define _GNU_SOURCE

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void die(const char *msg) {
    perror(msg);
    exit(111);
}

static void usage(const char *argv0) {
    fprintf(stderr,
        "usage:\n"
        "  %s LOGGER... -- SERVICE...\n\n"
        "example:\n"
        "  %s svlogd -tt ./log -- myprog --flag\n",
        argv0, argv0);
    exit(100);
}

int main(int argc, char **argv) {
    int pipefd[2];
    int sep = -1;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--") == 0) {
            sep = i;
            break;
        }
    }

    if (sep < 2 || sep >= argc - 1)
        usage(argv[0]);

    argv[sep] = NULL;

    char **logger_argv  = &argv[1];
    char **service_argv = &argv[sep + 1];

    if (pipe2(pipefd, O_CLOEXEC) < 0)
        die("pipe2");

    pid_t pid = fork();

    if (pid < 0)
        die("fork");

    if (pid == 0) {
        /* logger side */

        if (close(pipefd[1]) < 0)
            die("close");

        if (dup2(pipefd[0], STDIN_FILENO) < 0)
            die("dup2");

        if (close(pipefd[0]) < 0)
            die("close");

        execvp(logger_argv[0], logger_argv);
        die("execvp logger");
    }

    /* service side */

    if (close(pipefd[0]) < 0)
        die("close");

    if (dup2(pipefd[1], STDOUT_FILENO) < 0)
        die("dup2 stdout");

    if (dup2(pipefd[1], STDERR_FILENO) < 0)
        die("dup2 stderr");

    if (close(pipefd[1]) < 0)
        die("close");

    execvp(service_argv[0], service_argv);
    die("execvp service");
}
