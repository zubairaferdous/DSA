/*
All operations on the singly linked list are implemented in this file.
*/

#include <stdio.h>
#include <stdlib.h>

typedef struct node
{
    int info;
    struct node *next;
} node;

// Function prototypes
void append(node **head, int input);
void insert(node **head, int input);
void display(node **head);
void delete(node **head, int input);
void linearSearch(node **head, int input);
void update(node **head, int oldValue, int newValue);
void freeList(node **head);

int main()
{
    node *head = NULL;
    int choice;
    do
    {
        printf("What do you want to do?\n");
        printf("1. Append\n");
        printf("2. Insert\n");
        printf("3. Display\n");
        printf("4. Delete\n");
        printf("5. Search\n");
        printf("6. Update\n");
        printf("10. Exit\n");

        int input, newValue;
        scanf("%d", &choice);

        if (choice == 1)
        {
            printf("Enter the value: ");
            scanf("%d", &input);
            append(&head, input);
        }
        else if (choice == 2)
        {
            printf("Enter the value: ");
            scanf("%d", &input);
            insert(&head, input);
        }
        else if (choice == 3)
        {
            display(&head);
        }
        else if (choice == 4)
        {
            printf("Enter the value to delete: ");
            scanf("%d", &input);
            delete(&head, input);
        }
        else if (choice == 5)
        {
            printf("Enter the value to search: ");
            scanf("%d", &input);
            linearSearch(&head, input);
        }
        else if (choice == 6)
        {
            printf("Enter the old value: ");
            scanf("%d", &input);
            printf("Enter the new value: ");
            scanf("%d", &newValue);
            update(&head, input, newValue);
        }
        else if (choice == 10)
        {
            printf("Exiting program.\n");
            freeList(&head);
        }
        else
        {
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 10);

    return 0;
}

void display(node **head)
{
    node *temp = *head;
    while (temp != NULL)
    {
        printf("%d ", temp->info);
        temp = temp->next;
    }
    printf("\n");
}

void append(node **head, int input)
{
    node *newNode = (node *)malloc(sizeof(node));
    if (newNode == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }
    newNode->info = input;
    newNode->next = NULL;

    if (*head == NULL)
    {
        *head = newNode;
    }
    else
    {
        node *temp = *head;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void insert(node **head, int input)
{
    node *newNode = (node *)malloc(sizeof(node));
    if (newNode == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }
    newNode->info = input;
    newNode->next = NULL;

    if (*head == NULL || (*head)->info >= input)
    {
        newNode->next = *head;
        *head = newNode;
    }
    else
    {
        node *temp = *head;
        while (temp->next != NULL && temp->next->info < input)
        {
            temp = temp->next;
        }
        newNode->next = temp->next;
        temp->next = newNode;
    }
}

void delete(node **head, int input)
{
    if (*head == NULL)
    {
        printf("List is empty. Cannot delete.\n");
        return;
    }

    node *temp = *head;

    // Case 1: Head node holds the value
    if (temp->info == input)
    {
        *head = temp->next;
        free(temp);
        return;
    }

    // Case 2: Value is in the middle or end
    while (temp->next != NULL && temp->next->info != input)
    {
        temp = temp->next;
    }
    if (temp->next == NULL)
    {
        printf("Value %d not found in the list.\n", input);
        return;
    }

    node *nodeToDelete = temp->next;
    temp->next = nodeToDelete->next;
    free(nodeToDelete);

}

void linearSearch(node **head, int input)
{
    node *temp = *head;
    while (temp != NULL)
    {
        if (temp->info == input)
        {
            printf("Value %d found in the list.\n", input);
            return;
        }
        temp = temp->next;
    }
    printf("Value %d not found in the list.\n", input);
}

void update(node **head, int oldValue, int newValue)
{
    node *temp = *head;
    while (temp != NULL)
    {
        if (temp->info == oldValue)
        {
            temp->info = newValue;
            printf("Value %d updated to %d.\n", oldValue, newValue);
            return;
        }
        temp = temp->next;
    }
    printf("Value %d not found in the list. Update failed.\n", oldValue);
}

void freeList(node **head)
{
    while (*head != NULL)
    {
        node *temp = *head;
        *head = (*head)->next;
        free(temp);
    }
}