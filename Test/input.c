#include <stdio.h>
#include <stdlib.h>

#define MAX 100
#define PI 3.14

// Structure declaration
struct Student
{
    int age;
    float marks;
};

int main()
{
    // Variable declarations
    int a = 10;
    float b = 3.14;
    char ch = 'A';
    unsigned int num = 20u;

    // Array declaration
    int arr[5] = {10, 20, 30, 40, 50};

    /* Arithmetic operations */
    a = a + 5;
    a++;
    a += 10;

    // Relational and logical operators
    if(a >= 10 && b <= 5.5)
    {
        printf("Condition satisfied\n");
    }
    else
    {
        printf("Condition failed\n");
    }

    // Loop
    for(int i = 0; i < 5; i++)
    {
        arr[i] = arr[i] + 1;
    }

    // Structure and pointer
    struct Student s;
    struct Student *ptr = &s;

    s.age = 20;
    s.marks = 85.5;

    ptr->age = 25;

    // Character and string literals
    printf("Character = %c\n", ch);
    printf("Value = %d\n", a);

    return 0;
}