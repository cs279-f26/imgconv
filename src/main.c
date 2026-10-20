#include <stdio.h>
#include <string.h>
#include <unistd.h>

#include "run.h"

int main(int argc, char **argv)
{
    char line[MAX_JOB_LINE];
    struct job j;
    const char *why;
    int dry_run = 0, lineno = 0, ok = 0, failed = 0, opt;
    FILE *f;

    while ((opt = getopt(argc, argv, "n")) != -1) {
        if (opt != 'n') {
            fputs("usage: imgconv [-n] <job file>\n", stderr);
            return 2;
        }
        dry_run = 1;
    }
    if (optind != argc - 1) {
        fputs("usage: imgconv [-n] <job file>\n", stderr);
        return 2;
    }
    if ((f = fopen(argv[optind], "r")) == NULL) {
        perror(argv[optind]);
        return 1;
    }
    while (fgets(line, sizeof line, f) != NULL) {
        lineno++;
        line[strcspn(line, "\r\n")] = '\0';
        switch (job_parse(line, &j, &why)) {
        case 0:
            break;
        case -1:
            fprintf(stderr, "line %d: %s\n", lineno, why);
            failed++;
            break;
        default:
            if (run_job(&j, dry_run) == 0)
                ok++;
            else {
                fprintf(stderr, "line %d: conversion failed\n", lineno);
                failed++;
            }
        }
    }
    fclose(f);
    if (!dry_run)
        printf("OK %d converted, %d failed\n", ok, failed);
    return failed == 0 ? 0 : 1;
}
