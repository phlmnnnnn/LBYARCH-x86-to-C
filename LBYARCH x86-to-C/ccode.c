#TODO: c version of asm for correctness check 

#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>
#include<math.h>
#include<time.h>

extern void imgCvtGrayIntToDouble(const uint8_t* input, double* output, int height, int width);

static double convertcurr_ms(void) {
	struct timespec t;
	timespec_get(&t, TIME_UTC);
	return t.tv_sec * 1000.0 + t.tv_nsec / 1e6;
}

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

	#CORECTNESS CHECK
	int correct = 1;
	for (int i = 0; i < height * width; i++) {
		if (fabs(output[i] - sample[i] / 255.0) > 1e-12) {
			correct = 0;
			break;
		}
	}
	printf("\nCorrectness: %s\n", correct ? "YES" : "NO");
	free(output);

	/* ---------- timing, 30 runs per size ---------- */
	printf("\n\nTiming:\n");
	int sizes[] = { 10, 100, 1000 };
	const int runs = 30;
	srand(12345);

	for (int s = 0; s < 3; s++) {
		int n = sizes[s];

		//memory alocation for in and out
		uint8_t* input = (uint8_t*)malloc((size_t)n * n * sizeof(uint8_t));
		double* output = (double*)malloc((size_t)n * n * sizeof(double));
		double* ref_output = (double*)malloc((size_t)n * n * sizeof(double));
		if (input == NULL || output == NULL || ref_output == NULL) {
			printf("Memory allocation failed for size %d\n", n);
			free(input);
			free(output);
			free(ref_output);
			return 1;
		}

		// fill with random values
		for (int i = 0; i < n * n; i++) {
			input[i] = rand() % 256;
		}

		//time
		double total_time = 0.0;
		for (int r = 0; r < runs; r++) {
			double start_time = convertcurr_ms();
			imgCvtGrayIntToDouble(input, output, n, n);  // only the asm call is timed
			double end_time = convertcurr_ms();
			total_time += (end_time - start_time);
		}

		// correctness check: plain C reference vs asm output
		int correct = 1;
		for (int i = 0; i < n * n; i++) {
			ref_output[i] = input[i] / 255.0;
			if (fabs(output[i] - ref_output[i]) > 1e-12) {
				correct = 0;
				break;
			}
		}

		printf("Size: %d x %d, Average Time (%d runs): %f ms, Correct: %s\n",
			n, n, runs, total_time / runs, correct ? "YES" : "NO");

		free(input);
		free(output);
		free(ref_output);
	}
	return 0;
}
