#include "validation.h"

/* addition:
 * adds two lists representing positive magnitudes.
 * tail pointers should point to least-significant digit.
 * result stored in headR/tailR with most-significant at head.
 */

int addition(Node **head1, Node **tail1, Node **head2, Node **tail2, Node **headR, Node **tailR)
{
    Node *temp1 = (tail1) ? *tail1 : NULL;
    Node *temp2 = (tail2) ? *tail2 : NULL;
    int carry = 0;

    *headR = NULL;
    *tailR = NULL;

    while (temp1 != NULL || temp2 != NULL || carry != 0)
    {
        int sum = carry;

        if (temp1)
        {
            sum = sum + temp1->data;
            temp1 = temp1->prev;
        }

        if (temp2)
        {
            sum += temp2->data;
            temp2 = temp2->prev;
        }

        carry = sum / 10;
        int digit = sum % 10;

        Node *new_node = create_node(digit);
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
    }

    return SUCCESS;
}
