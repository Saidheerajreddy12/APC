#include "validation.h"

/* subtraction:
 * computes |a - b| and sets *sign = 1 if result is negative relative to original ordering used in main (i.e. if b > a)
 * Borrow is implemented using values 0 or -1 (so adding borrow subtracts 1 from next digit).
 * This is intentionally kept as in your original approach (behavior unchanged).
 */

int subtraction(Node **head1, Node **tail1, Node **head2, Node **tail2, Node **headR, Node **tailR, int *sign)
{
    if (sign) *sign = 0;

    Node *temp1 = NULL;
    Node *temp2 = NULL;

    int cmp = compare_lists(*head1, *head2);

    if (cmp == 2)
    {
        temp1 = *tail1;
        temp2 = *tail2;
    }
    else if (cmp == 1)
    {
        temp1 = *tail2;
        temp2 = *tail1;
        if (sign) *sign = 1;
    }
    else
    {
        Node *res = create_node(0);
        if (!res)
            return FAILURE;
        *headR = *tailR = res;
        return SUCCESS;
    }

    *headR = NULL;
    *tailR = NULL;

    /* borrow is 0 or -1: adding borrow subtracts 1 from next digit when borrow occurred */
    int borrow = 0;

    while (temp1 != NULL || temp2 != NULL)
    {
        int v1 = (temp1) ? temp1->data : 0;
        int v2 = (temp2) ? temp2->data : 0;
        int diff = v1 - v2 + borrow;

        if (diff < 0)
        {
            diff += 10;
            borrow = -1;
        }
        else
        {
            borrow = 0;
        }

        Node *new_node = create_node(diff);
        if (!new_node)
            return FAILURE;

        if (*headR == NULL)
        {
            *headR = *tailR = new_node;
        }
        else
        {
            new_node->next = *headR;
            (*headR)->prev = new_node;
            *headR = new_node;
        }

        if (temp1)
            temp1 = temp1->prev;
        if (temp2)
            temp2 = temp2->prev;
    }

    remove_leading_zeros(headR, tailR);

    return SUCCESS;
}
