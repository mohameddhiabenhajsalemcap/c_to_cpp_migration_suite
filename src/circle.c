#include "circle.h"
#include <stdlib.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static const char* circle_name(const Shape *s) {
    (void)s; return "Circle";
}

static double circle_area(const Shape *s) {
    const Circle *c = (const Circle*)s;
    return M_PI * c->r * c->r;
}

static double circle_perimeter(const Shape *s) {
    const Circle *c = (const Circle*)s;
    return 2.0 * M_PI * c->r;
}

static void circle_move(Shape *s, double dx, double dy) {
    s->x += dx;
    s->y += dy;
}

static void circle_destroy(Shape *s) {
    /* Derived object allocated with malloc in Circle_new */
    free(s);
}

static const ShapeVTable CIRCLE_VT = {
    circle_area,
    circle_perimeter,
    circle_move,
    circle_destroy,
    circle_name
};

Circle* Circle_new(double x, double y, double r) {
    Circle *c = malloc(sizeof *c); /* implicit void* -> Circle* (OK in C, not in C++) */
    if (!c) return NULL;
    Circle_init(c, x, y, r);
    return c;
}

void Circle_init(Circle *c, double x, double y, double r) {
    Shape_init(&c->base, &CIRCLE_VT, x, y);
    c->r = r;
}

void Circle_free(Circle *c) {
    free(c);
}