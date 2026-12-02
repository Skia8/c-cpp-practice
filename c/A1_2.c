#include <stdio.h>

int main() {
    char c;
    int ASCII;
    printf("Enter a character: ");
    scanf("%c", &c);
    ASCII = (int)c;
    printf("The ASCII value of '%c' is %d\n", c, ASCII);
    return 0;
}
