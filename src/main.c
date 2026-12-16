/***************************************************************************//**
  @file         main.c
  @author       Emir Dev
  @date         Saturday,  12 December 2026
  @brief        ESH (Emir SHell)
*******************************************************************************/

#include <sys/wait.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>

#include "history.h"
#include "lineedit.h"
#include "lexer.h"
#include "exec.h"

void esh_loop(void){
    char *line;
    char **args;
    int status;
    do {
        printf("➤ ");
        line = esh_read_line();
        history_save(line);
        args = esh_split_line(line);
        status = esh_execute(args);
        free(line);
        free(args);
    } while (status);
}

/**
 * @brief Main entry point.
 * @param argc Argument count.
 * @param argv Argument vector.
 * @return status code
 */
int main(void){
    // Load config files, if any.
    history_init();
    // Run command loop.
    esh_loop();

    // Perform any shutdown/cleanup.
    history_close();
    return EXIT_SUCCESS;
}

