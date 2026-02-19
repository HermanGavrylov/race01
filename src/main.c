#include "../inc/way_home.h"

static void error_exit(const char *msg) {
    mx_printerr(msg);
    mx_printerr("\n");
    exit(1);
}

int main(int argc, char *argv[]) {
    if (argc != 6) error_exit("usage: ./way_home [file_name] [x1] [y1] [x2] [y2]");

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) error_exit("map does not exist");

    char buf[100000];
    int size = read(fd, buf, 100000);
    close(fd);
    if (size <= 0) error_exit("map does not exist");

    int rows = 0, cols = 0, line_cols = 0;
    for (int i = 0; i < size; i++) {
        if (buf[i] == '\n') {
            if (line_cols > 0) {
                if (rows == 0) cols = line_cols;
                else if (line_cols != cols) error_exit("map error");
                rows++;
                line_cols = 0;
            }
        } else if (buf[i] == '#' || buf[i] == '.') {
            line_cols++;
        } else if (buf[i] != ',' && buf[i] != '\r') {
            error_exit("map error");
        }
    }
    if (line_cols > 0) {
        if (rows > 0 && line_cols != cols) error_exit("map error");
        if (rows == 0) cols = line_cols;
        rows++;
    }

    int x1 = mx_atoi(argv[2]), y1 = mx_atoi(argv[3]);
    int x2 = mx_atoi(argv[4]), y2 = mx_atoi(argv[5]);

    if (x1 < 0 || y1 < 0 || x1 >= cols || y1 >= rows || x2 < 0 || y2 < 0 || x2 >= cols || y2 >= rows)
        error_exit("points are out of map range");

    char **grid = malloc(sizeof(char*) * rows);
    int **dist = malloc(sizeof(int*) * rows);
    int k = 0;
    for (int i = 0; i < rows; i++) {
        grid[i] = malloc(cols);
        dist[i] = malloc(sizeof(int) * cols);
        for (int j = 0; j < cols; j++) {
            while (k < size && (buf[k] == ',' || buf[k] == '\n' || buf[k] == '\r')) k++;
            grid[i][j] = buf[k++];
            dist[i][j] = -1;
        }
    }

    if (grid[y1][x1] == '#') error_exit("entry point cannot be an obstacle");
    if (grid[y2][x2] == '#') error_exit("exit point cannot be an obstacle");

    t_point *q = malloc(sizeof(t_point) * rows * cols);
    int head = 0, tail = 0, max_d = 0;
    dist[y1][x1] = 0;
    q[tail++] = (t_point){x1, y1};

    int dx[] = {0, 0, 1, -1}, dy[] = {1, -1, 0, 0};
    while (head < tail) {
        t_point curr = q[head++];
        if (dist[curr.y][curr.x] > max_d) max_d = dist[curr.y][curr.x];
        for (int i = 0; i < 4; i++) {
            int nx = curr.x + dx[i], ny = curr.y + dy[i];
            if (nx >= 0 && nx < cols && ny >= 0 && ny < rows && grid[ny][nx] == '.' && dist[ny][nx] == -1) {
                dist[ny][nx] = dist[curr.y][curr.x] + 1;
                q[tail++] = (t_point){nx, ny};
            }
        }
    }

    if (dist[y2][x2] == -1) error_exit("route not found");

    mx_printstr("dist="); mx_printint(max_d); mx_printstr("\n");
    mx_printstr("exit="); mx_printint(dist[y2][x2]); mx_printstr("\n");

    int cx = x2, cy = y2;
    while (cx != x1 || cy != y1) {
        grid[cy][cx] = '*';
        for (int i = 0; i < 4; i++) {
            int nx = cx + dx[i], ny = cy + dy[i];
            if (nx >= 0 && nx < cols && ny >= 0 && ny < rows && dist[ny][nx] == dist[cy][cx] - 1) {
                cx = nx; cy = ny; break;
            }
        }
    }
    grid[y1][x1] = '*';

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (dist[i][j] == max_d) {
                if (grid[i][j] == '*') grid[i][j] = 'X';
                else grid[i][j] = 'D';
            }
        }
    }

    int out = open("path.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) write(out, &grid[i][j], 1);
        write(out, "\n", 1);
    }
    close(out);

    for (int i = 0; i < rows; i++) { free(grid[i]); free(dist[i]); }
    free(grid); free(dist); free(q);

    return 0;
}
