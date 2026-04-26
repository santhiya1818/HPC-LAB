#include <stdio.h>
#include <omp.h>

int main(){
    int rows, cols;
    printf("Enter rows and columns: ");
    scanf("%d %d", &rows, &cols);

    int mat[rows][cols];
    int r, c, x;

    printf("Enter matrix elements:\n");
    for(r = 0; r < rows; r++){
        for(c = 0; c < cols; c++){
            scanf("%d", &mat[r][c]);
        }
    }

    int total = 0;

    #pragma omp parallel for reduction(+:total)
    for(r = 0; r < rows; r++){
        for(c = 0; c < cols; c++){

            int min_row = 1;
            int max_col = 1;

            for(x = 0; x < cols; x++){
                if(mat[r][x] < mat[r][c]){
                    min_row = 0;
                    break;
                }
            }

            for(x = 0; x < rows; x++){
                if(mat[x][c] > mat[r][c]){
                    max_col = 0;
                    break;
                }
            }

            if(min_row && max_col){
                total++;
            }
        }
    }

    printf("Number of saddle points = %d\n", total);

    return 0;
}