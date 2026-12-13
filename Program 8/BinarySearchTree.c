#include<stdio.h>
#include<stdlib.h>

struct Node
{
    int data;
    struct Node *left,*right;
};

struct Node* newnode(int value)
{
    struct Node *temp=(struct Node*)malloc(sizeof(struct Node));
    if(temp==NULL)
    {
        printf("Memory allocation failed\n");
        return NULL;
    }
    temp->data=value;
    temp->left=temp->right=NULL;
    return temp;
}

struct Node* insertNode(struct Node *node,int value)
{
    if(node==NULL)
    {
        return newnode(value);
    }
    if(value<node->data)
    {
        node->left = insertNode(node->left,value);
    }
    else if(value>node->data)
    {
        node->right = insertNode(node->right,value);
    }
    return node;
}

void postOrder(struct Node *root)
{
    if(root!=NULL)
    {
        postOrder(root->left);
        postOrder(root->right);
        printf("%d ",root->data);
    }
}

void inOrder(struct Node *root)
{
    if(root!=NULL)
    {
        inOrder(root->left);
        printf("%d ",root->data);
        inOrder(root->right);
    }
}

void preOrder(struct Node *root)
{
    if(root!=NULL)
    {
        printf("%d ",root->data);
        preOrder(root->left);
        preOrder(root->right);
    }
}

void freeTree(struct Node *root)
{
    if(root!=NULL)
    {
        freeTree(root->left);
        freeTree(root->right);
        free(root);
    }
}

int main()
{
    struct Node *root=NULL;
    root = insertNode(root,50);
    root = insertNode(root,30);
    root = insertNode(root,20);
    root = insertNode(root,40);
    root = insertNode(root,70);
    root = insertNode(root,60);
    root = insertNode(root,80);

    printf("Postorder:\n");
    postOrder(root);
    printf("\n");

    printf("Preorder:\n");
    preOrder(root);
    printf("\n");

    printf("Inorder:\n");
    inOrder(root);
    printf("\n");

    freeTree(root);
    return 0;
}
