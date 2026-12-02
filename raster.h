#ifndef RASTER_H
#define RASTER_H

#include "grid.h"

#define TRIANGLE_SIZE 3
#define FOUR_NEIGHBORS 4
#define EIGHT_NEIGHBORS 8

int draw_line(Grid *grid, Point start, Point end);
int draw_dda(Grid *grid, Point start, Point end);
void draw_contour(Grid *grid, const Point vertices[], int n);
int fill_area(Grid *grid, Point seed, char color, int neighbors);
int fill_scanline(Grid *grid, const Point vertices[]);
void fill_outside(Grid *grid, char color);

#endif // RASTER_H
