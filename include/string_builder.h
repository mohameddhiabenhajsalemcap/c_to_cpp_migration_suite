#ifndef STRING_BUILDER_H
#define STRING_BUILDER_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Flexible-array-member based string builder */
typedef struct StringBuilder {
    size_t len;
    size_t cap;
    char   data[]; /* FAM (valid C99, invalid in standard C++) */
} StringBuilder;

StringBuilder* sb_create(size_t initial_cap);
void sb_free(StringBuilder *sb);

/* Pass pointer-to-pointer because realloc may move it */
void sb_append_cstr(StringBuilder **psb, const char *s);
void sb_append_char(StringBuilder **psb, char ch);
const char* sb_c_str(StringBuilder *sb); /* ensures NUL terminator inside buffer */

#ifdef __cplusplus
}
#endif

#endif /* STRING_BUILDER_H */
