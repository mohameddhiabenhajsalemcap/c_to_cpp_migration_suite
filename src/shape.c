#include "shape.h"
#include <stdlib.h>

void Shape_init(Shape *s, const ShapeVTable *vptr, double x, double y) {
    s->vptr = vptr;
    s->x = x;
    s->y = y;
}

void Shape_move(Shape *s, double dx, double dy) {
    if (s && s->vptr && s->vptr->move) s->vptr->move(s, dx, dy);
}

double Shape_area(const Shape *s) {
    return (s && s->vptr && s->vptr->area) ? s->vptr->area(s) : 0.0;
}

double Shape_perimeter(const Shape *s) {
    return (s && s->vptr && s->vptr->perimeter) ? s->vptr->perimeter(s) : 0.0;
}

const char* Shape_name(const Shape *s) {
    return (s && s->vptr && s->vptr->name) ? s->vptr->name(s) : "Shape";
}

void Shape_delete(Shape *s) {
    if (s && s->vptr && s->vptr->destroy) s->vptr->destroy(s);
}
