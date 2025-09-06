#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    // Loop over all pixels
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Take average of red, green, blue
            int avrg =
                round((image[i][j].rgbtBlue + image[i][j].rgbtGreen + image[i][j].rgbtRed) / 3.0);

            // Upload pixel values
            image[i][j].rgbtBlue = avrg;
            image[i][j].rgbtGreen = avrg;
            image[i][j].rgbtRed = avrg;
        }
    }
    return;
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    // Loop over all pixels
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Take original colour values
            int originalBlue = image[i][j].rgbtBlue;
            int originalGreen = image[i][j].rgbtGreen;
            int originalRed = image[i][j].rgbtRed;

            // Convert colours to sepia
            // Blue to sepia
            int sepiaBlue = round(.272 * originalRed + .534 * originalGreen + .131 * originalBlue);

            if (sepiaBlue > 255)
            {
                sepiaBlue = 255;
            }

            // Green to sepia
            int sepiaGreen = round(.349 * originalRed + .686 * originalGreen + .168 * originalBlue);

            if (sepiaGreen > 255)
            {
                sepiaGreen = 255;
            }

            // Red to sepia
            int sepiaRed = round(.393 * originalRed + .769 * originalGreen + .189 * originalBlue);

            if (sepiaRed > 255)
            {
                sepiaRed = 255;
            }

            // Upload pixel values
            image[i][j].rgbtBlue = sepiaBlue;
            image[i][j].rgbtGreen = sepiaGreen;
            image[i][j].rgbtRed = sepiaRed;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    // Image copy
    RGBTRIPLE img_copy[height][width];

    // Loop over all pixels to create a copy of the image
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            img_copy[i][j] = image[i][j];
        }
    }

    // Loop over all pixels to reflect the image
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Don't reflex the very middle pixels when row width is odd
            if (width % 2 != 0 && j == (width - 1) / 2)
            {
                continue;
            }

            image[i][j] = img_copy[i][width - 1 - j];
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    // Image copy
    RGBTRIPLE img_copy[height][width];

    // Loop over all pixels to create a copy of the image
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            img_copy[i][j] = image[i][j];
        }
    }

    // Blur the image using the blur box
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            float sum_blue = 0;
            float sum_green = 0;
            float sum_red = 0;
            float counter = 0;

            // Box height
            for (int k = -1; k < 2; k++)
            {
                // Box width
                for (int l = -1; l < 2; l++)
                {
                    // Do not count values outside the edges
                    if ((i + k < 0 || i + k > height - 1) || (j + l < 0 || j + l > width - 1))
                    {
                        continue;
                    }

                    // Sum clolour values
                    sum_blue += image[i + k][j + l].rgbtBlue;
                    sum_green += image[i + k][j + l].rgbtGreen;
                    sum_red += image[i + k][j + l].rgbtRed;
                    counter++;
                }
            }

            // Get average of colours
            int avrg_blue = round(sum_blue / counter);
            int avrg_green = round(sum_green / counter);
            int avrg_red = round(sum_red / counter);

            // Assign the average values to copy of an image
            img_copy[i][j].rgbtBlue = avrg_blue;
            img_copy[i][j].rgbtGreen = avrg_green;
            img_copy[i][j].rgbtRed = avrg_red;
        }
    }

    // Loop to update the image
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j].rgbtBlue = img_copy[i][j].rgbtBlue;
            image[i][j].rgbtGreen = img_copy[i][j].rgbtGreen;
            image[i][j].rgbtRed = img_copy[i][j].rgbtRed;
        }
    }

    return;
}
