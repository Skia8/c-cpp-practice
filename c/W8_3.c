// Shape Area Calculator
#include <stdio.h>

int main(void) {
    int choice;
    float length, width, radius, base, height, area;

    printf("=== Shape Area Calculator ===\n");
    printf("1. Circle\n");
    printf("2. Rectangle\n");
    printf("3. Triangle\n");
    printf("4. Square\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("Enter the radius: ");
            scanf("%f", &radius);
            area = 3.14159f * radius * radius;
            printf("The area of the circle is: %.2f\n", area);
            break;

        case 2:
            printf("Enter the length: ");
            scanf("%f", &length);
            printf("Enter the width: ");
            scanf("%f", &width);
            area = length * width;
            printf("The area of the rectangle is %.2f\n", area);
            break;

        case 3:
            printf("Enter the base: ");
            scanf("%f", &base);
            printf("Enter the height: ");
            scanf("%f", &height);
            area = 0.5f * base * height;
            printf("The area of the triangle is: %.2f\n", area);
            break;

        case 4:
            printf("Enter the side length: ");
            scanf("%f", &length);
            area = length * length;
            printf("The area of the square is: %.2f\n", area);
            break;

        default:
            printf("Invalid choice. Please select a valid shape.\n");
            break;
    }

    return 0;
}
