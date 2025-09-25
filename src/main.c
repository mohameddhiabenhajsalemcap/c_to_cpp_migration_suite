#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "shape.h"
#include "circle.h"
#include "rectangle.h"
#include "logger.h"
#include "string_builder.h"
#include "point.h"
#include "packet.h"
#include "keywords.h"

static int cmp_int(const void *a, const void *b) {
    int ia = *(const int*)a;
    int ib = *(const int*)b;
    return (ia > ib) - (ia < ib);
}

int main(void) {
    /* Logger (opaque pointer pattern) */
    Logger *lg = Logger_create_file("migration_log.txt");
    if (!lg) { fprintf(stderr, "Failed to create logger\n"); return 1; }
    Logger_log(lg, "Starting migration test program");

    /* Polymorphism via vtable-like struct function pointers */
    Shape *shapes[3];
    shapes[0] = (Shape*)Circle_new(0.0, 0.0, 3.0);
    shapes[1] = (Shape*)Rectangle_new(1.0, 2.0, 3.0, 4.0);
    shapes[2] = (Shape*)Circle_new(-1.0, -2.0, 1.5);

    for (size_t i = 0; i < 3; ++i) {
        Logger_log(lg, "%s: area=%.3f perimeter=%.3f", Shape_name(shapes[i]), Shape_area(shapes[i]), Shape_perimeter(shapes[i]));
        Shape_move(shapes[i], 1.0, -0.5);
    }

    /* StringBuilder using flexible array member + realloc */
    StringBuilder *sb = sb_create(16);
    sb_append_cstr(&sb, "Hello, ");
    sb_append_cstr(&sb, "world");
    sb_append_char(&sb, '!');
    Logger_log(lg, "SB says: %s (len=%zu cap=%zu)", sb_c_str(sb), sb->len, sb->cap);

    /* Point API: designated initializers and compound literals (C-only) */
    Point p1 = (Point){ .x = 0.0, .y = 0.0 }; /* compound literal -> not valid in standard C++ */
    Point p2 = { .x = 3.0, .y = 4.0 };        /* designated initializer -> not valid in C++17 */
    double d = POINT_DISTANCE(p1, p2);
    Logger_log(lg, "Distance p1->p2 = %.3f", d);

    Point pts[3] = { {0,0}, {1,1}, {2,2} };
    Point_translate_many(pts, 3, 0.5, -0.25);

    /* Packet header with bitfields/union */
    Header h; h.raw = 0; /* zero init */
    h.bits.version = 1; h.bits.type = 5; h.bits.flags = 0x1F; h.bits.length = 512;
    Logger_log(lg, "Header raw=0x%08X version=%u type=%u flags=0x%X length=%u", h.raw, h.bits.version, h.bits.type, h.bits.flags, h.bits.length);

    /* WeirdNames with C identifiers that are C++ keywords */
    WeirdNames wn = {0};
    wn.class = 7;
    wn.private = 11;
    Logger_log(lg, "WeirdNames: class=%d private=%d", wn.class, wn.private);

    /* void* implicit conversions from malloc/realloc */
    int n = 8;
    int *arr = malloc(n * (int)sizeof *arr); /* implicit void* */
    for (int i = 0; i < n; ++i) arr[i] = n - i;
    qsort(arr, (size_t)n, sizeof *arr, cmp_int);
    Logger_log(lg, "Sorted ints: %d %d %d %d %d %d %d %d", arr[0], arr[1], arr[2], arr[3], arr[4], arr[5], arr[6], arr[7]);
    int newn = 12;
    arr = realloc(arr, (size_t)newn * sizeof *arr); /* implicit void* */
    for (int i = n; i < newn; ++i) arr[i] = i*i;

    /* Cleanup */
    for (size_t i = 0; i < 3; ++i) Shape_delete(shapes[i]);
    free(arr);
    sb_free(sb);
    Logger_log(lg, "Exiting migration test program");
    Logger_close(lg);

    /* Print something to stdout so CI can assert */
    printf("OK\n");
    return 0;
}