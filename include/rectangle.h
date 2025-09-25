#ifndef RECTANGLE_H
#define RECTANGLE_H

#include "shape.h"

typedef struct Rectangle {
    Shape base;
    double w, h;
} Rectangle;

Rectangle* Rectangle_new(double x, double y, double w, double h);
void       Rectangle_init(Rectangle *r, double x, double y, double w, double h);
void       Rectangle_free(Rectangle *r);

#endif /* RECTANGLE_H */
