#include "logger.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Logger {
    FILE *fp;
    int   level;
    int   class; /* identifier that is a C++ keyword -> should be renamed in migration */
};

static void logger_write(Logger *lg, const char *prefix, const char *fmt, va_list ap) {
    if (!lg || !lg->fp) return;
    fputs(prefix, lg->fp);
    vfprintf(lg->fp, fmt, ap);
    fputc('\n', lg->fp);
    fflush(lg->fp);
}

Logger* Logger_create_file(const char *path) {
    Logger *lg = malloc(sizeof *lg); /* implicit void* */
    if (!lg) return NULL;
    memset(lg, 0, sizeof *lg);
    lg->fp = fopen(path, "w");
    lg->level = 0;
    lg->class = 42; /* arbitrary */
    if (!lg->fp) {
        free(lg);
        return NULL;
    }
    return lg;
}

void Logger_set_level(Logger *lg, int level) { if (lg) lg->level = level; }
int  Logger_level(const Logger *lg) { return lg ? lg->level : -1; }

void Logger_log(Logger *lg, const char *fmt, ...) {
    if (!lg) return;
    va_list ap; va_start(ap, fmt);
    logger_write(lg, "[LOG] ", fmt, ap);
    va_end(ap);
}

void Logger_vlog(Logger *lg, const char *fmt, va_list ap) {
    logger_write(lg, "[LOG] ", fmt, ap);
}

void Logger_close(Logger *lg) {
    if (!lg) return;
    if (lg->fp) fclose(lg->fp);
    free(lg);
}