#include<stdlib.h>

struct Node{
  int data;
  struct Node*prev;
  struct Node*next;
};

int minimumPairRemoval(int*nums,int numsSize){
if(numsSize<=1)
  return 0;

struct Node*head=NULL, *tail=NULL;
for(int i=0;i<numsSize;i++){
  struct Node*temp=(struct Node*)malloc(sizeof(struct Node));
  temp->data=nums[i];
  temp->prev=tail;
  temp->next=NULL;
  if(tail==NULL)head=temp;
  else tail->next=temp;
  tail=temp;
}

int ops=0;
while(1)
{
  int ascending=1;
  struct Node*temp=head;
  while(temp!=NULL&&temp->next!=NULL){
  if(temp->data>temp->next->data)
  {
    ascending=0;
    break;
  }
  temp=temp->next;
  }
  if(ascending==1)break;

  int minsum=head->data+head->next->data;
  struct Node*curr=head;
  while(curr!=NULL&&curr->next!=NULL){
  int sum=curr->data+curr->next->data;
  if(minsum>sum){
  minsum=sum;
  }
  curr=curr->next;
  }
  
  curr=head;
  while(curr!=NULL&&curr->next!=NULL){
  if(curr->data+curr->next->data==minsum)
    break;
  curr=curr->next;
  }

  temp=curr->next;
  curr->data=minsum;
  curr->next=temp->next;
  if(temp->next!=NULL)temp->next->prev=curr;
  free(temp);
  ops++;
}

while(head!=NULL)
{
  struct Node*temp=head->next;
  free(head);
  head=temp;
}
return ops;
}

int main(void) {
    int nums[] = {5, 2, 3, 1};
    int size = sizeof(nums) / sizeof(nums[0]);
    int result = minimumPairRemoval(nums, size);
    printf("Minimum operations: %d\n", result);
    return 0;
}
