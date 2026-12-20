#ifndef TGA_H
#define TGA_H

#include <stddef.h>
#include <stdint.h>

typedef uint8_t byte;

typedef struct {
    byte id_length;
    byte color_map_type;
    byte image_type;
    byte color_map[5];
    byte x_origin[2];
    byte y_origin[2];
    byte width[2];
    byte height[2];
    byte depth;
    byte descriptor;
} TGAHeader;

typedef struct {
    byte blue;
    byte green;
    byte red;
} Pixel;

_Static_assert(sizeof(TGAHeader) == 18, "TGAHeader musi mit 18 bajtu");
_Static_assert(sizeof(Pixel) == 3, "Pixel musi mit 3 bajty");

typedef struct {
    int width;
    int height;
    Pixel *pixels;
} Image;

int Load(const char *path, Image *img);
int Save(const char *path, const Image *img);
void FREE(Image *img);

#endif