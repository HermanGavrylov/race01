#include "../inc/way_home.h"

int mx_strlen(const char *s) {
    int i = 0;
    while (s && s[i]) i++;
    return i;
}

void mx_printerr(const char *s) {
    write(2, s, mx_strlen(s));
}

void mx_printstr(const char *s) {
    write(1, s, mx_strlen(s));
}

int mx_atoi(const char *str) {
    int res = 0;
    for (int i = 0; str[i] >= '0' && str[i] <= '9'; ++i)
        res = res * 10 + str[i] - '0';
    return res;
}

void mx_printint(int n) {
    if (n == 0) { write(1, "0", 1); return; }
    char buf[12];
    int i = 0;
    while (n > 0) {
        buf[i++] = (n % 10) + '0';
        n /= 10;
    }
    while (--i >= 0) write(1, &buf[i], 1);
}
