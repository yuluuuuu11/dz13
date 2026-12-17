#include <locale.h>
#include <stdio.h>

#define MAX_SIZE 100

int input_size(void);
void input_array(int arr[], int n);
int find_product_between_zeros(const int arr[], int n, long long* product);

int main(void) {
    setlocale(LC_ALL, ".1251");

    int arr[MAX_SIZE];
    int n = input_size();
    long long product = 1;

    input_array(arr, n);

    int status = find_product_between_zeros(arr, n, &product);

    if (status == -1) {
        printf("В массиве меньше двух нулевых элементов.\n");
    }
    else if (status == 0) {
        printf("Между первым и вторым нулевыми элементами нет чисел.\n");
    }
    else {
        printf("Произведение элементов между первым и вторым нулями: %lld\n", product);
    }

    return 0;
}

int input_size(void) {
    int n;
    printf("Введите количество элементов массива (от 1 до %d): ", MAX_SIZE);
    if (scanf("%d", &n) != 1 || n < 1) {
        return 1;
    }
    if (n > MAX_SIZE) {
        return MAX_SIZE;
    }
    return n;
}

void input_array(int arr[], int n) {
    printf("Введите %d целых чисел (положительных и отрицательных):\n", n);
    for (int i = 0; i < n; i++) {
        printf("arr[%d] = ", i);
        scanf("%d", &arr[i]);
    }
}

int find_product_between_zeros(const int arr[], int n, long long* product) {
    int first_zero = -1;
    int second_zero = -1;

    for (int i = 0; i < n; i++) {
        if (arr[i] == 0) {
            if (first_zero == -1) {
                first_zero = i;
            }
            else {
                second_zero = i;
                break;
            }
        }
    }

    if (first_zero == -1 || second_zero == -1) {
        return -1;
    }

    if (second_zero - first_zero == 1) {
        return 0;
    }

    *product = 1;
    for (int i = first_zero + 1; i < second_zero; i++) {
        *product *= arr[i];
    }

    return 1;
}
