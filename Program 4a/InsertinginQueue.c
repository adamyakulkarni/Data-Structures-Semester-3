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

void insertBeginning(int val)
{
    struct Node *newNode=createNode(val);
    if(newNode==NULL)
        return;

    newNode->next=head;
    head=newNode;
    printf("Inserted %d at beginning\n",val);
}

void insertEnd(int val)
{
    struct Node *newNode=createNode(val);
    if(newNode==NULL)
        return;

    if(head==NULL)
    {
        head=newNode;
        printf("Inserted %d at end\n",val);
        return;
    }

    struct Node *temp=head;
    while(temp->next!=NULL)
    {
        temp=temp->next;
    }
    temp->next=newNode;
    printf("Inserted %d at end\n",val);
}

void insertAtPosition(int val,int pos)
{
    if(pos<1)
    {
        printf("Invalid position!\n");
        return;
    }
    if(pos==1)
    {
        insertBeginning(val);
        return;
    }

    struct Node *temp=head;
    for(int i=1;i<pos-1&&temp!=NULL;i++)
    {
        temp=temp->next;
    }

    if(temp==NULL)
    {
        printf("Position out of range!\n");
        return;
    }

    struct Node *newNode=createNode(val);
    if(newNode==NULL)
        return;

    newNode->next=temp->next;
    temp->next=newNode;
    printf("Inserted %d at position %d\n",val,pos);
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
    int choice,val,pos;

    while(1)
    {
        printf("\n1. Insert at Beginning\n2. Insert at End\n3. Insert at Position\n4. Display\n5. Exit\n");
        printf("Enter choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d",&val);
                insertBeginning(val);
                break;
            case 2:
                printf("Enter value: ");
                scanf("%d",&val);
                insertEnd(val);
                break;
            case 3:
                printf("Enter value and position: ");
                scanf("%d%d",&val,&pos);
                insertAtPosition(val,pos);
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
