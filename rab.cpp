#include <stdio.h>
#include <math.h>

double variant3(double x, int n) {
    if (n < 1) {
        return -1;
    }

    double sum_part = 0.0;
    for (int k = 1; k <= n; ++k) {
        sum_part += 1.0 / k;
    }
    double first_term = x * sum_part;

    double product_part = 1.0;
    for (int k = 1; k <= n; ++k) {
        product_part *= (k + x) / (k + 1.0);
    }

    return first_term + product_part;
}

int main() {
    double x;
    int n;

    printf("Enter x: ");
    scanf("%lf", &x);

    printf("Enter n: ");
    scanf("%d", &n);

    double result = variant3(x, n);
    if (result == -1) {
        printf("Error: n must be greater than or equal to 1\n");
    } else {
        printf("Result: %f\n", result);
    }

    return 0;
}
