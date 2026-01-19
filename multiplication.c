#include "validation.h"

/* multiplication:
 * multiplies positive magnitudes stored in head1/tail1 and head2/tail2
 * Uses repeated partial-product + addition (keeps original logic).
 */

int multiplication(Node **head1, Node **tail1, Node **head2, Node **tail2, Node **headR, Node **tailR)
{
    *headR = *tailR = NULL;
    Node *temp2 = (tail2) ? *tail2 : NULL;
    int count = 0;

    while (temp2)
    {
        int carry = 0;
        Node *headR2 = NULL, *tailR2 = NULL;

        for (int i = 0; i < count; i++)
        {
            insert_at_last(&headR2, &tailR2, 0);
        }

        Node *temp1 = (tail1) ? *tail1 : NULL;

        while (temp1)
        {
            int v1 = temp1->data;
            int v2 = temp2->data;
            int mul = v1 * v2 + carry;
            carry = mul / 10;
          
            insert_at_front(&headR2, &tailR2, mul % 10);
            temp1 = temp1->prev;
        }

        if (carry > 0)
        {
            insert_at_front(&headR2, &tailR2, carry);
        }

        /* add partial product into headR */
        addition(headR, tailR, &headR2, &tailR2, headR, tailR);

        free_list(&headR2, &tailR2);

        count++;
        temp2 = temp2->prev;
    }

    remove_leading_zeros(headR, tailR);

    if (!*headR)
    {
        insert_at_front(headR, tailR, 0);
    }

    return SUCCESS;
}
