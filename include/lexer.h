#ifndef LEXER_H
#define LEXER_H

#define ESH_TOK_BUFSIZE 64
#define ESH_TOK_DELIM " \t\r\n\a"
/**
 * @brief Split a line into tokens (very naively).
 * @param line The line.
 * @return Null-terminated array of tokens.
 */
char **esh_split_line(char *line);

#endif /* LEXER_H */