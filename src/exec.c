#include <sys/wait.h>
#include <unistd.h>
#include <sys/types.h>
#include <stdlib.h>
#include <errno.h>

#include "exec.h"
#include "log_error.h"

int esh_launch(char **args){
    int status;
    pid_t pid = fork();
    if (pid < 0) {
        LOG_ERROR(errno, "Error forking");
    } else if (pid == 0) {
        if (execvp(args[0], args) == -1) {
            LOG_ERROR(errno, "execvp failed");
        }
        _exit(EXIT_FAILURE);
    } else {
        do {
            waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }

    return 1;
}

int esh_execute(char **args){
    if (args[0] == NULL) {
        return 1;
    }
/* 
    for (int i = 0; i < NUM_BUILTINS; i++) {
        if (strcmp(args[0], builtin_str[i]) == 0) {
            return (*builtin_func[i])(args);
        }
    } */

    return esh_launch(args);
}