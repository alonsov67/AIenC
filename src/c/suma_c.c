#include <stdio.h>

int main(void) {
    int a, b;

    printf("Ingresa el primer entero: ");
    scanf("%d", &a);

    printf("Ingresa el segundo entero: ");
    scanf("%d", &b);

    printf("\nResultados:\n");
    printf("Suma: %d\n", a + b);
    printf("Resta: %d\n", a - b);
    printf("Multiplicacion: %d\n", a * b);

    if (b != 0) {
        printf("Division: %.2f\n", (double)a / b);
    } else {
        printf("Division: no definida (division por cero)\n");
    }

    return 0;
}