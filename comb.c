#include <stdio.h>
#include <stdlib.h>

unsigned long long comb(int n, int k) {
    if (k < 0 || k > n) {
        return 0;
    }
    if (k > n - k) {
        k = n - k;
    }
    unsigned long long res = 1;
    for (int i = 1; i <= k; i++) {
        res = res * (n - k + i) / i;
    }
    return res;
}

void unrank_combination(int n, int k, unsigned long long rank, int *out) {
    unsigned long long rem = rank - 1;
    int next_val = 1;

    for (int i = 0; i < k; i++) {
        for (int x = next_val; x <= n - (k - 1 - i); x++) {
            unsigned long long count = comb(n - x, k - 1 - i);
            if (rem < count) {
                out[i] = x;
                next_val = x + 1;
                break;
            }
            rem -= count;
        }
    }
}

unsigned long long rank_combination(int n, int k, const int *c) {
    unsigned long long rank = 1;
    int prev = 0;

    for (int i = 0; i < k; i++) {
        for (int x = prev + 1; x < c[i]; x++) {
            rank += comb(n - x, k - 1 - i);
        }
        prev = c[i];
    }
    return rank;
}

int is_valid_combination(int n, int k, const int *c) {
    for (int i = 0; i < k; i++) {
        if (c[i] < 1 || c[i] > n) {
            return 0;
        }
        if (i > 0 && c[i] <= c[i - 1]) {
            return 0;
        }
    }
    return 1;
}

int main(void) {
    int mode, n, k;

    printf("1 - сочетание по номеру\n");
    printf("2 - номер по сочетанию\n");
    printf("Выберите пункт: ");
    if (scanf("%d", &mode) != 1) {
        return 1;
    }

    printf("Введите n и k: ");
    if (scanf("%d %d", &n, &k) != 2 || n <= 0 || k < 0 || k > n) {
        printf("Ошибка: нужно 0 <= k <= n и n > 0.\n");
        return 1;
    }

    unsigned long long total = comb(n, k);
    int *arr = NULL;
    if (k > 0) {
        arr = malloc((size_t)k * sizeof(int));
        if (!arr) {
            return 1;
        }
    }

    if (mode == 1) {
        unsigned long long rank;
        printf("Введите номер (от 1 до %llu): ", total);
        if (scanf("%llu", &rank) != 1 || rank < 1 || rank > total) {
            printf("Ошибка: номер вне диапазона.\n");
            free(arr);
            return 1;
        }

        unrank_combination(n, k, rank, arr);
        printf("Сочетание: ");
        for (int i = 0; i < k; i++) {
            printf("%d%c", arr[i], (i + 1 == k) ? '\n' : ' ');
        }
        if (k == 0) {
            printf("(пустое)\n");
        }
    } else if (mode == 2) {
        printf("Введите %d чисел по возрастанию (от 1 до %d): ", k, n);
        for (int i = 0; i < k; i++) {
            if (scanf("%d", &arr[i]) != 1) {
                free(arr);
                return 1;
            }
        }
        if (!is_valid_combination(n, k, arr)) {
            printf("Ошибка: элементы должны строго возрастать и быть в [1, %d].\n", n);
            free(arr);
            return 1;
        }

        unsigned long long rank = rank_combination(n, k, arr);
        printf("Номер сочетания: %llu\n", rank);
    } else {
        printf("Ошибка: выберите 1 или 2.\n");
    }

    free(arr);
    return 0;
}
