#include <stdio.h>

int main()
{
    int arr[10] = {2, 5, 8, 12, 16, 23, 38, 45, 56, 72};
    int n = 10;
    int key;
    int low;
    int high;
    int mid;
    int found;

    found = 0;
    low = 0;
    high = n - 1;

    printf("Enter element to search: ");
    scanf("%d", &key);

    while (low <= high)
    {
        mid = (low + high) / 2;

        if (arr[mid] == key)
        {
            printf("Element found at position %d", mid + 1);
            found = 1;
            break;
        }
        else if (arr[mid] < key)
        {
            low = mid + 1;
        }
        else
        {
            high = mid - 1;
        }
    }

    if (found == 0)
    {
        printf("Element not found");
    }

    return 0;
}

