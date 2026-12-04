#include <stdio.h>

int BinarySearch(int arr[], int first, int last, int x)
{
    if (last >= first)
    {
        int mid = (first + last) / 2;

       
        if (arr[mid] == x)
        {
            return mid;
        }


        else if (x < arr[mid])
        {
            return BinarySearch(arr, first, mid - 1, x);
        }

    
        else
        {
            return BinarySearch(arr, mid + 1, last, x);
        }
    }

    return -1;
}

int main()
{
    int n, x;

    printf("Enter the size of array: ");
    scanf("%d", &n);

    int arr[n];

    printf("Enter the elements in sorted order: ");

    for (int i = 0; i < n; i++)
    {
        scanf("%d", &arr[i]);
    }

    printf("Enter the element to search: ");
    scanf("%d", &x);

    int result = BinarySearch(arr, 0, n - 1, x);

    if (result == -1)
    {
        printf("Element not found!");
    }
    else
    {
        printf("Element found at index %d", result);
    }

    return 0;
}
