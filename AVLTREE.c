#include <stdio.h>
#include <stdlib.h>

struct Node
{
    int data;
    int height;
    struct Node *left, *right;
};

int getHeight(struct Node *n)
{
    if (n == NULL)
        return 0;
    return n->height;
}

int maxValue(int a, int b)
{
    return (a > b) ? a : b;
}

struct Node *create(int data)
{
    struct Node *n = malloc(sizeof(struct Node));

    if (n == NULL)
    {
        printf("Memory allocation failed");
        exit(1);
    }

    n->data = data;
    n->left = NULL;
    n->right = NULL;
    n->height = 1;

    return n;
}

struct Node *rightRotate(struct Node *y)
{
    struct Node *x = y->left;
    struct Node *temp = x->right;

    x->right = y;
    y->left = temp;

    y->height = 1 + maxValue(getHeight(y->left),
                             getHeight(x->right));

    return x;
}

struct Node *leftRotate(struct Node *x)
{
    struct Node *y = x->right;
    struct Node *temp = y->left;

    y->left = x;
    x->right = temp;

    x->height = 1 + maxValue(getHeight(x->left),
                             getHeight(x->right));

    y->height = 1 + maxValue(getHeight(y->left),
                             getHeight(y->right));

    return y;
}

struct Node *insert(struct Node *root, int data)
{

    if (root == NULL)
        return create(data);

    if (data < root->data)
        root->left = insert(root->left, data);

    else if (data > root->data)
        root->right = insert(root->right, data);

    else
        return root;

    root->height = 1 + maxValue(getHeight(root->left),
                                getHeight(root->right));

    int balance = getHeight(root->left) -
                  getHeight(root->right);

    if (balance > 1 && data < root->left->data)
        return rightRotate(root);

    if (balance < -1 && data > root->right->data)
        return leftRotate(root);

    if (balance > 1 && data > root->left->data)
    {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    if (balance < -1 && data < root->right->data)
    {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void display(struct Node *root)
{
    if (root != NULL)
    {
        display(root->left);
        printf("%d ", root->data);
        display(root->right);
    }
}

int main()
{
    struct Node *root = NULL;

    int a[] = {40, 30, 50, 20, 60,
               35, 45, 46, 41, 70};

    for (int i = 0; i < 10; i++)
    {
        root = insert(root, a[i]);
    }

    root = insert(root, 44);

    printf("AVL Tree after insertion:\n");
    display(root);

    return 0;
}