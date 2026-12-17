#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int data;
    struct Node* Left, * Right;
}Node;

Node* Insert(Node* node, int data)
{
    if (node == NULL)
    {
        Node* newNode = (Node*)malloc(sizeof(Node));
        newNode->data = data;
        newNode->Left = NULL;
        newNode->Right = NULL;

        return newNode;
    }
    else
    {
        if (data < node->data)
        {
            node->Left = Insert(node->Left, data);
            return node;
        }
        else if (data > node->data)
        {
            node->Right = Insert(node->Right, data);
            return node;
        }
        else
        {
            return node;
        }

    }
}


int Search(Node* node, int data)
{
    if (node == NULL) {
        printf("No Node %d ", data);
        return NULL;
    }

    if (node->data == data)
    {
        return node->data;
    }
    else
    {
        if (data < node->data)
        {
            return Search(node->Left, data);
        }
        else
        {
            return Search(node->Right, data);
        }
    }
}

Node* Delete(Node* node, int data)
{
    if (node == NULL) return NULL;

    if (node->data == data)
    {
        Node* deleteNode = node;
        if (node->Left == NULL && node->Right == NULL)
        {
            free(deleteNode);
            return NULL;
        }
        else if (node->Left != NULL && node->Right == NULL)
        {
            node = node->Left;
            free(deleteNode);
            return node;
        }
        else if (node->Left == NULL && node->Right != NULL)
        {
            node = node->Right;
            free(deleteNode);
            return node;
        }
        else
        {
            Node* tempNode = node->Right;
            while (tempNode->Left != NULL) {
                tempNode = tempNode->Left;
            }
            node->data = tempNode->data;
            node->Right = Delete(node->Right, tempNode->data);
            return node;
        }
        free(deleteNode);
        return node;
    }
    else
    {
        Delete(node->Left, data); 
        Delete(node->Right, data); 
        return node;
    }
}



int getHeight(Node* node) {
    if (node == NULL) return 0;
    int leftHeight = getHeight(node->Left);
    int rightHeight = getHeight(node->Right);
    return (leftHeight > rightHeight ? leftHeight : rightHeight) + 1;
}

void printLevel(Node* node, int level, int currentLevel, int indentSpace) {
    if (node == NULL) {
        if (currentLevel == level) {
            for (int i = 0; i < indentSpace; i++) printf(" ");
        }
        return;
    }
    if (level == currentLevel) {
        printf("%*s%d", indentSpace, "", node->data);
    }
    else {
        printLevel(node->Left, level, currentLevel + 1, indentSpace);
        printLevel(node->Right, level, currentLevel + 1, indentSpace);
    }
}

void ShowInOrder(Node* root) {
    int height = getHeight(root);
    int indentSpace = 2;
    for (int i = 0; i < height; i++) {
        printLevel(root, i, 0, indentSpace * (height - i));
        printf("\n");
    }
    printf("\n");
}

int main()
{
    Node* root = NULL;

    root = Insert(root, 20);
    root = Insert(root, 10);
    root = Insert(root, 32);
    root = Insert(root, 4);
    root = Insert(root, 13);
    root = Insert(root, 25);
    root = Insert(root, 55);

    ShowInOrder(root);
    printf("Node: %d\n", Search(root, 12));
    printf("Node %d\n", Search(root, 13));
    root = Delete(root, 32);

    ShowInOrder(root);
}