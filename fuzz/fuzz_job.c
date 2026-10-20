/* libFuzzer harness for job_parse(): the input is one job line. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "job.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    struct job j;
    const char *why;
    char *line;

    if (size >= MAX_JOB_LINE)
        return 0;
    line = malloc(size + 1);
    memcpy(line, data, size);
    line[size] = '\0';
    job_parse(line, &j, &why);
    free(line);
    return 0;
}
