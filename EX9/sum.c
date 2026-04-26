#include <stdio.h>
#include <omp.h>

int main(){
    int rows, cols, d;
    printf("Enter rows and columns: ");
    scanf("%d %d", &rows, &cols);

    int mat[rows][cols];
    int r, c;

    printf("Enter matrix elements:\n");
    for(r = 0; r < rows; r++){
        for(c = 0; c < cols; c++){
            scanf("%d", &mat[r][c]);
        }
    }

    printf("Enter divisor value: ");
    scanf("%d", &d);

    if(d == 0){
        printf("Invalid divisor\n");
        return 0;
    }

    int result = 0;

    #pragma omp parallel for collapse(2) reduction(+:result)
    for(r = 0; r < rows; r++){
        for(c = 0; c < cols; c++){
            if(mat[r][c] % d == 0){
                result += mat[r][c];
            }
        }
    }

    printf("Sum of elements divisible by %d = %d\n", d, result);

    return 0;
}