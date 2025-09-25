#ifndef POINT_H
#define POINT_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Point { double x, y; } Point;

double Point_distance(Point a, Point b);
void   Point_move(Point *p, double dx, double dy);
void   Point_translate_many(Point *restrict pts, size_t n, double dx, double dy);

#define POINT_DISTANCE(a,b) Point_distance((a),(b))

#ifdef __cplusplus
}
#endif

#endif /* POINT_H */