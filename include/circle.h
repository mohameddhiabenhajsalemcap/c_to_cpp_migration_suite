#ifndef CIRCLE_H
#define CIRCLE_H

#include "shape.h"

typedef struct Circle {
    Shape base;
    double r;
} Circle;

Circle* Circle_new(double x, double y, double r);
void    Circle_init(Circle *c, double x, double y, double r);
void    Circle_free(Circle *c);

#endif /* CIRCLE_H */
