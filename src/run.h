#ifndef IMGCONV_RUN_H
#define IMGCONV_RUN_H

#include <stddef.h>

#include "job.h"

/* Builds the convert command line for j into cmd. Returns 0, or -1 if it does not fit. */
int build_command(const struct job *j, char *cmd, size_t size);
/* Runs one job (or prints its command if dry_run). Returns 0 on success. */
int run_job(const struct job *j, int dry_run);

#endif
