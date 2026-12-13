#include<stdio.h>
#include<stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Node* createNode(int val)
{
    struct Node *newNode=(struct Node*)malloc(sizeof(struct Node));
    if(newNode==NULL)
    {
        printf("Memory allocation failed\n");
        return NULL;
    }
    newNode->data=val;
    newNode->next=NULL;
    return newNode;
}

void createList(struct Node **head,int n)
{
    int i,val;
    struct Node *temp=NULL;

    for(i=0;i<n;i++)
    {
        printf("Enter value %d: ",i+1);
        scanf("%d",&val);

        struct Node *newNode=createNode(val);
        if(newNode==NULL)
            return;

        if(*head==NULL)
        {
            *head=newNode;
            temp=newNode;
        }
        else
        {
            temp->next=newNode;
            temp=newNode;
        }
    }
}

void sortList(struct Node *head)
{
    struct Node *i,*j;
    int temp;

    if(head==NULL)
        return;

    for(i=head;i!=NULL;i=i->next)
    {
        for(j=i->next;j!=NULL;j=j->next)
        {
            if(i->data>j->data)
            {
                temp=i->data;
                i->data=j->data;
                j->data=temp;
            }
        }
    }
}

struct Node* reverseList(struct Node *head)
{
    struct Node *prev=NULL;
    struct Node *curr=head;
    struct Node *next=NULL;

    while(curr!=NULL)
    {
        next=curr->next;
        curr->next=prev;
        prev=curr;
        curr=next;
    }

    return prev;
}

struct Node* concatenateLists(struct Node *head1,struct Node *head2)
{
    if(head1==NULL)
        return head2;

    struct Node *temp=head1;
    while(temp->next!=NULL)
    {
        temp=temp->next;
    }

    temp->next=head2;
    return head1;
}

void display(struct Node *head)
{
    if(head==NULL)
    {
        printf("List is empty\n");
        return;
    }

    struct Node *temp=head;
    while(temp!=NULL)
    {
        printf("%d  ",temp->data);
        temp=temp->next;
    }
    printf("NULL\n");
}

void freeList(struct Node *head)
{
    struct Node *temp;
    while(head!=NULL)
    {
        temp=head;
        head=head->next;
        free(temp);
    }
}

int main()
{
    struct Node *head1=NULL,*head2=NULL;
    int choice,n1,n2;

    printf("Enter number of nodes in List 1: ");
    scanf("%d",&n1);
    createList(&head1,n1);

    while(1)
    {
        printf("\n1. Sort List 1\n2. Reverse List 1\n3. Concatenate with List 2\n4. Display List 1\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                sortList(head1);
                printf("List 1 sorted\n");
                break;
            case 2:
                head1=reverseList(head1);
                printf("List 1 reversed\n");
                break;
            case 3:
                head2=NULL;
                printf("Enter number of nodes in List 2: ");
                scanf("%d",&n2);
                createList(&head2,n2);
                head1=concatenateLists(head1,head2);
                printf("Lists concatenated\n");
                break;
            case 4:
                display(head1);
                break;
            case 5:
                freeList(head1);
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
