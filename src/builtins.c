#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <errno.h>
#include <unistd.h>

#include "builtins.h"
#include "log_error.h"

static char *builtin_str[] = {
    "cd",
    "help",
    "exit"
};

/* 
static int (*builtin_func[]) (char **) = {
    &esh_cd,
    &esh_help,
    &esh_exit
};
*/

#define NUM_BUILTINS (sizeof(builtin_str) / sizeof(builtin_str[0]))

int esh_cd(char **args){
    if (args[1] == NULL) {
        LOG_ERROR(errno, "esh: expected argument to \"cd\"\n");
    } else {
        if (chdir(args[1]) != 0) {
            LOG_ERROR(errno, "failed chdir command");
        }
    }
    return 1;
}

int esh_help(char **args){
    (void) *args;
    printf("Emir Dev's ESH\n");
    printf("Type program names and arguments, and hit enter.\n");
    printf("The following are built in:\n");
    for (size_t i = 0; i < NUM_BUILTINS; ++i) {
        printf("  %s\n", builtin_str[i]);
    }
    printf("Use the man command for information on other programs.\n");
    return 1;
}

int esh_exit(char **args){
    (void) *args;
    return 0;
}