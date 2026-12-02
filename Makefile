lab01.exe: main.o grid.o raster.o
	gcc main.o grid.o raster.o -o lab01.exe -lm

main.o: main.c grid.h raster.h
	gcc main.c -c

grid.o: grid.c grid.h
	gcc grid.c -c

raster.o: raster.c raster.h grid.h
	gcc raster.c -c

.PHONY: run clean

run: lab01.exe
	.\lab01.exe

clean:
	del /Q main.o grid.o raster.o lab01.exe
