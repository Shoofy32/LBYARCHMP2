#include<stdio.h>;
#include<time.h>

extern void imgCvtGrayInttoFloat(int* arr, float* far, int rows, int cols);
int rows, cols;
static int arr[1000][1000];
static float farr[1000][1000];
static float farr2[1000][1000];
float cTime=0, aTime=0;
time_t startC, endC, startA, endA;

int main() {
    printf("Enter the number of rows: ");
    scanf_s("%d", &rows);
    printf("Enter the number of columns: ");
    scanf_s("%d", &cols);

	printf("Looping 30 times\n");
    for (int k = 0; k < 30; k++) {
        int num = 12;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                arr[i][j] = num % 255;
                num += 4;
            }
        }
        clock_t startC = clock();
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                farr[i][j] = arr[i][j] / 255.0;
            }
        }

        printf("C output:\n");
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                printf("%.2f ", farr[i][j]);
            }
            printf("\n");
        }
        clock_t endC = clock();

        clock_t startA = clock();
        imgCvtGrayInttoFloat(&arr[0][0], &farr2[0][0], rows, cols);

        printf("Assembly output:\n");
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                printf("%.2f ", farr2[i][j]);
            }
            printf("\n");
        }
        clock_t endA = clock();

        printf("C execution time: %.3f seconds\n", (double)(endC - startC) / CLOCKS_PER_SEC);
        printf("Assembly execution time: %.3f seconds\n", (double)(endA - startA) / CLOCKS_PER_SEC);
		cTime += (double)(endC - startC) / CLOCKS_PER_SEC;
		aTime += (double)(endA - startA) / CLOCKS_PER_SEC;
		printf("Loop %d\n", k + 1);
    }
    printf("\n30 loops have passed, showing average execution times\n\n");

	cTime /= 30;
	aTime /= 30;
	printf("Average C execution time: %.3f seconds\n", cTime);
	printf("Average Assembly execution time: %.3f seconds\n", aTime);

    return 0;
}
