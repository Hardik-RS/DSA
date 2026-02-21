#include <stdio.h>

int main()
{
    int arr[10] = {12, 45, 23, 67, 89, 34, 10, 5, 78, 90};
    int n = 10;
    int key;
    int i;
    int found;

    found = 0;

    printf("Enter element to search: ");
    scanf("%d", &key);

    for (i = 0; i < n; i++)
    {
        if (arr[i] == key)
        {
            printf("Element found at position %d", i + 1);
            found = 1;
            break;
        }
    }

    if (found == 0)
    {
        printf("Element not found");
    }

    return 0;
}

