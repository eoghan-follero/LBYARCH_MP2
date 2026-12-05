#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

// External x86-64 assembly function
extern void imgCvtGrayInttoFloat(int h, int w, unsigned char* input, float* output);

// C reference version of the conversion (For comparison)
void conversionRef(int h, int w, unsigned char* input, float* output) {
    int pixelCount = h * w;
    int i;

    // Divide each pixel by 255.0f to normalize into a 0.0-1.0 float
    for (i = 0; i < pixelCount; i++)
        output[i] = input[i] / 255.0f;
}

// Compares C and ASM output arrays to verify accuracy
int verifyOutput(float* cOutput, float* asmOutput, int pixelCount) {
    int i;
    float delta;

    for (i = 0; i < pixelCount; i++) {
        delta = cOutput[i] - asmOutput[i];

        // Allow a tolerance for comparing results
        if (delta > 0.000001f || delta < -0.000001f) {
            printf("Mismatch error: Index %d, cOutput = %.6f, asmOutput = %.6f\n", i, cOutput[i], asmOutput[i]);

            return 0;
        }
    }
    return 1;
}

// Generates a random h x w image, times both ASM and C across 30 runs, and checks correctness.
void testPerformance(int h, int w) {
    int runs = 30;
    int pixelCount = h * w;
    LARGE_INTEGER freq, start, end;
    double asmMs = 0.0, cMs = 0.0;
    int i;

    // Allocate memory for the input image and both output arrays
    unsigned char* input = malloc(pixelCount * sizeof(unsigned char));
    float* cOutput = malloc(pixelCount * sizeof(float));
    float* asmOutput = malloc(pixelCount * sizeof(float));

    if (input == NULL || cOutput == NULL || asmOutput == NULL) {
        printf("Error: Memory allocation failed.\n");
        free(input);
        free(cOutput);
        free(asmOutput);
        return;
    }

    // Fill the image with random 8-bit pixel values
    for (i = 0; i < pixelCount; i++)
        input[i] = (unsigned char)(rand() % 256);

    // Get hardware timer frequency (ticks per second)
    QueryPerformanceFrequency(&freq);

    // Time the x86-64 ASM function over 30 runs and get time in milliseconds
    for (i = 0; i < runs; i++) {
        QueryPerformanceCounter(&start);
        imgCvtGrayInttoFloat(h, w, input, asmOutput);
        QueryPerformanceCounter(&end);

        asmMs += (double)(end.QuadPart - start.QuadPart) * 1000.0 / (double)freq.QuadPart;
    }

    // Time the C reference function over 30 runs and get time in milliseconds
    for (i = 0; i < runs; i++) {
        QueryPerformanceCounter(&start);
        conversionRef(h, w, input, cOutput);
        QueryPerformanceCounter(&end);

        cMs += (double)(end.QuadPart - start.QuadPart) * 1000.0 / (double)freq.QuadPart;
    }

    // Verify ASM output and C output
    int flag = verifyOutput(cOutput, asmOutput, pixelCount);

    printf("Size %d x %d | ASM Average: %.6f ms | C Average: %.6f ms | Output: ", h, w, asmMs / runs, cMs / runs);

    if (flag)
        printf("Pass\n");
    else
        printf("Fail\n");

    // Free allocated memory
    free(input);
    free(asmOutput);
    free(cOutput);
}

int main(void) {
    int h, w, i, j, value;
    int pixelCount;

    printf("Enter height and width: ");
    scanf("%d %d", &h, &w);

    // Validate image dimensions
    if (h <= 0 || w <= 0) {
        printf("Height and width should both be greater than 0.\n");
        return 1;
    }

    pixelCount = h * w;

    // Allocate heap memory
    unsigned char* input = malloc(pixelCount * sizeof(unsigned char));
    float* cOutput = malloc(pixelCount * sizeof(float));
    float* asmOutput = malloc(pixelCount * sizeof(float));

    if (input == NULL || cOutput == NULL || asmOutput == NULL) {
        printf("Error: Memory allocation failed.\n");
        free(input);
        free(cOutput);
        free(asmOutput);
        return 1;
    }

    // Read pixel values from user
    printf("Enter %d pixel values:\n", pixelCount);

    for (i = 0; i < pixelCount; i++) {
        scanf(" ,");    // For whitespaces, commas
        scanf("%d", &value);

        input[i] = (unsigned char)value;    // Store as 8-bit unsigned integer
    }

    // Run both x86-64 ASM and C functions
    imgCvtGrayInttoFloat(h, w, input, asmOutput);
    conversionRef(h, w, input, cOutput);

    printf("\nOutput (x86-64):\n");

    // Display x86-64 output
    for (i = 0; i < h; i++) {
        for (j = 0; j < w; j++) {
            printf("%.2f", asmOutput[i * w + j]); // Convert 2D to 1D array index

            if (j < w - 1)
                printf(" ");
        }
        printf("\n");
    }

    printf("\nOutput (C Reference):\n");

    // Display C reference output
    for (i = 0; i < h; i++) {
        for (j = 0; j < w; j++) {
            printf("%.2f", cOutput[i * w + j]);

            if (j < w - 1)
                printf(" ");
        }
        printf("\n");
    }

    // Check if ASM output matches C reference output
    if (verifyOutput(cOutput, asmOutput, pixelCount))
        printf("\nOutput: Pass\n");
    else
        printf("\nOutput: Fail\n");

    // Clean up memory
    free(input);
    free(cOutput);
    free(asmOutput);

    printf("\nPerformance Results: \n");
    srand((unsigned int)time(NULL));

    // Benchmark and verify required image sizes
    testPerformance(10, 10);
    testPerformance(100, 100);
    testPerformance(1000, 1000);

    return 0;
}