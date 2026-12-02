#include <stdio.h>
#include "grid.h"

#define PGM_BLACK 0
#define PGM_GRAY 128
#define PGM_WHITE 255
#define PGM_ROW_PART 10
#define PGM_FILENAME "lab01_grid.pgm"

void grid_clear(Grid *grid) {
    for (int y = 0; y < GRID_HEIGHT; y++) {
        for (int x = 0; x < GRID_WIDTH; x++)
            grid->pixels[y][x] = EMPTY_PIXEL;
    }
}

int grid_contains(Point point) {
    return point.x >= 0 && point.x < GRID_WIDTH && point.y >= 0 && point.y < GRID_HEIGHT;
}

void grid_print(const Grid *grid) {
    for (int y = GRID_HEIGHT - 1; y >= 0; y--) {
        printf("%2d ", y);
        for (int x = 0; x < GRID_WIDTH; x++)
            printf("%3c", grid->pixels[y][x]);
        printf("\n");
    }

    printf("   ");
    for (int x = 0; x < GRID_WIDTH; x++)
        printf("%3d", x);
    printf("\n");
}

void grid_save_pgm(const Grid *grid) {
    FILE *f = fopen(PGM_FILENAME, "w");
    if (f == NULL) {
        printf("Не удалось сохранить картинку.\n");
        return;
    }

    fprintf(f, "P2\n%d %d\n%d\n", GRID_WIDTH, GRID_HEIGHT, PGM_WHITE);
    for (int y = GRID_HEIGHT - 1; y >= 0; y--) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            int color = PGM_WHITE;
            if (grid->pixels[y][x] == LINE_PIXEL)
                color = PGM_BLACK;
            if (grid->pixels[y][x] == FILLED_PIXEL)
                color = PGM_GRAY;

            fprintf(f, "%d ", color);
            if ((x + 1) % PGM_ROW_PART == 0 || x == GRID_WIDTH - 1)
                fprintf(f, "\n");
        }
    }

    int error = ferror(f);
    if (fclose(f) != 0 || error) {
        remove(PGM_FILENAME);
        printf("Не удалось записать картинку.\n");
    } else {
        printf("Изображение сохранено: %s\n", PGM_FILENAME);
    }
}
