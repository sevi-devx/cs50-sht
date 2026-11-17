#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define BLOCK_SIZE 512

int main(int argc, char *argv[])
{
    // Ensure correct usage
    if (argc != 2)
    {
        printf("Usage: ./recover FILE\n");
        return 1;
    }

    // Open memory card file
    FILE *card = fopen(argv[1], "r");
    if (card == NULL)
    {
        printf("Could not open file %s.\n", argv[1]);
        return 1;
    }

    // Create a buffer for a block of data
    uint8_t buffer[BLOCK_SIZE];

    // File pointer for recovered JPEG images
    FILE *img = NULL;

    // Buffer to hold generated filenames like "000.jpg\0" (8 bytes total)
    char filename[8];

    // Counter for number of images found
    int image_count = 0;

    // Read 512-byte blocks continuously until reaching end-of-file
    while (fread(buffer, 1, BLOCK_SIZE, card) == BLOCK_SIZE)
    {
        // Check if block marks the start of a new JPEG
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff && (buffer[3] & 0xf0) == 0xe0)
        {
            // If already writing to a JPEG, close it
            if (img != NULL)
            {
                fclose(img);
            }

            // Create new filename and open output file
            sprintf(filename, "%03i.jpg", image_count);
            img = fopen(filename, "w");
            if (img == NULL)
            {
                fclose(card);
                printf("Could not create output image.\n");
                return 1;
            }

            image_count++;
        }

        // Write current block to open image file if active
        if (img != NULL)
        {
            fwrite(buffer, 1, BLOCK_SIZE, img);
        }
    }

    // Close remaining open files
    if (img != NULL)
    {
        fclose(img);
    }
    fclose(card);

    return 0;
}
