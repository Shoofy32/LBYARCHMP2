#include<stdio.h>;
#include<time.h>

extern void compute(int arr[][1000], int rows, int cols);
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
	startC = time(NULL);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            farr[i][j] = arr[i][j] / 255.0;
        }
    }
    endC = time(NULL);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%.2f ", farr[i][j]);
        }
        printf("\n");
    }

	startA = time(NULL);
    compute(arr, rows, cols);
	endA = time(NULL);


	printf("C execution time: %.20f seconds\n", difftime(endC,startC));

    return 0;
}