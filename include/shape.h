#ifndef SHAPE_H
#define SHAPE_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Shape Shape;

typedef struct ShapeVTable {
    double (*area)(const Shape *self);
    double (*perimeter)(const Shape *self);
    void   (*move)(Shape *self, double dx, double dy);
    void   (*destroy)(Shape *self);
    const char* (*name)(const Shape *self);
} ShapeVTable;

struct Shape {
    const ShapeVTable *vptr; /* vtable pointer */
    double x, y;              /* position */
};

/* Base methods that forward to the vtable */
void   Shape_init(Shape *s, const ShapeVTable *vptr, double x, double y);
void   Shape_move(Shape *s, double dx, double dy);
double Shape_area(const Shape *s);
double Shape_perimeter(const Shape *s);
const char* Shape_name(const Shape *s);
void   Shape_delete(Shape *s);

#ifdef __cplusplus
}
#endif

#endif /* SHAPE_H */