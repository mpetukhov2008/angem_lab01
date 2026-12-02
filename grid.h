#ifndef GRID_H
#define GRID_H

#define GRID_WIDTH 40
#define GRID_HEIGHT 20

#define EMPTY_PIXEL '.'
#define LINE_PIXEL '#'
#define FILLED_PIXEL '*'

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    char pixels[GRID_HEIGHT][GRID_WIDTH];
} Grid;

void grid_clear(Grid *grid);
int grid_contains(Point point);
void grid_print(const Grid *grid);
void grid_save_pgm(const Grid *grid);

#endif // GRID_H
