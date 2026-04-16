#include<stdio.h>
#include<omp.h>
#include<stdlib.h>
int main()
{
   int n;
   printf("Enter the size:");
   scanf("%d",&n);
   int a[n][n],b[n][n];
   for(int i = 0; i < n; i++)
   {
      for(int j =0 ; j < n; j++)
      {
	 scanf("%d",&a[i][j]);
      }
   }
#pragma omp parallel for
   for(int i = 0; i < n; i++)
   {
      for(int  j= 0; j < n; j++)
      {
         b[i][j] = a[i][n-1-j];
      }
   }
   printf("Mirror Matrix\n");
   for(int i = 0 ; i < n; i++)
   {
      for(int j = 0; j < n; j++)
      {
	 printf("%d\t",b[i][j]);
      }
      printf("\n");
   }
   return 0;
}

