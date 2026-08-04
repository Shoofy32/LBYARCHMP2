#include<stdio.h>;
#include<time.h>

extern void compute();
int rows, cols;
int num = 12;
static int arr[3000][3000];
static float farr[3000][3000];
time_t start, end;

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
	start = time(NULL);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            farr[i][j] = arr[i][j] / 255.0;
        }
    }
    end = time(NULL);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%.2f ", farr[i][j]);
        }
        printf("\n");
    }
    

	printf("C execution time: %.20f seconds\n", difftime(end,start));

    return 0;
}