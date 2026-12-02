#include <math.h>
#include <stdlib.h>
#include "raster.h"

int draw_line(Grid *grid, Point start, Point end) {
    if (!grid_contains(start) || !grid_contains(end))
        return 0;

    int dx = abs(end.x - start.x);
    int dy = abs(end.y - start.y);
    int step_x = end.x >= start.x ? 1 : -1;
    int step_y = end.y >= start.y ? 1 : -1;
    int along_x = dx >= dy;
    int steps = along_x ? dx : dy;
    int other = along_x ? dy : dx;
    int error = 2 * other - steps;
    Point point = start;

    grid->pixels[point.y][point.x] = LINE_PIXEL;
    for (int i = 0; i < steps; i++) {
        if (along_x)
            point.x += step_x;
        else
            point.y += step_y;

        if (error >= 0) {
            if (along_x)
                point.y += step_y;
            else
                point.x += step_x;
            error -= 2 * steps;
        }

        error += 2 * other;
        grid->pixels[point.y][point.x] = LINE_PIXEL;
    }
    return steps + 1;
}

int draw_dda(Grid *grid, Point start, Point end) {
    if (!grid_contains(start) || !grid_contains(end))
        return 0;

    int dx = end.x - start.x;
    int dy = end.y - start.y;
    int steps = abs(dx) >= abs(dy) ? abs(dx) : abs(dy);

    grid->pixels[start.y][start.x] = LINE_PIXEL;
    for (int i = 1; i <= steps; i++) {
        int x = (int)lround(start.x + i * dx / (double)steps);
        int y = (int)lround(start.y + i * dy / (double)steps);
        grid->pixels[y][x] = LINE_PIXEL;
    }
    return steps + 1;
}

void draw_contour(Grid *grid, const Point vertices[], int n) {
    for (int i = 0; i < n; i++)
        draw_line(grid, vertices[i], vertices[(i + 1) % n]);
}

int fill_area(Grid *grid, Point seed, char color, int neighbors) {
    static const Point shifts[EIGHT_NEIGHBORS] = {
        {1, 0}, {-1, 0}, {0, 1}, {0, -1},
        {1, 1}, {-1, 1}, {1, -1}, {-1, -1}
    };
    if (!grid_contains(seed) || (neighbors != FOUR_NEIGHBORS && neighbors != EIGHT_NEIGHBORS))
        return 0;

    char old_color = grid->pixels[seed.y][seed.x];
    if (old_color == LINE_PIXEL || old_color == color)
        return 0;

    Point *stack = malloc(sizeof(Point) * GRID_WIDTH * GRID_HEIGHT);
    if (stack == NULL)
        return 0;

    int stackSize = 0;
    int count = 1;
    grid->pixels[seed.y][seed.x] = color;
    stack[stackSize++] = seed;

    while (stackSize > 0) {
        Point point = stack[--stackSize];
        for (int i = 0; i < neighbors; i++) {
            Point next = {point.x + shifts[i].x, point.y + shifts[i].y};
            if (grid_contains(next) && grid->pixels[next.y][next.x] == old_color) {
                grid->pixels[next.y][next.x] = color;
                stack[stackSize++] = next;
                count++;
            }
        }
    }

    free(stack);
    return count;
}

int fill_scanline(Grid *grid, const Point vertices[]) {
    int count = 0;

    for (int y = 0; y < GRID_HEIGHT; y++) {
        double cross[TRIANGLE_SIZE];
        int n = 0;

        for (int i = 0; i < TRIANGLE_SIZE; i++) {
            Point a = vertices[i];
            Point b = vertices[(i + 1) % TRIANGLE_SIZE];
            if (a.y > b.y) {
                Point temp = a;
                a = b;
                b = temp;
            }
            if (y >= a.y && y < b.y)
                cross[n++] = a.x + (y - a.y) * (b.x - a.x) / (double)(b.y - a.y);
        }

        if (n != 2)
            continue;
        double left = cross[0];
        double right = cross[1];
        if (left > right) {
            left = cross[1];
            right = cross[0];
        }

        for (int x = 0; x < GRID_WIDTH; x++) {
            if (x > left && x < right && grid->pixels[y][x] == EMPTY_PIXEL) {
                grid->pixels[y][x] = FILLED_PIXEL;
                count++;
            }
        }
    }
    return count;
}

void fill_outside(Grid *grid, char color) {
    for (int x = 0; x < GRID_WIDTH; x++) {
        Point point = {x, 0};
        fill_area(grid, point, color, FOUR_NEIGHBORS);
        point.y = GRID_HEIGHT - 1;
        fill_area(grid, point, color, FOUR_NEIGHBORS);
    }
    for (int y = 0; y < GRID_HEIGHT; y++) {
        Point point = {0, y};
        fill_area(grid, point, color, FOUR_NEIGHBORS);
        point.x = GRID_WIDTH - 1;
        fill_area(grid, point, color, FOUR_NEIGHBORS);
    }
}
