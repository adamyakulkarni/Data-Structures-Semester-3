#include <stdio.h>
#define MAX 100

int HT[MAX];
int m;

//Initialize the hash table
void initialize()
{
    int i;
    for(i=0;i<m;i++)
    {
        HT[i] = -1;
    }
}

//Insert employee key using linear probing
void insert()
{
    int key, index, i;

    printf("Enter the 4 digit employee key: ");
    scanf("%d", &key);
  
    // Calculate hash address using remainder method
    index=key%m;

    // Linear probing to resolve collision
    for(i=0;i<m;i++)
    {
        int address=(index+i)%m;

        if(HT[address]==-1)
        {
            HT[address]=key;

            printf("Employee key %d inserted at address %d\n",
                   key, address);
            return;
        }
    }

    printf("Hash table is full! Insertion not possible.\n");
}

// Function to search for an employee key
void search()
{
    int key, index, i;
    printf("Enter the Employee Key to search: ");
    scanf("%d", &key);

    index=key%m;

    for(i=0;i<m;i++)
    {
        int address=(index+i)%m;
        if(HT[address]==key)
        {
            printf("Employee key %d found at address %d\n", key, address);
            return;
        }

        // Stop if an empty location is encountered
        if(HT[address]==-1)
        {
            break;
        }
    }

    printf("Employee key not found!\n");
}

//Display the hash table
void display()
{
    int i;

    printf("\nHash table contents:\n");
    printf("Address\tEmployee Key\n");

    for(i = 0; i < m; i++)
    {
        printf("%d\t", i);

        if(HT[i] == -1)
            printf("Empty\n");
        else
            printf("%d\n", HT[i]);
    }
}

int main()
{
    int choice;

    printf("Enter the size of Hash table: ");
    scanf("%d", &m);

    if(m <= 0 || m > MAX)
    {
        printf("Invalid Hash table size!\n");
        return 0;
    }

    initialize();

    while(1)
    {
        printf("\nHashing Operations:\n");
        printf("1. Insert employee key\n");
        printf("2. Search employee key\n");
        printf("3. Display Hash table\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                insert();
                break;

            case 2:
                search();
                break;

            case 3:
                display();
                break;

            case 4:
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}
