#ifndef LOG_ERROR_H
#define LOG_ERROR_H

#include <stdio.h>
#include <string.h>

/**
 * @brief Logs a formatted error message with file, function, line, and errno string.
 *
 * @param status Integer error code `errno` passed to `strerror()`.
 * @param msg    Custom string literal or `const char *` describing the context.
 */
#define LOG_ERROR(status, msg) do { \
	fprintf(stderr, "[ERROR] FILE: %s; FUNC: %s; LINE: %d; (%s): %s\n", \
		__FILE__, __func__, __LINE__, strerror(status), (msg)); \
} while (0)

#endif /* LOG_ERROR_H */
