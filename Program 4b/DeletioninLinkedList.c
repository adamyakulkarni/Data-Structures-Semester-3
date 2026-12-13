#include<stdio.h>
#include<stdlib.h>

struct Node
{
    int data;
    struct Node *next;
};

struct Node *head=NULL;

struct Node* createNode(int val)
{
    struct Node *newNode=(struct Node*)malloc(sizeof(struct Node));
    if(newNode==NULL)
    {
        printf("Memory allocation failed!\n");
        return NULL;
    }
    newNode->data=val;
    newNode->next=NULL;
    return newNode;
}

void createList(int n)
{
    int val;
    struct Node *temp=NULL;

    for(int i=0;i<n;i++)
    {
        printf("Enter value %d: ",i+1);
        scanf("%d",&val);
        struct Node *newNode=createNode(val);
        if(newNode==NULL)
            return;

        if(head==NULL)
        {
            head=newNode;
            temp=newNode;
        }
        else
        {
            temp->next=newNode;
            temp=newNode;
        }
    }
}

void deleteBeginning()
{
    if(head==NULL)
    {
        printf("List is empty!\n");
        return;
    }

    struct Node *temp=head;
    head=head->next;
    printf("Deleted %d from beginning\n",temp->data);
    free(temp);
}

void deleteEnd()
{
    if(head==NULL)
    {
        printf("List is empty!\n");
        return;
    }

    if(head->next==NULL)
    {
        printf("Deleted %d from end\n",head->data);
        free(head);
        head=NULL;
        return;
    }

    struct Node *temp=head;
    while(temp->next->next!=NULL)
    {
        temp=temp->next;
    }

    printf("Deleted %d from end\n",temp->next->data);
    free(temp->next);
    temp->next=NULL;
}

void deleteAtPosition(int pos)
{
    if(head==NULL)
    {
        printf("List is empty!\n");
        return;
    }
    if(pos<1)
    {
        printf("Invalid position!\n");
        return;
    }
    if(pos==1)
    {
        deleteBeginning();
        return;
    }

    struct Node *temp=head;
    for(int i=1;i<pos-1&&temp->next!=NULL;i++)
    {
        temp=temp->next;
    }

    if(temp->next==NULL)
    {
        printf("Position out of range!\n");
        return;
    }

    struct Node *delNode=temp->next;
    temp->next=delNode->next;
    printf("Deleted %d from position %d\n",delNode->data,pos);
    free(delNode);
}

void display()
{
    if(head==NULL)
    {
        printf("List is empty\n");
        return;
    }

    struct Node *temp=head;
    while(temp!=NULL)
    {
        printf("%d -> ",temp->data);
        temp=temp->next;
    }
    printf("NULL\n");
}

int main()
{
    int choice,n,pos;

    printf("Enter number of initial nodes: ");
    scanf("%d",&n);
    createList(n);

    while(1)
    {
        printf("\n1. Delete at Beginning\n2. Delete at End\n3. Delete at Position\n4. Display\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                deleteBeginning();
                break;
            case 2:
                deleteEnd();
                break;
            case 3:
                printf("Enter position: ");
                scanf("%d",&pos);
                deleteAtPosition(pos);
                break;
            case 4:
                display();
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
