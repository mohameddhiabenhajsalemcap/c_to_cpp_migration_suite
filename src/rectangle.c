#include "rectangle.h"
#include <stdlib.h>

static const char* rect_name(const Shape *s) {
    (void)s; return "Rectangle";
}

static double rect_area(const Shape *s) {
    const Rectangle *r = (const Rectangle*)s;
    return r->w * r->h;
}

static double rect_perimeter(const Shape *s) {
    const Rectangle *r = (const Rectangle*)s;
    return 2.0 * (r->w + r->h);
}

static void rect_move(Shape *s, double dx, double dy) {
    s->x += dx;
    s->y += dy;
}

static void rect_destroy(Shape *s) {
    free(s);
}

static const ShapeVTable RECT_VT = {
    rect_area,
    rect_perimeter,
    rect_move,
    rect_destroy,
    rect_name
};

Rectangle* Rectangle_new(double x, double y, double w, double h) {
    Rectangle *r = malloc(sizeof *r); /* implicit void* -> Rectangle* (OK in C, not in C++) */
    if (!r) return NULL;
    Rectangle_init(r, x, y, w, h);
    return r;
}

void Rectangle_init(Rectangle *r, double x, double y, double w, double h) {
    Shape_init(&r->base, &RECT_VT, x, y);
    r->w = w; r->h = h;
}

void Rectangle_free(Rectangle *r) {
    free(r);
}