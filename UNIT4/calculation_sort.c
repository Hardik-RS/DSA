#include <stdio.h>
#include <stdlib.h>

void addressCalculationSort(int arr[], int n) 
{
    int i; 
    int min;
    int max;
    long range;
    int *count;
    
    if (n <= 0) 
        return;

    min = arr[0];
    max = arr[0];

    /* Find minimum and maximum */
    for (i = 1; i < n; i++) 
    {
        if (arr[i] < min) 
            min = arr[i];
        if (arr[i] > max) 
            max = arr[i];
    }

    range = (long)max - (long)min + 1L;
    if (range <= 0) 
        return;

    /* Allocate memory */
    count = (int *)calloc((size_t)range, sizeof(int));
    if (count == NULL) 
    {
        printf("Memory allocation failed\n");
        return;
    }

    /* Scatter phase */
    for (i = 0; i < n; i++) 
    {
        count[arr[i] - min]++;
    }

    /* Gather phase (print sorted output) */
    printf("Sorted array: ");
    for (i = 0; i < range; i++) 
    {
        while (count[i] > 0) 
        {
            printf("%d ", (int)(i + min));
            count[i]--;
        }
    }
    printf("\n");

    free(count);
}

int main(void) 
{
    int arr[] = {25, 12, 45, 22, 36, 10, -3, 12, 45};
    int n = sizeof(arr) / sizeof(arr[0]);
    int i;

    printf("Original array: ");
    for (i = 0; i < n; i++) 
        printf("%d ", arr[i]);
    printf("\n");

    addressCalculationSort(arr, n);

    return 0;
}

