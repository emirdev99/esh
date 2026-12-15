#ifndef HISTORY_H
#define HISTORY_H

typedef struct {
    int fd;
} history_state_t;

int history_init(void);
int history_save(const char **raw_line);
int history_close(void);

#endif /* HISTORY_H */