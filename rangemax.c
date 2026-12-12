#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

static int range_stats(const long long *vals, size_t n, long long *mx,
                       long long *mn, long long *range) {
    size_t i;
    long long max_value, min_value;

    if (vals == NULL || n == 0 || mx == NULL || mn == NULL || range == NULL) {
        return -1;
    }

    max_value = min_value = vals[0];
    for (i = 1; i < n; ++i) {
        if (vals[i] > max_value) max_value = vals[i];
        if (vals[i] < min_value) min_value = vals[i];
    }
    if (min_value < 0 && max_value > LLONG_MAX + min_value) {
        return -1;
    }

    *mx = max_value;
    *mn = min_value;
    *range = max_value - min_value;
    return 0;
}

static int append_char(char **token, size_t *length, size_t *capacity, int ch) {
    char *grown;
    size_t new_capacity;

    if (*length + 1 >= *capacity) {
        new_capacity = *capacity == 0 ? 32 : *capacity * 2;
        if (new_capacity < *capacity) return -1;
        grown = realloc(*token, new_capacity);
        if (grown == NULL) return -1;
        *token = grown;
        *capacity = new_capacity;
    }
    (*token)[(*length)++] = (char)ch;
    return 0;
}

static int parse_file(FILE *file, long long **values, size_t *count) {
    char *token = NULL;
    size_t token_length = 0, token_capacity = 0;
    size_t values_capacity = 0;
    int ch, in_token = 0, status = -1;

    *values = NULL;
    *count = 0;
    while ((ch = fgetc(file)) != EOF) {
        if (ch == '\0') goto done;
        if (isspace((unsigned char)ch)) {
            if (in_token) {
                char *end;
                long long value;
                long long *grown;

                token[token_length] = '\0';
                errno = 0;
                value = strtoll(token, &end, 10);
                if (token == end || *end != '\0' || errno == ERANGE) goto done;
                if (*count == values_capacity) {
                    size_t new_capacity = values_capacity == 0 ? 16 : values_capacity * 2;
                    if (new_capacity < values_capacity ||
                        new_capacity > (size_t)-1 / sizeof(**values)) goto done;
                    grown = realloc(*values, new_capacity * sizeof(**values));
                    if (grown == NULL) goto done;
                    *values = grown;
                    values_capacity = new_capacity;
                }
                (*values)[(*count)++] = value;
                token_length = 0;
                in_token = 0;
            }
        } else {
            in_token = 1;
            if (append_char(&token, &token_length, &token_capacity, ch) != 0) goto done;
        }
    }
    if (ferror(file)) goto done;
    if (in_token) {
        char *end;
        long long value;
        long long *grown;

        token[token_length] = '\0';
        errno = 0;
        value = strtoll(token, &end, 10);
        if (token == end || *end != '\0' || errno == ERANGE) goto done;
        if (*count == values_capacity) {
            size_t new_capacity = values_capacity == 0 ? 16 : values_capacity * 2;
            if (new_capacity < values_capacity ||
                new_capacity > (size_t)-1 / sizeof(**values)) goto done;
            grown = realloc(*values, new_capacity * sizeof(**values));
            if (grown == NULL) goto done;
            *values = grown;
        }
        (*values)[(*count)++] = value;
    }
    status = 0;

done:
    free(token);
    if (status != 0) {
        free(*values);
        *values = NULL;
        *count = 0;
    }
    return status;
}

#ifndef RANGEMAX_NO_MAIN
int main(int argc, char **argv) {
    FILE *file;
    long long *values = NULL;
    size_t count = 0;
    long long max_value, min_value, range;

    if (argc != 2) {
        fprintf(stderr, "usage: rangemax-c.exe <file>\n");
        return 2;
    }
    file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "error: cannot open file\n");
        return 1;
    }
    if (parse_file(file, &values, &count) != 0) {
        fprintf(stderr, "error: invalid or out-of-range integer\n");
        fclose(file);
        return 1;
    }
    fclose(file);
    if (count == 0) {
        fprintf(stderr, "error: no integers found\n");
        free(values);
        return 1;
    }
    if (range_stats(values, count, &max_value, &min_value, &range) != 0) {
        fprintf(stderr, "error: range does not fit in long long\n");
        free(values);
        return 1;
    }
    printf("max %lld\nmin %lld\nrange %lld\n", max_value, min_value, range);
    free(values);
    return 0;
}
#endif
