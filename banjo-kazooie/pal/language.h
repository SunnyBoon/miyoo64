#ifndef BK_PAL_LANGUAGE_H
#define BK_PAL_LANGUAGE_H
#include <stdio.h>

/* One digit in the original dialogue order, shared with the Onion selector. */
static inline int bk_read_language(const char *dir)
{
    char path[544];
    snprintf(path, sizeof(path), "%s/language", dir);
    FILE *f = fopen(path, "r");
    if (!f) return -1;
    int c = fgetc(f);
    int valid = c >= '0' && c <= '2' && fgetc(f) == EOF && !ferror(f);
    fclose(f);
    return valid ? c - '0' : -1;
}

static inline void bk_write_language(const char *dir, int choice)
{
    if (choice < 0 || choice > 2 || bk_read_language(dir) == choice) return;
    char path[544], temp[544];
    snprintf(path, sizeof(path), "%s/language", dir);
    snprintf(temp, sizeof(temp), "%s/language.tmp", dir);
    FILE *f = fopen(temp, "w");
    if (!f) return;
    int ok = fputc('0' + choice, f) != EOF;
    if (fclose(f) || !ok || rename(temp, path)) remove(temp);
}
#endif
