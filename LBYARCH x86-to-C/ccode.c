#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>
#include<math.h>
#include<time.h>

extern void imgCvtGrayIntToDouble(const uint8_t* input, double* output, int height, int width);

int main(void)
{
	//if scanfs will not be used; sample set of input values from the spec
	int height = 3, width = 4;
	uint8_t sample[] = { 64,  89,  114, 84,
						140, 166, 191, 84,
						216, 242, 38,  84 };

	double* output = (double*)malloc(height * width * sizeof(double));
	if (output == NULL)
	{
		printf("Memory allocation failed\n");
		return 1;
	}

	imgCvtGrayIntToDouble(sample, output, height, width);

	printf("Output:\n");
	for (int r = 0; r < height; r++) {
		for (int c = 0; c < width; c++)
		{
			printf("%.2f ", output[r * width + c]); //in so far theres no .asm, %d... sample[]
		}
		printf("\n");
	}

	int correct = 1;
	for (int i = 0; i < height * width; i++) {
		if (fabs(output[i] - sample[i] / 255.0) > 1e-12) {
			correct = 0;
			break;
		}
	}
	printf("\nCorrectness: %s\n", correct ? "YES" : "NO");
	free(output);

	return 0;
}


