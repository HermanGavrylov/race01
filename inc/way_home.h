#ifndef WAY_HOME_H
#define WAY_HOME_H

#include <unistd.h>
#include <stdlib.h>
#include <fcntl.h>
#include <stdbool.h>

typedef struct s_point {
    int x;
    int y;
} t_point;

typedef struct s_maze {
    char **grid;
    int **dist;
    int rows;
    int cols;
} t_maze;

int mx_atoi(const char *str);
void mx_printerr(const char *s);
int mx_strlen(const char *s);
void mx_printstr(const char *s);
void mx_printint(int n);

#endif
