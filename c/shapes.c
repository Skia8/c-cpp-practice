#include <stdio.h>

#define pi 3.14159

double calculateCircle(double radius){
    return pi * radius * radius;
}

double calculateRectangle(double length, double width){
    return length * width;
}

double calculateTriangle(double base, double     height){
    return 0.5 * base * height;
}

double calculateSquare(double side){
    return side * side;
}

int main(void) {
    int choice;
    double length, width, radius, base, height, area, side;

    printf("=== Shape Area Calculator ===\n");
    printf("1. Circle\n");
    printf("2. Rectangle\n");
    printf("3. Triangle\n");
    printf("4. Square\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    
    switch(choice){
        case 1:
            printf("Enter the radius: ");
            scanf("%lf", &radius);
            area = calculateCircle(radius);
            printf("The area of the circle is: %.2lf\n", area);
            break;
        case 2:
            printf("Enter the length: ");
            scanf("%lf", &length);
            printf("Enter the width: ");
            scanf("%lf", &width);
            area = calculateRectangle(length, width);
            printf("The area of the rectangle is: %.2lf\n", area);
            break;
        case 3:
            printf("Enter the base: ");
            scanf("%lf", &base);
            printf("Enter the height: ");
            scanf("%lf", &height);
            area = calculateTriangle(base, height);
            printf("The area of the triangle is: %.2lf\n", area);
            break;
        case 4:
            printf("Enter the side: ");
            scanf("%lf", &side);
            area = calculateSquare(side);
            printf("The area of the square is: %.2lf\n", area);
            break;
        default:
            printf("Invalid choice!\n");
    }
    
    return 0;
}
