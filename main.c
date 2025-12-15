#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define GRADIENT_STR " `.-':_,^=;><+!rc*/z?sLTv)J7(|Fi{C}fI31tlu[neoZ5Yxjya]2ESwqkP6h9d4VpOGbUAKXHm8RD#$Bg0MNWQ%&@"
#define GRADIENT_LEN 94

// Returns average brightness of a block
unsigned char avg_block_brightness(unsigned char *img, long height, long width, long c_lin, long c_col, long scale)
{
    unsigned char avg;
    long sum = 0, nr_px = 0;

    for (int l = 0; l < scale; l++)
    {
        for (int c = 0; c < scale; c++)
        {
            // Calculate current position
            long cur_y = c_lin + l;
            long cur_x = c_col + c;
            if (cur_y >= height || cur_x >= width) continue;

            // Current position in image array
            long n_pix = (cur_y * width) + cur_x;
            long index = n_pix * 3;

            // Red Green and Blue values
            unsigned char r = img[index];
            unsigned char g = img[index + 1];
            unsigned char b = img[index + 2];
        
            // Brightness
            unsigned char brightness = (r + g + b) / 3;

            // Average brightness
            sum += brightness;
            nr_px++;
        }
    }

    // Return average brightness
    return (unsigned char)(sum / nr_px);
}

int main(void)
{
    int width, height, collection;

    // Read Scale + File
    int scale;
    char abs[101];
    printf("Scale (1:n): ");
    scanf("%d", &scale);
    printf("File: ");
    scanf("%s", abs);

    char *gradient = GRADIENT_STR;
    size_t gradient_len = strlen(gradient);
    
    unsigned char *img = stbi_load(abs, &width, &height, &collection, 3);
    if (!img)
    {
        perror("Couldn't continue.");
        return 1;
    }

    for (int line = 0; line < height; line += scale)
    {
        for (int col = 0; col < width; col += scale)
        {
            unsigned char avg_brightness = avg_block_brightness(img, height, width, line, col, scale);
            double d_index = (avg_brightness / 255.0) * gradient_len;
            long mapto_char = (long)d_index;

            printf("%c ", gradient[mapto_char]);
        }
        printf("\n");
    }

    stbi_image_free(img);
    return 0;
}