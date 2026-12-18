#define _GNU_SOURCE
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <limits.h>
#include <sys/types.h>
#include <pwd.h>
#include <fcntl.h>
#include <sys/stat.h>

#include "history.h"
#include "log_error.h"

#define HISTORY_FILENAME ".esh_history"

static history_state_t history_state = { .fd = -1 };

static int get_home_path(char path_to_history_file[], size_t path_size){
    const char *home_path = getenv("HOME");
    
    if(home_path == NULL || home_path[0] == '\0'){
        struct passwd *pw = getpwuid(getuid());
        if (pw != NULL && pw->pw_dir != NULL) {
            home_path = pw->pw_dir;
        }
    }

    if(home_path == NULL || home_path[0] == '\0'){
        home_path = "/tmp";
    }

    int written = snprintf(path_to_history_file,  path_size, "%s/%s", home_path, HISTORY_FILENAME);
    if( written < 0){
        LOG_ERROR(errno, "snprintf failed");
        return -1;
    } else if ((size_t)written >= path_size){
        LOG_ERROR(ENAMETOOLONG, "snprintf failed");
        return -1;
    }
    return 0;
}

int history_init(void){
    char path_to_history_file[PATH_MAX];
    
    int valid_path = get_home_path(path_to_history_file, sizeof(path_to_history_file));
    if( valid_path < 0 ){
        return -1;
    }
    int history_fd = open(path_to_history_file, O_CREAT | O_APPEND | O_WRONLY, 0644);
    if( history_fd == -1){
        LOG_ERROR(errno, "open() failed");
        return -1;
    }
    history_state.fd = history_fd;
    return 0;
}

int history_save(const char *raw_line){
    if (history_state.fd == -1) {
        LOG_ERROR(EBADF, "History file not initialized");
        return -1;
    }
    if(raw_line == NULL || raw_line[0] == '\0'){
        return 0;
    }

    size_t raw_line_len = strlen(raw_line);
    char raw_line_plus_newline_char[raw_line_len + 2];
    int needed = snprintf(raw_line_plus_newline_char, raw_line_len + 2, "%s\n", raw_line);
    if( needed < 0){
        LOG_ERROR(errno, "snprintf failed");
        return -1;
    } else if ((size_t)needed >= sizeof(raw_line_plus_newline_char)){
        LOG_ERROR(ENAMETOOLONG, "snprintf failed");
        return -1;
    }
    
    ssize_t written = write(history_state.fd, raw_line_plus_newline_char, needed);
    if(written == -1){
        LOG_ERROR(errno, "write() failed");
        history_close();
        return -1;
    } else if(written > (ssize_t)needed){
        LOG_ERROR(ENAMETOOLONG, "write() failed");
        history_close();
        return -1;
    }

    return 0;
}

int history_close(void){
    if (history_state.fd == -1) {
        return 0;
    }

    if (close(history_state.fd) == -1) {
        LOG_ERROR(errno, "close() failed");
        history_state.fd = -1;
        return -1;
    }

    history_state.fd = -1;
    return 0;
}
