#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>
#include<math.h>
#include<time.h>

extern void imgCvtGrayIntToDouble(const uint8_t* input, double* output, int height, int width);

void imgCvtGrayIntToDouble_C(const uint8_t* input, double* output, int height, int width) {
	for (int i = 0; i < height * width; i++) {
		output[i] = input[i] / 255.0;
	}
}

static double convertcurr_ms(void) {
	struct timespec t;
	timespec_get(&t, TIME_UTC);
	return t.tv_sec * 1000.0 + t.tv_nsec / 1e6;
}

static int checkMatch(const double* a, const double* b, int count) {
	for (int i = 0; i < count; i++) {
		if (fabs(a[i] - b[i]) > 1e-12) {
			return 0;
		}
	}
	return 1;
}

int main(void)
{
	//if scanfs will not be used; sample set of input values from the spec
	int height = 3, width = 4;
	uint8_t sample[] = { 64,  89,  114, 84,
						140, 166, 191, 84,
						216, 242, 38,  84 };

	double* sample_output_ASM = (double*)malloc((size_t)height * width * sizeof(double));
	double* sample_output_C = (double*)malloc((size_t)height * width * sizeof(double));
	if (sample_output_ASM == NULL || sample_output_C == NULL)
	{
		printf("Memory allocation failed\n");
		free(sample_output_ASM);
		free(sample_output_C);
		return 1;
	}

	imgCvtGrayIntToDouble(sample, sample_output_ASM, height, width);
	imgCvtGrayIntToDouble_C(sample, sample_output_C, height, width);

	printf("Output in ASM:\n");
	for (int r = 0; r < height; r++) {
		for (int c = 0; c < width; c++)
		{
			printf("%.2f ", sample_output_ASM[r * width + c]);
		}
		printf("\n");
	}

	printf("\nOutput in C:\n");
	for (int r = 0; r < height; r++) {
		for (int c = 0; c < width; c++)
		{
			printf("%.2f ", sample_output_C[r * width + c]);
		}
		printf("\n");
	}

	//CORRECTNESS CHECK
	printf("\nCorrectness: %s\n",
		checkMatch(sample_output_ASM, sample_output_C, height * width) ? "YES" : "NO");

	free(sample_output_ASM);
	free(sample_output_C);

	/* ---------- timing, 30 runs per size ---------- */
	printf("\n\nPerformance Analysis:\n");
	int sizes[] = { 10, 100, 1000 };
	const int runs = 30;
	srand(12345);

	for (int s = 0; s < 3; s++) 
	{
		int n = sizes[s];

		//memory allocation for in and out
		uint8_t* input = (uint8_t*)malloc((size_t)n * n * sizeof(uint8_t));
		double* output_ASM = (double*)malloc((size_t)n * n * sizeof(double));
		double* ref_output_C = (double*)malloc((size_t)n * n * sizeof(double));
		if (input == NULL || output_ASM == NULL || ref_output_C == NULL) {
			printf("Memory allocation failed for size %d\n", n);
			free(input);
			free(output_ASM);
			free(ref_output_C);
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
			imgCvtGrayIntToDouble(input, output_ASM, n, n);  // only the asm call is timed
			double end_time = convertcurr_ms();
			total_time += (end_time - start_time);
		}
		
		// correctness check (after the timed runs)
		imgCvtGrayIntToDouble_C(input, ref_output_C, n, n);
		int size_correct = checkMatch(output_ASM, ref_output_C, n * n);

		printf("Size: %d x %d  | Average Time (%d runs): %f ms | Correct: %s\n",
			n, n, runs, total_time / runs, size_correct ? "YES" : "NO");

		// 10 x 10 input and both oututs (ASM AND C)

		if (n == 10) {
			printf("\n\nExample of correctness check:\n");
			printf("Input (10 x 10):\n");
			for (int r = 0; r < n; r++) {
				for (int c = 0; c < n; c++)
					printf("%3d ", input[r * n + c]);
				printf("\n");
			}
			printf("\nOutput in ASM (10 x 10):\n");
			for (int r = 0; r < n; r++) {
				for (int c = 0; c < n; c++)
					printf("%.2f ", output_ASM[r * n + c]);
				printf("\n");
			}
			printf("\nOutput in C (10 x 10):\n");
			for (int r = 0; r < n; r++) {
				for (int c = 0; c < n; c++)
					printf("%.2f ", ref_output_C[r * n + c]);
				printf("\n");
			}
			printf("\n\n");
		}

		free(input);
		free(output_ASM);
		free(ref_output_C);
	}
	return 0;
}

