#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include "OperaDIONS.h"

static int wrap(int values, int dim) {
    int r = values % dim;
    return (r < 0) ? (r + dim) : r;
}

void info(const Image *img) {
    if (!img) return;
    printf("%dx%d\n", img->width, img->height);
}

int bw(Image *img) {
    if (!img || !img->pixels || img->width <= 0 || img->height <= 0) return 0;
    size_t CC = (size_t)img->width * (size_t)img->height;
    for (size_t i = 0; i < CC; i++) {
        uint8_t Avarage = (uint8_t)(((int)img->pixels[i].red +
                                    (int)img->pixels[i].green +
                                    (int)img->pixels[i].blue) / 3);
        img->pixels[i].red = Avarage;
        img->pixels[i].green = Avarage;
        img->pixels[i].blue = Avarage;
    }
    return 1;
}

int crop(Image *img, int x, int y, int w, int h) {
    if (!img || !img->pixels || img->width <= 0 || img->height <= 0) return 0;
    if (x < 0 || y < 0 || w <= 0 || h <= 0) return 0;
    if (x + w > img->width || y + h > img->height) return 0;

    Pixel *dist = malloc((size_t)w * (size_t)h * sizeof(Pixel));
    if (!dist) return 0;
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            dist[(size_t)i * (size_t)w + (size_t)j] =
                img->pixels[(size_t)(y + i) * (size_t)img->width + (size_t)(x + j)];
        }
    }
    free(img->pixels);
    img->pixels = dist;
    img->width = w;
    img->height = h;
    return 1;
}

int copy(Image *img, int x1, int y1, int w, int h, int x2, int y2) {
    if (!img || !img->pixels || img->width <= 0 || img->height <= 0) return 0;
    if (x1 < 0 || y1 < 0 || w <= 0 || h <= 0 || x2 < 0 || y2 < 0 ||
        x1 + w > img->width || y1 + h > img->height ||
        x2 + w > img->width || y2 + h > img->height) return 0;

    Pixel *Tempooo = malloc((size_t)w * (size_t)h * sizeof(Pixel));
    if (!Tempooo) return 0;

    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            Tempooo[(size_t)i * (size_t)w + (size_t)j] =
                img->pixels[(size_t)(y1 + i) * (size_t)img->width + (size_t)(x1 + j)];
        }
    }

    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) {
            img->pixels[(size_t)(y2 + i) * (size_t)img->width + (size_t)(x2 + j)] =
                Tempooo[(size_t)i * (size_t)w + (size_t)j];
        }
    }
    free(Tempooo);
    return 1;
}

int move(Image *img, int dx, int dy) {
    if (!img || !img->pixels || img->width <= 0 || img->height <= 0) return 0;
    Pixel *dist = malloc((size_t)img->width * (size_t)img->height * sizeof(Pixel));
    if (!dist) return 0;

    for (int i = 0; i < img->height; i++) {
        int source_Y = wrap(i - dx, img->height);
        for (int j = 0; j < img->width; j++) {
            int source_X = wrap(j - dy, img->width);
            dist[(size_t)i * (size_t)img->width + (size_t)j] =
                img->pixels[(size_t)source_Y * (size_t)img->width + (size_t)source_X];
        }
    }

    free(img->pixels);
    img->pixels = dist;
    return 1;
}

int resize(Image *img, int w, int h) {
    if (!img || !img->pixels || img->width <= 0 || img->height <= 0) return 0;
    if (w <= 0 || h <= 0) return 0;
    Pixel *dist = malloc((size_t)w * (size_t)h * sizeof(Pixel));
    if (!dist) return 0;

    for (int i = 0; i < h; i++) {
        int source_Y = (int)(((double)i / (double)h) * (double)img->height);
        if (source_Y >= img->height) source_Y = img->height - 1;
        for (int j = 0; j < w; j++) {
            int source_X = (int)(((double)j / (double)w) * (double)img->width);
            if (source_X >= img->width) source_X = img->width - 1;
            dist[(size_t)i * (size_t)w + (size_t)j] =
                img->pixels[(size_t)source_Y * (size_t)img->width + (size_t)source_X];
        }
    }
    free(img->pixels);
    img->pixels = dist;
    img->width = w;
    img->height = h;
    return 1;
}