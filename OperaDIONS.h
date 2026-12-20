#ifndef OPERADIONS_H
#define OPERADIONS_H

#include "TGA.h"

void info(const Image *img);
int bw(Image *img);
int crop(Image *img, int x, int y, int w, int h);
int copy(Image *img, int x1, int y1, int w, int h, int x2, int y2);
int move(Image *img, int dx, int dy);
int resize(Image *img, int w, int h);

#endif