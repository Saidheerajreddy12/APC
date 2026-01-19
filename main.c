/*

Name : Sai Dheeraj Reddy Bobba

Class : 25021E

Project : Arbitrary Precision Calculator (APC)

Description : An Arbitrary Precision Calculator (APC) is a type of software or programming tool designed to perform 
              mathematical operations on numbers whose size and precision are limited only by the available memory of the computer, 
              rather than by the fixed-width numeric types used in most programming languages (such as int, float, or double).

              Unlike standard data types that can store numbers only up to a certain maximum size or number of decimal places, 
              an APC uses arbitrary-precision arithmetic, allowing it to handle extremely large integers, very small decimals, 
              or calculations requiring hundreds or thousands of digits of precision. 


*/



#include <stdio.h>
#include "validation.h"

int main(int argc, char *argv[])
{
    Node *head1 = NULL, *tail1 = NULL;
    Node *head2 = NULL, *tail2 = NULL;
    Node *headR = NULL, *tailR = NULL;
    int sign = 0;
    char s1, s2;

    if (read_validate_arguments(argc, argv, &s1, &s2) == FAILURE)
    {
        return FAILURE;
    }
    if (string_to_list(argv[1], &head1, &tail1) == FAILURE)
    {
        return FAILURE;
    }
    if (string_to_list(argv[3], &head2, &tail2) == FAILURE)
    {
        free_list(&head1, &tail1);
        return FAILURE;
    }

    char operator = argv[2][0];

    int result = compare_lists(head1, head2);
    int sign_result = compare_signs(&s1, &s2);

    /* ---- Perform Operation ---- */
    switch (operator)
    {
        case '+':
            if (sign_result == 3)
            {
                addition(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            }
            else if (sign_result == 2 || sign_result == 1)
            {
                subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR, &sign);
            }
            else
            {
                addition(&head1, &tail1, &head2, &tail2, &headR, &tailR);
                sign = 1;
            }
            break;

        case '-':
            if (sign_result == 3)
            {
                subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR, &sign);
            }
            else if (sign_result == 2 || sign_result == 1)
            {
                addition(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            }
            else
            {
                subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR, &sign);
            }
            break;

        case 'x':
        case 'X':
            multiplication(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            break;

        case '/':
            division(&head1, &tail1, &head2, &tail2, &headR, &tailR, &sign);
            if (sign == 1)
            {
                printf("Divisor should not be Zero\n");
                return FAILURE;
            }
            break;

        default:
            printf("Invalid operation\n");
            return FAILURE;
    }

    /* ---------- FINAL OUTPUT FORMAT ---------- */

    printf("num1 = %s\nnum2 = %s\noperator = '%c'\nresult = ",argv[1], argv[3], operator);

    if (operator == '+' || operator == '-' || operator == 'x' || operator == 'X' || operator == '/')
    {
        if (sign == 1)
            printf("-");
    }

    print_list(headR);

    /* Cleanup */
    free_list(&head1, &tail1);
    free_list(&head2, &tail2);
    free_list(&headR, &tailR);

    return SUCCESS;
}
