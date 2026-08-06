#include<stdio.h>;
#include<time.h>

extern void compute(int* arr, float* far, int rows, int cols);
int rows, cols;
int num = 12;
static int arr[3000][3000];
static float farr[3000][3000];
time_t startC, endC, startA, endA;

int main() {
    printf("Enter the number of rows: ");
    scanf_s("%d", &rows);
    printf("Enter the number of columns: ");
    scanf_s("%d", &cols);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            arr[i][j] = num%64;
            num++;
        }
    }
    clock_t startC = clock();
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            farr[i][j] = arr[i][j] / 255.0;
        }
    }
    clock_t endC = clock();
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%.2f ", farr[i][j]);
        }
        printf("\n");
    }

    clock_t startA = clock();
    compute(&arr[0][0], &farr[0][0], rows, cols);
    clock_t endA = clock();


	printf("C execution time: %.20f seconds\n", (double)(endC - startC) / CLOCKS_PER_SEC);
    printf("Assembly execution time: %.20f seconds\n", (double)(endA - startA) / CLOCKS_PER_SEC);

    return 0;
}
