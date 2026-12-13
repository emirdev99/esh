#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lexer.h"
#include "log_error.h"

char **esh_split_line(char *line) {
    int bufsize = ESH_TOK_BUFSIZE, position = 0;
    char **tokens = malloc(bufsize * sizeof(char *));
    char *token, **tokens_backup;

    if (!tokens) {
        LOG_ERROR(errno, "malloc error");
        exit(EXIT_FAILURE);
    }

    token = strtok(line, ESH_TOK_DELIM);
    while (token != NULL) {
        tokens[position] = token;
        position++;

        if (position >= bufsize) {
            bufsize += ESH_TOK_BUFSIZE;
            tokens_backup = tokens;
            tokens = realloc(tokens, bufsize * sizeof(char *));
            if (!tokens) {
                free(tokens_backup);
                fprintf(stderr, "malloc error");
                exit(EXIT_FAILURE);
            }
        }
        token = strtok(NULL, ESH_TOK_DELIM);
    }
    tokens[position] = NULL;
    return tokens;
}