#include <cs50.h>
#include <stdio.h>

int main(void)
{
    // Prompt user for height until they give a positive integer (>= 1)
    int height;
    do
    {
        height = get_int("Height: ");
    }
    while (height < 1);

    // Loop through each row of the pyramid
    for (int i = 0; i < height; i++)
    {
        // Print spaces (decreases each row)
        for (int j = 0; j < height - i - 1; j++)
        {
            printf(" ");
        }

        // Print hashes (increases each row)
        for (int k = 0; k < i + 1; k++)
        {
            printf("#");
        }

        // Move to the next line
        printf("\n");
    }
}
