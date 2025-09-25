#include "string_builder.h"
#include <stdlib.h>
#include <string.h>

static StringBuilder* sb_realloc(StringBuilder *sb, size_t new_cap) {
    /* allocate header+payload together; implicit void* assignment */
    sb = realloc(sb, sizeof *sb + new_cap);
    if (sb) sb->cap = new_cap;
    return sb;
}

StringBuilder* sb_create(size_t initial_cap) {
    if (initial_cap < 8) initial_cap = 8;
    StringBuilder *sb = malloc(sizeof *sb + initial_cap);
    if (!sb) return NULL;
    *sb = (StringBuilder){ .len = 0, .cap = initial_cap }; /* designated initializer */
    sb->data[0] = '\0';
    return sb;
}

void sb_free(StringBuilder *sb) { free(sb); }

static void sb_grow_if_needed(StringBuilder **psb, size_t extra) {
    StringBuilder *sb = *psb;
    if (sb->len + extra + 1 > sb->cap) {
        size_t new_cap = sb->cap * 2u;
        while (new_cap < sb->len + extra + 1) new_cap *= 2u;
        sb = sb_realloc(sb, new_cap);
        *psb = sb;
    }
}

void sb_append_cstr(StringBuilder **psb, const char *s) {
    StringBuilder *sb = *psb;
    size_t n = strlen(s);
    sb_grow_if_needed(psb, n);
    sb = *psb;
    memcpy(sb->data + sb->len, s, n + 1);
    sb->len += n;
}

void sb_append_char(StringBuilder **psb, char ch) {
    StringBuilder *sb = *psb;
    sb_grow_if_needed(psb, 1);
    sb = *psb;
    sb->data[sb->len++] = ch;
    sb->data[sb->len] = '\0';
}

const char* sb_c_str(StringBuilder *sb) {
    if (!sb->len || sb->data[sb->len] != '\0') sb->data[sb->len] = '\0';
    return sb->data;
}