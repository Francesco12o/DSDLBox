#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <string.h>

extern const unsigned char _binary_dosbox_payload_start[];
extern const unsigned char _binary_dosbox_payload_end[];

static int write_payload(const char *path)
{
    const unsigned char *start = _binary_dosbox_payload_start;
    const unsigned char *end = _binary_dosbox_payload_end;
    size_t size = (size_t)(end - start);

    int fd = open(path, O_WRONLY | O_CREAT | O_TRUNC, 0700);
    if (fd < 0) {
        perror("open");
        return -1;
    }

    size_t written = 0;

    while (written < size) {
        ssize_t n = write(fd, start + written, size - written);

        if (n < 0) {
            if (errno == EINTR)
                continue;

            perror("write");
            close(fd);
            unlink(path);
            return -1;
        }

        written += (size_t)n;
    }

    if (close(fd) < 0) {
        perror("close");
        unlink(path);
        return -1;
    }

    return 0;
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    printf("DSDLBox v0.0.1 Developer Testing: Dosbox Linux Framebuffer\n\n");
    fflush(stdout);

    char path[] = "/tmp/dsdlbox-dosbox-XXXXXX";

    int fd = mkstemp(path);
    if (fd < 0) {
        perror("mkstemp");
        return 1;
    }

    close(fd);
    unlink(path);

    if (write_payload(path) != 0)
        return 1;

    chmod(path, 0700);

    printf("[DOSBOX launching logs]\n\n");
    fflush(stdout);

    char *child_argv[] = {
        path,
        NULL
    };

    execv(path, child_argv);

    perror("execv");

    unlink(path);
    return 1;
}
