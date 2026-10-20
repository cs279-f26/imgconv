#include "run.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Appends s to dst in single quotes, so the shell takes it literally. */
static int append_quoted(char *dst, size_t size, const char *s)
{
    size_t len = strlen(dst);
    int n = snprintf(dst + len, size - len, "'%s'", s);

    return n < 0 || (size_t)n >= size - len ? -1 : 0;
}

static int append(char *dst, size_t size, const char *s)
{
    size_t len = strlen(dst);
    int n = snprintf(dst + len, size - len, "%s", s);

    return n < 0 || (size_t)n >= size - len ? -1 : 0;
}

int build_command(const struct job *j, char *cmd, size_t size)
{
    char opts[64];

    cmd[0] = '\0';
    if (j->quality > 0)
        snprintf(opts, sizeof opts, " -resize %dx%d -quality %d ", j->width, j->height, j->quality);
    else
        snprintf(opts, sizeof opts, " -resize %dx%d ", j->width, j->height);
    if (append(cmd, size, "convert ") != 0 || append_quoted(cmd, size, j->input) != 0
        || append(cmd, size, opts) != 0 || append_quoted(cmd, size, j->output) != 0)
        return -1;
    return 0;
}

int run_job(const struct job *j, int dry_run)
{
    char cmd[2 * MAX_PATH_LEN + 128];

    if (build_command(j, cmd, sizeof cmd) != 0)
        return -1;
    if (dry_run) {
        puts(cmd);
        return 0;
    }
    return system(cmd) == 0 ? 0 : -1;
}
