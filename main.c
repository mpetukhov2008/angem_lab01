#include <stdio.h>
#include <math.h>
#include "grid.h"
#include "raster.h"

#define SQUARE_SIZE 4

static void print_menu(void) {
    printf("\n---МЕНЮ---\n");
    printf("1 - Нарисовать отрезок\n");
    printf("2 - Построить и залить треугольник\n");
    printf("3 - Выбрать связность заливки ромба\n");
    printf("4 - Проверить заливку квадрата\n");
    printf("5 - Сравнить Брезенхэма и DDA\n");
    printf("6 - Сравнить заливку от затравки и построчную\n");
    printf("7 - Сохранить последнее изображение в PGM\n");
    printf("0 - Выход\n");
    printf("Ваш выбор: ");
}

static Point read_point(const char *prompt) {
    Point p;
    while (1) {
        printf("%s ", prompt);
        if (scanf("%d %d", &p.x, &p.y) != 2) {
            scanf("%*s"); // выбрасываем неверный ввод из буфера
            printf("Введите два целых числа.\n");
            continue;
        }
        if (p.x >= 0 && p.x < GRID_WIDTH && p.y >= 0 && p.y < GRID_HEIGHT)
            return p;
        printf("Точка вне сетки. x: 0-%d, y: 0-%d.\n", GRID_WIDTH - 1, GRID_HEIGHT - 1);
    }
}

static int is_degenerate(Point a, Point b, Point c) {
    int area = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    return area == 0;
}

static void print_diff(const Grid *a, const Grid *b) {
    int count = 0;
    for (int y = GRID_HEIGHT - 1; y >= 0; y--)
        for (int x = 0; x < GRID_WIDTH; x++)
            if (a->pixels[y][x] != b->pixels[y][x])
                count++;
    printf("Различающихся клеток: %d\n", count);
}

int main() {
    Grid grid;
    int choice;

    while (1) {
        print_menu();
        if (scanf("%d", &choice) != 1) {
            scanf("%*s"); // выбрасываем неверный ввод из буфера
            printf("Введите номер пункта.\n");
            continue;
        }
        if (choice < 0 || choice > 7) {
            printf("Нет такой команды\n");
            continue;
        }

        switch (choice) {
        case 1: {
            Point a = read_point("Введите x и y начала отрезка:");
            Point b = read_point("Введите x и y конца отрезка:");
            grid_clear(&grid);
            int count = draw_line(&grid, a, b);
            printf("Брезенхэм:\n");
            grid_print(&grid);
            printf("Пикселей: %d\nДлина отрезка: %.2f пикселя\n",
                   count, hypot(b.x - a.x, b.y - a.y));
            break;
        }

        case 2: {
            Point a = read_point("Введите x и y первой вершины:");
            Point b = read_point("Введите x и y второй вершины:");
            Point c = read_point("Введите x и y третьей вершины:");
            if (is_degenerate(a, b, c)) {
                printf("Вершины лежат на одной прямой.\n");
                break;
            }
            Point vertices[TRIANGLE_SIZE] = {a, b, c};
            Point seed = read_point("Введите x и y точки внутри контура:");
            grid_clear(&grid);
            draw_contour(&grid, vertices, TRIANGLE_SIZE);
            printf("Контур треугольника:\n");
            grid_print(&grid);
            int count = fill_area(&grid, seed, FILLED_PIXEL, FOUR_NEIGHBORS);
            printf("Треугольник после 4-связной заливки:\n");
            grid_print(&grid);
            printf("Закрашено клеток: %d\n", count);
            break;
        }

        case 3: {
            Point vertices[SQUARE_SIZE] = {{4, 1}, {7, 4}, {4, 7}, {1, 4}};
            Point seed = {4, 4};
            printf("\n1 - 4-связная заливка\n");
            printf("2 - 8-связная заливка\n");
            printf("3 - Сравнить обе заливки\n");
            printf("0 - Назад\n");
            printf("Ваш выбор: ");
            scanf("%d", &choice);
            if (choice < 0 || choice > 3) {
                printf("Нет такой команды\n");
                break;
            }
            if (choice == 1 || choice == 3) {
                grid_clear(&grid);
                draw_contour(&grid, vertices, SQUARE_SIZE);
                fill_area(&grid, seed, FILLED_PIXEL, FOUR_NEIGHBORS);
                printf("4-связная заливка ромба:\n");
                grid_print(&grid);
            }
            if (choice == 2 || choice == 3) {
                grid_clear(&grid);
                draw_contour(&grid, vertices, SQUARE_SIZE);
                fill_area(&grid, seed, FILLED_PIXEL, EIGHT_NEIGHBORS);
                printf("8-связная заливка ромба:\n");
                grid_print(&grid);
            }
            break;
        }

        case 4: {
            Point vertices[SQUARE_SIZE] = {{2, 2}, {6, 2}, {6, 6}, {2, 6}};
            Point seed = {4, 4};
            grid_clear(&grid);
            draw_contour(&grid, vertices, SQUARE_SIZE);
            int count = fill_area(&grid, seed, FILLED_PIXEL, FOUR_NEIGHBORS);
            printf("Квадрат (2, 2)-(6, 6):\n");
            grid_print(&grid);
            printf("Закрашено клеток: %d\n", count);
            break;
        }

        case 5: {
            Point a = read_point("Введите x и y начала отрезка:");
            Point b = read_point("Введите x и y конца отрезка:");
            Grid dda;
            grid_clear(&grid);
            draw_line(&grid, a, b);
            printf("Брезенхэм:\n");
            grid_print(&grid);
            grid_clear(&dda);
            int count = draw_dda(&dda, a, b);
            printf("\nDDA:\n");
            grid_print(&dda);
            printf("Пикселей DDA: %d\n", count);
            printf("Различия (Брезенхэм -> DDA):\n");
            print_diff(&grid, &dda);
            break;
        }

        case 6: {
            Point a = read_point("Введите x и y первой вершины:");
            Point b = read_point("Введите x и y второй вершины:");
            Point c = read_point("Введите x и y третьей вершины:");
            if (is_degenerate(a, b, c)) {
                printf("Вершины лежат на одной прямой.\n");
                break;
            }
            Point vertices[TRIANGLE_SIZE] = {a, b, c};
            Point seed = read_point("Введите x и y точки внутри контура:");
            grid_clear(&grid);
            draw_contour(&grid, vertices, TRIANGLE_SIZE);
            Grid contour = grid;
            printf("Контур треугольника:\n");
            grid_print(&grid);
            fill_area(&grid, seed, FILLED_PIXEL, FOUR_NEIGHBORS);
            printf("Заливка от затравки:\n");
            grid_print(&grid);
            fill_scanline(&contour, vertices);
            printf("\nПострочная заливка:\n");
            grid_print(&contour);
            printf("Различия (затравка -> построчная):\n");
            print_diff(&grid, &contour);
            break;
        }

        case 7:
            grid_save_pgm(&grid);
            break;

        case 0:
            printf("Выход\n");
            return 0;
        }
    }
}