#include <stdio.h>

int main(void) {
    int n;
    printf("Enter the number of students: ");
    scanf("%d", &n);

    if (n <= 0) {
        return 1;
    }

    int grade[n];
    int max, min;

    for (int i = 0; i < n; i++) {
        printf("Enter the grade of student %d: ", i + 1);
        scanf("%d", &grade[i]);

        if (i == 0) {
            max = min = grade[i];
        } else {
            if (grade[i] > max) {
                max = grade[i];
            }
            if (grade[i] < min) {
                min = grade[i];
            }
        }
    }

    printf("Maximum grade: %d\n", max);
    printf("Minimum grade: %d\n", min);

    return 0;
}