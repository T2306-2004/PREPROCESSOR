#include <stdio.h>

int main()
{
    int a = 10; // Single-line comment

    /*
       Multi-line comment
       Testing comment removal
    */

    char ch = '/';

    printf("This // is not a comment\n");
    printf("This /* is not a comment */\n");

    return 0;
}