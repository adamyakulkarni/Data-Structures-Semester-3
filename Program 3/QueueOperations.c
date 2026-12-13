#include<stdio.h>
#include<stdlib.h>

#define MAX 100

int queue[MAX];
int front=-1;
int rear=-1;

void enqueue(int val)
{
    if(rear==MAX-1)
    {
        printf("Queue Overflow\n");
        return;
    }
    if(front==-1)
    {
        front=0;
    }
    queue[++rear]=val;
    printf("Inserted %d\n",val);
}

void dequeue()
{
    if(front==-1||front>rear)
    {
        printf("Queue Underflow\n");
        return;
    }
    printf("Deleted %d\n",queue[front++]);
    if(front>rear)
    {
        front=-1;
        rear=-1;
    }
}

void display()
{
    if(front==-1||front>rear)
    {
        printf("Queue is empty\n");
        return;
    }
    for(int i=front;i<=rear;i++)
    {
        printf("%d ",queue[i]);
    }
    printf("\n");
}

int main()
{
    int choice,val;

    while(1)
    {
        printf("\n1. Insert\n2. Delete\n3. Display\n4. Exit\n");
        printf("Enter choice: ");
        scanf("%d",&choice);

        switch(choice)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d",&val);
                enqueue(val);
                break;
            case 2:
                dequeue();
                break;
            case 3:
                display();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}
