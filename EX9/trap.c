#include <stdio.h>
#include <omp.h>

double func(double x){
    return x * x;
}

int main(){
    double left = 0.0, right = 1.0;
    int steps = 10000000;

    double width = (right - left) / steps;
    double t1, t2;
    int j;

    double res_red = (func(left) + func(right)) / 2.0;

    t1 = omp_get_wtime();

    #pragma omp parallel for reduction(+:res_red)
    for(j = 1; j < steps; j++){
        res_red += func(left + j * width);
    }

    res_red *= width;

    t2 = omp_get_wtime();

    printf("Reduction Time: %f seconds , Result: %f\n", t2 - t1, res_red);


    double res_crit = (func(left) + func(right)) / 2.0;

    t1 = omp_get_wtime();

    #pragma omp parallel for
    for(j = 1; j < steps; j++){
        double temp = func(left + j * width);

        #pragma omp critical
        {
            res_crit += temp;
        }
    }

    res_crit *= width;

    t2 = omp_get_wtime();

    printf("Critical Time: %f seconds ,Result: %f\n", t2 - t1, res_crit);

    return 0;
}