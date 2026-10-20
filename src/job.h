#ifndef IMGCONV_JOB_H
#define IMGCONV_JOB_H

#define MAX_PATH_LEN 200
#define MAX_JOB_LINE 512

struct job {
    char input[MAX_PATH_LEN];
    char output[MAX_PATH_LEN];
    int width, height, quality;   /* quality 0: the converter's default */
};

/* Parses one job line. Returns 1 for a job, 0 for a blank or comment line,
 * -1 for an invalid line (with a reason in *why). */
int job_parse(const char *line, struct job *j, const char **why);

#endif
