#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "OperaDIONS.h"
#include "TGA.h"

static void strip(char *s) {
    if (!s) return;
    s[strcspn(s, "\r\n")] = '\0';
}

static void trim(char *s) {
    if (!s) return;
    size_t len = strlen(s);
    while (len > 0 && isspace((unsigned char)s[len - 1])) s[--len] = '\0';

    size_t start = 0;
    while (s[start] != '\0' && isspace((unsigned char)s[start])) start++;

    if (start > 0) {
        memmove(s, s + start, strlen(s + start) + 1);
    }
}

int main(int argc, char *argv[]) {
    const char *input = NULL;
    const char *output = NULL;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--input") == 0) {
            if (input != NULL || i + 1 >= argc || argv[i + 1][0] == '\0') {
                fprintf(stderr, "CHYBAAAAA\n");
                return 1;
            }
            input = argv[++i];
        } else if (strcmp(argv[i], "--output") == 0) {
            if (output != NULL || i + 1 >= argc || argv[i + 1][0] == '\0') {
                fprintf(stderr, "CHYBAAA\n");
                return 1;
            }
            output = argv[++i];
        } else {
            fprintf(stderr, "Whos 'now that argument broski %s\n", argv[i]);
            return 1;
        }
    }

    if (!input || !output) {
        fprintf(stderr, "Broski ./photoshop --input vstup.tga --output vystup.tga\n");
        return 1;
    }

    Image img = {0};
    if(!Load(input, &img)){
        fprintf(stderr,"Chyba chyba, chuba s obrazkem mamamia\n");
        return 1;
    }

    info(&img);

    char buf[256];
    while (fgets(buf, sizeof(buf), stdin) != NULL) {
        strip(buf);
        trim(buf);
        if (buf[0] == '\0') continue;

        if (strcmp(buf, "info") == 0) {
            info(&img);
        } else if (strcmp(buf, "bw") == 0) {
            if (!bw(&img)) {
                fprintf(stderr, "bw failed\n");
            }
        } else if (strcmp(buf, "save") == 0) {
            if (!Save(output, &img)) {
                fprintf(stderr, "save failed, try again\n");
            }
        } else if (strcmp(buf, "exit") == 0) {
            if (!Save(output, &img)) {
                fprintf(stderr, "save failed on exit\n");
                FREE(&img);
                return 1;
            }
            break;
        } else if (strncmp(buf, "resize ", 7) == 0) {
            int w = 0, h = 0;
            if (sscanf(buf + 7, "%d,%d", &w, &h) != 2 || !resize(&img, w, h)) {
                fprintf(stderr, "Invalid resize arguments, try again\n");
            }
        } else if (strncmp(buf, "crop ", 5) == 0) {
            int x = 0, y = 0, w = 0, h = 0;
            if (sscanf(buf + 5, "%d,%d,%d,%d", &x, &y, &w, &h) != 4 ||
                !crop(&img, x, y, w, h)) {
                fprintf(stderr, "Invalid crop arguments, try again\n");
            }
        } else if (strncmp(buf, "copy ", 5) == 0) {
            int x1 = 0, y1 = 0, w = 0, h = 0, x2 = 0, y2 = 0;
            if (sscanf(buf + 5, "%d,%d,%d,%d %d,%d", &x1, &y1, &w, &h, &x2, &y2) != 6 ||
                !copy(&img, x1, y1, w, h, x2, y2)) {
                fprintf(stderr, "Invalid copy arguments, try again\n");
            }
        } else if (strncmp(buf, "move ", 5) == 0) {
            int x = 0, y = 0;
            if (sscanf(buf + 5, "%d,%d", &x, &y) != 2 || !move(&img, x, y)) {
                fprintf(stderr, "Invalid move arguments, try again\n");
            }
        } else {
            fprintf(stderr, "Unknown command, try again\n");
        }
    }

    FREE(&img);
    return 0;
}