
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <stdio.h>

int gray(unsigned char *img, int i) {
    return (299 * img[i] +
            587 * img[i+1] +
            114 * img[i+2]) / 1000;
}

int main() {
    int w, h, ch;

    unsigned char *img = stbi_load(
        "IMG_2318.jpg", &w, &h, &ch, 3
    );

    if (!img) {
        printf("Photo nahi mili!\n");
        return 1;
    }

    int nw = 160;
    int nh = h * nw / w;

    for (int y = 0; y < nh; y += 2) {
        for (int x = 0; x < nw; x++) {

            int px = x * w / nw;
            int py1 = y * h / nh;
            int py2 = (y + 1 < nh ? y + 1 : y)
                      * h / nh;

            int i1 = (py1 * w + px) * 3;
            int i2 = (py2 * w + px) * 3;

            int g1 = gray(img, i1);
            int g2 = gray(img, i2);

            // Increase brightness and contrast
            g1 = (g1 - 128) * 12 / 10 + 150;
            g2 = (g2 - 128) * 12 / 10 + 150;

            if (g1 < 0) g1 = 0;
            if (g1 > 255) g1 = 255;
            if (g2 < 0) g2 = 0;
            if (g2 > 255) g2 = 255;

            printf(
                "\033[38;2;%d;%d;%dm"
                "\033[48;2;%d;%d;%dm▀",
                g1, g1, g1,
                g2, g2, g2
            );
        }

        printf("\033[0m\n");
    }

    stbi_image_free(img);
    return 0;
}
