#include "point.h"
#include <math.h>

static double sqr(double v) { return v*v; }

double Point_distance(Point a, Point b) {
    return sqrt(sqr(b.x - a.x) + sqr(b.y - a.y));
}

void Point_move(Point *p, double dx, double dy) {
    p->x += dx; p->y += dy;
}

void Point_translate_many(Point *restrict pts, size_t n, double dx, double dy) {
    for (size_t i = 0; i < n; ++i) {
        pts[i].x += dx;
        pts[i].y += dy;
    }
}
