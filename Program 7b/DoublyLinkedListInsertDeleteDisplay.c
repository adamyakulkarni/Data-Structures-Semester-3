#include<stdio.h>
#include<stdlib.h>

struct Node
{
    int data;
    struct Node *prev;
    struct Node *next;
};

struct Node *head=NULL;

struct Node* createNode(int val)
{
    struct Node *newNode=(struct Node*)malloc(sizeof(struct Node));
    if(newNode==NULL)
    {
        printf("Memory allocation failed\n");
        return NULL;
    }
    newNode->data=val;
    newNode->prev=NULL;
    newNode->next=NULL;
    return newNode;
}

void insertBeginning(int val)
{
    struct Node *newNode=createNode(val);
    if(newNode==NULL)
        return;

    newNode->next=head;
    if(head!=NULL)
    {
        head->prev=newNode;
    }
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
    newNode->prev=temp;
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
        printf("Position out of range\n");
        return;
    }

    struct Node *newNode=createNode(val);
    if(newNode==NULL)
        return;

    newNode->next=temp->next;
    newNode->prev=temp;
    if(temp->next!=NULL)
    {
        temp->next->prev=newNode;
    }
    temp->next=newNode;
    printf("Inserted %d at position %d\n",val,pos);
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
    if(head!=NULL)
    {
        head->prev=NULL;
    }
    printf("Deleted %d from beginning\n",temp->data);
    free(temp);
}

void deleteEnd()
{
    if(head==NULL)
    {
        printf("List is empty\n");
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
    while(temp->next!=NULL)
    {
        temp=temp->next;
    }

    temp->prev->next=NULL;
    printf("Deleted %d from end\n",temp->data);
    free(temp);
}

void deleteAtPosition(int pos)
{
    if(head==NULL)
    {
        printf("List is empty\n");
        return;
    }
    if(pos<1)
    {
        printf("Invalid position\n");
        return;
    }
    if(pos==1)
    {
        deleteBeginning();
        return;
    }

    struct Node *temp=head;
    for(int i=1;i<pos&&temp!=NULL;i++)
    {
        temp=temp->next;
    }

    if(temp==NULL)
    {
        printf("Position out of range\n");
        return;
    }

    if(temp->prev!=NULL)
    {
        temp->prev->next=temp->next;
    }
    if(temp->next!=NULL)
    {
        temp->next->prev=temp->prev;
    }
    printf("Deleted %d from position %d\n",temp->data,pos);
    free(temp);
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
        printf("%d <-> ",temp->data);
        temp=temp->next;
    }
    printf("null\n");
}

void freeList()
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
    int choice,val,pos;

    while(1)
    {
        printf("\n1. Insert at Beginning\n2. Insert at End\n3. Insert at Position\n");
        printf("4. Delete at Beginning\n5. Delete at End\n6. Delete at Position\n");
        printf("7. Display\n8. Exit\n");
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
                deleteBeginning();
                break;
            case 5:
                deleteEnd();
                break;
            case 6:
                printf("Enter position: ");
                scanf("%d",&pos);
                deleteAtPosition(pos);
                break;
            case 7:
                display();
                break;
            case 8:
                freeList();
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
