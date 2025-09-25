#ifndef LOGGER_H
#define LOGGER_H

#include <stdarg.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Logger Logger; /* opaque */

Logger* Logger_create_file(const char *path);
void    Logger_set_level(Logger *lg, int level);
int     Logger_level(const Logger *lg);
void    Logger_log(Logger *lg, const char *fmt, ...);
void    Logger_vlog(Logger *lg, const char *fmt, va_list ap);
void    Logger_close(Logger *lg);

#ifdef __cplusplus
}
#endif

#endif /* LOGGER_H */