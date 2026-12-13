#include <stdio.h>
#include <stdlib.h>

struct ListNode{
    int val;
    struct ListNode *next;
};

struct ListNode* createNode(int val)
{
    struct ListNode *node=malloc(sizeof(struct ListNode));
    node->val=val;
    node->next=NULL;
    return node;
}

struct ListNode* removeElements(struct ListNode* head, int val)
{
    while(head!=NULL && head->val==val){
        struct ListNode *toDelete=head;
        head=head->next;
        free(toDelete);
    }

    struct ListNode *prev=head;
    struct ListNode *current=(head!=NULL)?head->next:NULL;

    while(current!=NULL){
        if(current->val==val){
            prev->next=current->next;
            free(current);
            current=prev->next;
        }else{
            prev=current;
            current=current->next;
        }
    }

    return head;
}

void printList(struct ListNode *head)
{
    struct ListNode *temp=head;
    while(temp!=NULL){
        printf("%d -> ",temp->val);
        temp=temp->next;
    }
    printf("NULL\n");
}

int main(void)
{
    int values[]={6,1,2,6,3,4,6};
    int n=sizeof(values)/sizeof(values[0]);

    struct ListNode *head=NULL;
    struct ListNode *tail=NULL;

    for(int i=0;i<n;i++){
        struct ListNode *node=createNode(values[i]);
        if(head==NULL){
            head=node;
            tail=node;
        }else{
            tail->next=node;
            tail=node;
        }
    }

    int target=6;
    printf("Before: ");
    printList(head);

    head=removeElements(head,target);

    printf("After: ");
    printList(head);

    while(head!=NULL){
        struct ListNode *next=head->next;
        free(head);
        head=next;
    }

    return 0;
}
