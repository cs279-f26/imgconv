#include "job.h"

#include <stdio.h>
#include <string.h>

static int safe_relative(const char *p)
{
    const char *seg;

    if (p[0] == '\0' || p[0] == '/')
        return 0;
    for (seg = p; seg != NULL; seg = strchr(seg, '/')) {
        if (*seg == '/')
            seg++;
        if (strncmp(seg, "..", 2) == 0 && (seg[2] == '/' || seg[2] == '\0'))
            return 0;
    }
    return 1;
}

static int image_extension(const char *p)
{
    const char *dot = strrchr(p, '.');

    return dot != NULL && (strcmp(dot, ".jpg") == 0 || strcmp(dot, ".png") == 0
                           || strcmp(dot, ".webp") == 0);
}

int job_parse(const char *line, struct job *j, const char **why)
{
    char size[32];
    int n, consumed = 0;

    while (*line == ' ' || *line == '\t')
        line++;
    if (*line == '\0' || *line == '#' || *line == '\n')
        return 0;
    memset(j, 0, sizeof *j);
    n = sscanf(line, "%199s %199s %31s %d %n", j->input, j->output, size, &j->quality, &consumed);
    if (n < 3) {
        *why = "expected <input> <output> <width>x<height> [quality]";
        return -1;
    }
    if (n == 3)
        j->quality = 0;
    else if (j->quality < 1 || j->quality > 100) {
        *why = "quality must be between 1 and 100";
        return -1;
    }
    if (sscanf(size, "%dx%d", &j->width, &j->height) != 2
        || j->width < 1 || j->width > 4096 || j->height < 1 || j->height > 4096) {
        *why = "size must be <width>x<height>, each from 1 to 4096";
        return -1;
    }
    if (!safe_relative(j->input) || !safe_relative(j->output)) {
        *why = "paths must be relative, without '..'";
        return -1;
    }
    if (!image_extension(j->output)) {
        *why = "output must be .jpg, .png, or .webp";
        return -1;
    }
    return 1;
}
