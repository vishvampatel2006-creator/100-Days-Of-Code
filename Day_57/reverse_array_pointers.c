#include <stdio.h>
#include <stddef.h>

void reverse_array(int *arr, size_t n) {
    if (arr == NULL || n <= 1) {
        return;
    }

    int *left = arr;
    int *right = arr + n - 1;

    while (left < right) {
        int temp = *left;
        *left = *right;
        *right = temp;
        left++;
        right--;
    }
}

void print_array(const int *arr, size_t n) {
    for (size_t i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main(void) {
    int data[] = {10, 20, 30, 40, 50};
    size_t n = sizeof(data) / sizeof(data[0]);

    printf("Before: ");
    print_array(data, n);

    reverse_array(data, n);

    printf("After:  ");
    print_array(data, n);

    return 0;
}