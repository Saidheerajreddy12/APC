#include "validation.h"

/* isValidNumber:
  - accepts optional leading '+' or '-'
  - ensures remaining chars are digits and at least one digit exists
  - writes sign to s ('+' or '-') and returns SUCCESS/FAILURE
 */
int isValidNumber(const char *str, char *s)
{
    if (str == NULL || s == NULL) return FAILURE;
    if (*str == '\0') return FAILURE;

    const char *p = str;
    if (*p == '+' || *p == '-')
    {
        *s = *p;
        p++;
    }
    else
        *s = '+';

    int digits = 0;
    for (; *p; ++p)
    {
        if (*p < '0' || *p > '9') return FAILURE;
        digits++;
    }
    return (digits > 0) ? SUCCESS : FAILURE;
}

int isValidOperator(char op)
{
    if (op == '+' || op == '-' || op == 'x' || op == 'X' || op == '/')
    {
        return SUCCESS;
    }
    return FAILURE;
}

// read_validate_arguments:

int read_validate_arguments(int argc, char *argv[], char *s1, char *s2)
{
    if (argc != 4)
    {
        printf("Usage: %s Operand1 Operator Operand2\n", argv[0]);
        printf("------------- Menu ------------\n");
        printf("Add:        Operand1 + Operand2\n");
        printf("Subtract:   Operand1 - Operand2\n");
        printf("Multiply:   Operand1 x Operand2\n");
        printf("Divide:     Operand1 / Operand2\n");
        printf("-------------------------------\n");
        return FAILURE;
    }

    if (strlen(argv[2]) != 1)
    {
        printf("Enter a single character only for operator\n");
        return FAILURE;
    }

    if (isValidNumber(argv[1], s1) == FAILURE)
    {
        printf("Error: First argument '%s' is not a valid number.\n", argv[1]);
        return FAILURE;
    }
    if (isValidOperator(argv[2][0]) == FAILURE)
    {
        printf("Error: Invalid operator '%c'. Use +, -, x, or /.\n", argv[2][0]);
        return FAILURE;
    }
    if (isValidNumber(argv[3], s2) == FAILURE)
    {
        printf("Error: Third argument '%s' is not a valid number.\n", argv[3]);
        return FAILURE;
    }
    return SUCCESS;
}

// string_to_list:

int string_to_list(const char *str, Node **head, Node **tail)
{
    if (str == NULL || head == NULL || tail == NULL) return FAILURE;

    *head = *tail = NULL;

    const char *p = str;
    if (*p == '+' || *p == '-') 
    p++;

    /* At least one digit */
    if (*p == '\0') return FAILURE;

    for (; *p; ++p)
    {
        if (*p < '0' || *p > '9') return FAILURE;
        insert_at_last(head, tail, *p - '0');
    }

    remove_leading_zeros(head, tail);

    if (*head == NULL)
        insert_at_front(head, tail, 0);

    return SUCCESS;
}

/* Linked list helpers */

Node *create_node(int data)
{
    Node *n = (Node *)malloc(sizeof(Node));
    if (!n) return NULL;
    n->data = data;
    n->next = n->prev = NULL;
    return n;
}

void insert_at_front(Node **head, Node **tail, int data)
{
    Node *n = create_node(data);
    if (!n)
    {
        fprintf(stderr, "Memory allocation failed in insert_at_front\n");
        return;
    }

    if (!*head)
    {
        *head = *tail = n;
    }
    else
    {
        n->next = *head;
        (*head)->prev = n;
        *head = n;
    }
}

void insert_at_last(Node **head, Node **tail, int data)
{
    Node *n = create_node(data);
    if (!n)
    {
        fprintf(stderr, "Memory allocation failed in insert_at_last\n");
        return;
    }

    if (!*tail)
    {
        *head = *tail = n;
    }
    else
    {
        (*tail)->next = n;
        n->prev = *tail;
        *tail = n;
    }
}

void print_list(Node *head)
{
    if (!head)
    {
        printf("0\n");
        return;
    }
    Node *p = head;
    while (p)
    {
        printf("%d", p->data);
        p = p->next;
    }
    printf("\n");
}

void free_list(Node **head, Node **tail)
{
    if (head == NULL || *head == NULL) 
    { 
        if (tail) 
        *tail = NULL; 
        if (head) 
        *head = NULL; 
        return; 
    }
    Node *p = *head;
    while (p)
    {
        Node *tmp = p;
        p = p->next;
        free(tmp);
    }
    *head = *tail = NULL;
}

// remove_leading_zeros:

void remove_leading_zeros(Node **head, Node **tail)
{
    while (*head && (*head)->data == 0 && (*head)->next)
    {
        Node *tmp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(tmp);
    }
    if (!*head) *tail = NULL;
}

// compare_lists:

int compare_lists(Node *head1, Node *head2)
{
    int len1 = 0, len2 = 0;
    Node *p;
    for (p = head1; p; p = p->next) len1++;
    for (p = head2; p; p = p->next) len2++;

    if (len1 > len2) return 2;
    if (len1 < len2) return 1;

    Node *a = head1;
    Node *b = head2;
    while (a && b)
    {
        if (a->data > b->data) return 2;
        if (a->data < b->data) return 1;
        a = a->next;
        b = b->next;
    }
    return 0;
}

// compare_signs:

int compare_signs(char *s1, char *s2)
{
    if (*s1 == '+' && *s2 == '+') 
    return 3;
    if (*s1 == '+' && *s2 == '-') 
    return 2;
    if (*s1 == '-' && *s2 == '+') 
    return 1;
    return 0;
}
