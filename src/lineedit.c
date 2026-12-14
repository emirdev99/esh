#include <errno.h>
#include <stdlib.h>

#include "lineedit.h"
#include "log_error.h"

char *esh_read_line(void) {
#ifdef ESH_USE_STD_GETLINE
    char *line = NULL;
    size_t bufsize = 0; // have getline allocate a buffer for us
    if (getline(&line, &bufsize, stdin) == -1) {
        if (feof(stdin)) {
            exit(EXIT_SUCCESS); // We received an EOF
        } else {
            LOG_ERROR(errno, "getline error");
            exit(EXIT_FAILURE);
        }
    }
    return line;
#else
#define ESH_RL_BUFSIZE 1024
    int bufsize = ESH_RL_BUFSIZE;
    int position = 0;
    char *buffer = malloc(sizeof(char) * bufsize);
    int c;

    if (!buffer) {
        LOG_ERROR(errno, "malloc error");
        exit(EXIT_FAILURE);
    }

    while (1) {
        c = getchar();

        if (c == EOF) {
            exit(EXIT_SUCCESS);
        } else if (c == '\n') {
            buffer[position] = '\0';
            return buffer;
        } else {
            buffer[position] = c;
        }
        position++;

        // If we have exceeded the buffer, reallocate.
        if (position >= bufsize) {
            bufsize +=ESH_RL_BUFSIZE;
            buffer = realloc(buffer, bufsize);
            if (!buffer) {
                LOG_ERROR(errno, "malloc error");
                exit(EXIT_FAILURE);
            }
        }
    }
#endif
}