#ifndef SHELL_H
#define SHELL_H

/**
 * @brief Builtin command: change directory.
 * @param args List of args.  args[0] is "cd".  args[1] is the directory.
 * @return Always returns 1, to continue executing.
 */
int esh_cd(char **args);

/**
 * @brief Builtin command: print help.
 * @return Always returns 1, to continue executing.
 */
int esh_help(char **args);

/**
 * @brief Builtin command: exit.
 * @return Always returns 0, to terminate execution.
 */
int esh_exit(char **args);

#endif /* SHELL_H */