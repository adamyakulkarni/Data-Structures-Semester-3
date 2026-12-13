
#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

void Sort(struct Node *head)
{
    struct Node *i, *j;
    int temp;

    for (i=head;i!=NULL;i=i->next)
    {
        for (j=i->next;j!=NULL;j=j->next)
        {
            if (i->data>j->data)
            {
                temp=i->data;
                i->data=j->data;
                j->data=temp;
            }
        }
    }
}

struct Node *Reverse(struct Node *head)
{
    struct Node *prev=NULL;
    struct Node *curr=head;
    struct Node *next;

    while (curr!=NULL)
    {
        next=curr->next;
        curr->next=prev;
        prev=curr;
        curr=next;
    }
    return prev;
}


struct Node *Concatenate(struct Node *head1,
                         struct Node *head2)
{
    struct Node *temp;

    if (head1==NULL)
        return head2;

    temp=head1;

    while (temp->next!=NULL)
    {
        temp=temp->next;
    }

    temp->next=head2;

    return head1;
}

void createList(struct Node **head, int n)
{
    struct Node *newNode, *temp;
    int i, value;

    for (i=1;i<=n;i++)
    {
        printf("Enter data for node %d: ", i);
        scanf("%d", &value);

        newNode=malloc(sizeof(struct Node));

        if (newNode==NULL)
        {
            printf("Memory allocation failed!\n");
            return;
        }

        newNode->data=value;
        newNode->next=NULL;

        if (*head==NULL)
        {
            *head=newNode;
        }
        else
        {
            temp=*head;

            while (temp->next!=NULL)
                temp = temp->next;

            temp->next=newNode;
        }
    }
}

void display(struct Node *head)
{
    struct Node *temp=head;

    printf("\nLinked List:\n");

    while (temp!=NULL)
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

int main()
{
    struct Node *head=NULL;
    int choice, n;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    createList(&head, n);

    while (1)
    {
        printf("\n1. Sort List");
        printf("\n2. Reverse List");
        printf("\n3. Display List");
        printf("\n4. Exit");

        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                Sort(head);
                printf("List has been sorted!\n");
                break;

            case 2:
                head = Reverse(head);
                printf("List has been reversed!\n");
                break;

            case 3:
                display(head);
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid Choice!\n");
        }
    }
    return 0;
}
