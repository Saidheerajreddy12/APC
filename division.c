#include "validation.h"

/* division:
 * performs repeated-subtraction division on positive magnitudes.
 * If divisor is zero, sets *sign = 1 and returns FAILURE.
 * Note: this is the same repeated-subtraction algorithm you provided; kept logic intact.
 */

int division(Node **head1, Node **tail1, Node **head2, Node **tail2, Node **headR, Node **tailR, int *sign)
{
    
    if (head2 == NULL || *head2 == NULL || (*head2)->next == NULL && (*head2)->data == 0)
    {
        if (sign) *sign = 1;
        return FAILURE;
    }

    Node *dividend_head = NULL, *dividend_tail = NULL;
    Node *temp = *head1;
    while (temp)
    {
        insert_at_last(&dividend_head, &dividend_tail, temp->data);
        temp = temp->next;
    }

    Node *one_head = NULL, *one_tail = NULL;
    Node *quotient_head = NULL, *quotient_tail = NULL;

    insert_at_last(&one_head, &one_tail, 1);
    insert_at_last(&quotient_head, &quotient_tail, 0);

    Node *temp_result_head = NULL, *temp_result_tail = NULL;

    int cmp;
    while (1)
    {
        cmp = compare_lists(dividend_head, *head2);
        if (cmp == 1) /* dividend < divisor */
        {
            break;
        }

        /* use a temporary sign variable for internal subtraction (avoid confusing *sign usage) */
        int tmp_sign = 0;
        if (subtraction(&dividend_head, &dividend_tail, head2, tail2, &temp_result_head, &temp_result_tail, &tmp_sign) == FAILURE)
        {
            free_list(&dividend_head, &dividend_tail);
            free_list(&one_head, &one_tail);
            free_list(&quotient_head, &quotient_tail);
            return FAILURE;
        }

        free_list(&dividend_head, &dividend_tail);
        dividend_head = temp_result_head;
        dividend_tail = temp_result_tail;
        temp_result_head = NULL;
        temp_result_tail = NULL;

        Node *temp_quot_head = NULL, *temp_quot_tail = NULL;
        if (addition(&quotient_head, &quotient_tail, &one_head, &one_tail, &temp_quot_head, &temp_quot_tail) == FAILURE)
        {
            free_list(&dividend_head, &dividend_tail);
            free_list(&one_head, &one_tail);
            free_list(&quotient_head, &quotient_tail);
            return FAILURE;
        }

        free_list(&quotient_head, &quotient_tail);
        quotient_head = temp_quot_head;
        quotient_tail = temp_quot_tail;
    }

    *headR = quotient_head;
    *tailR = quotient_tail;

    free_list(&dividend_head, &dividend_tail);
    free_list(&one_head, &one_tail);

    remove_leading_zeros(headR, tailR);

    if (*headR == NULL)
    {
        insert_at_front(headR, tailR, 0);
    }

    /* ensure divisor-zero flag is 0 on success */
    if (sign) *sign = 0;
    return SUCCESS;
}
