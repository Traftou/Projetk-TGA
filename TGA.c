#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TGA.h"

void FREE(Image *img){
    if(!img) return;
    free(img->pixels);
    img->pixels = NULL;
    img->width = 0;
    img->height = 0;
}

static void Vertical_FLIP(Pixel *p, int w, int h){
    for(int y = 0; y < h/2; y++){
        Pixel *Top = p+(size_t)y * (size_t)w;
        Pixel *Bot = p+(size_t)(h - 1 - y) * (size_t)w;
        for(int x = 0; x < w; x++){
            Pixel TEMPO = Top[x];
            Top[x] = Bot[x];
            Bot[x] = TEMPO;
        }
    }
}

int Load(const char *zhol, Image *img){
    if(!zhol || !img) return 0;
    memset(img, 0 , sizeof(*img));
    FILE *file = fopen(zhol, "rb");
    if(!file) return 0;

    TGAHeader header;
    if(fread(&header, sizeof(header), 1, file) != 1){
        fclose(file);
        return 0;
    } 
    int width = header.width[0] | (header.width[1] << 8);
    int height = header.height[0] | (header.height[1] << 8);

    if(header.image_type != 2 || header.depth != 24 || header.color_map_type != 0 || width <= 0 || height <= 0){
        fprintf(stderr, "Yo, špatný formát TGA\n");
        fclose(file);
        return 0;
    }
    if(header.id_length > 0 && fseek(file, header.id_length, SEEK_CUR) != 0){
        fclose(file);
        return 0;
    }

    size_t C = (size_t)width * (size_t)height;
    Pixel *winx = malloc(C * sizeof(Pixel));
    if(!winx){
        fclose(file);
        return 0;
    }
    if(fread(winx, sizeof(Pixel), C, file) != C){
        free(winx);
        fclose(file);
        return 0;
    }
    fclose(file);

    if(!(header.descriptor & 0x20)) {
        Vertical_FLIP(winx, width, height);
    }

    img->width = width;
    img->height = height;
    img->pixels = winx;
    return 1;
}

int Save(const char *zhol, const Image *img){
    if(!zhol || !img || !img->pixels || img->width <= 0 || img->height <= 0 || img->width > 65535 || img->height > 65535) return 0;
    FILE *file = fopen(zhol, "wb");
    if(!file) return 0;

    TGAHeader header = {0};
    header.image_type = 2;
    header.width[0] = (byte)(img->width & 0xFF);
    header.width[1] = (byte)((img->width >> 8) & 0xFF);
    header.height[0] = (byte)(img->height & 0xFF);
    header.height[1] = (byte)((img->height >> 8) & 0xFF);
    header.depth = 24;
    header.descriptor = 0x20;

    size_t C = (size_t)img->width * (size_t)img->height;
    if(fwrite(&header, sizeof(header), 1, file) != 1 || fwrite(img->pixels, sizeof(Pixel), C, file) != C){
        fclose(file);
        return 0;
    }
    return fclose(file) == 0;
}