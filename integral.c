#include <math.h>
#include <stdio.h>

static double a, b, eps;
static int N, method;

double func(double x) {
    return x; /* змініть цю функцію на потрібну */
}

double right_rectangle(int n) {
    double h = (b - a) / n;
    double sum = 0.0;
    for (int i = 1; i <= n; ++i) {
        sum += func(a + i * h);
    }
    return sum * h;
}

double left_rectangle(int n) {
    double h = (b - a) / n;
    double sum = 0.0;
    for (int i = 0; i < n; ++i) {
        sum += func(a + i * h);
    }
    return sum * h;
}

double trapezoid(int n) {
    double h = (b - a) / n;
    double sum = 0.5 * (func(a) + func(b));
    for (int i = 1; i < n; ++i) {
        sum += func(a + i * h);
    }
    return sum * h;
}

double simpson(int n) {
    if (n % 2 != 0) {
        ++n;
    }
    double h = (b - a) / n;
    double sum = func(a) + func(b);
    for (int i = 1; i < n; ++i) {
        double x = a + i * h;
        if (i % 2 == 0) {
            sum += 2.0 * func(x);
        } else {
            sum += 4.0 * func(x);
        }
    }
    return sum * h / 3.0;
}

double integrate(int n) {
    switch (method) {
    case 1:
        return right_rectangle(n);
    case 2:
        return left_rectangle(n);
    case 3:
        return trapezoid(n);
    case 4:
        return simpson(n);
    default:
        return 0.0;
    }
}

int main(void) {
    do {
        printf("a= ");
        if (scanf("%lf", &a) != 1) {
            return 1;
        }

        printf("b= ");
        if (scanf("%lf", &b) != 1) {
            return 1;
        }

        printf("eps= ");
        if (scanf("%lf", &eps) != 1) {
            return 1;
        }

        printf("N= ");
        if (scanf("%d", &N) != 1) {
            return 1;
        }

        printf("metod= ");
        if (scanf("%d", &method) != 1) {
            return 1;
        }
    } while (a == b || N <= 0 || eps <= 0.0 || method < 1 || method > 4);

    double first_answer = integrate(N);

    int steps = N;
    double previous = first_answer;
    double current;

    while (1) {
        steps *= 2;
        current = integrate(steps);
        if (fabs(current - previous) < eps) {
            break;
        }
        previous = current;
    }

    printf("Result with %d steps: %.10f\n", N, first_answer);
    printf("Result after refinement (%d steps): %.10f\n", steps, current);

    return 0;
}
