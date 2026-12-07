/*
Singly linked list of students.
head = pointer to the first student (NULL means the list is empty).
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILENAME "students.txt"

typedef struct student
{
    int roll;
    char name[100];
    float cg;
    struct student *link;
} student;

// Function prototypes
void append(student **head, student *newStudent);
void insertStudent(student **head, student *newStudent);
void display(student **head);
void search(student **head, int roll);
void binarySearch(student **head, int roll);
student *merge(student *a, student *b);
void mergeSort(student **head);
void update(student **head, int roll, char newName[], float newCg);
void writeinfile(student **head);
void freelist(student **head);

int main()
{
    student *head = NULL;
    int choice;
    do
    {
        printf("\nWhat do you want to do?\n");
        printf("1. Append\n");
        printf("2. Insert (sorted by roll)\n");
        printf("3. Display\n");
        printf("4. Search\n");
        printf("5. Update\n");
        printf("6. Write in file\n");
        printf("7. Merge sort (by roll)\n");
        printf("8. Binary search (list must be sorted)\n");
        printf("10. Exit\n");

        int roll;
        char name[100];
        float cg;
        scanf("%d", &choice);

        if (choice == 1 || choice == 2)
        {
            // take input
            printf("Enter roll: ");
            scanf("%d", &roll);
            printf("Enter name: ");
            scanf(" %99[^\n]", name);
            printf("Enter cg: ");
            scanf("%f", &cg);

            // create the node
            student *newStudent = (student *)malloc(sizeof(student));
            if (newStudent == NULL)
            {
                printf("Memory allocation failed.\n");
            }
            else
            {
                newStudent->roll = roll;
                strcpy(newStudent->name, name);
                newStudent->cg = cg;
                newStudent->link = NULL;

                if (choice == 1)
                {
                    append(&head, newStudent);
                }
                else
                {
                    insertStudent(&head, newStudent);
                }
            }
        }
        else if (choice == 3)
        {
            display(&head);
        }
        else if (choice == 4)
        {
            printf("Enter the roll to search: ");
            scanf("%d", &roll);
            search(&head, roll);
        }
        else if (choice == 5)
        {
            printf("Enter the roll of the student to update: ");
            scanf("%d", &roll);
            printf("Enter the new name: ");
            scanf(" %99[^\n]", name);
            printf("Enter the new cg: ");
            scanf("%f", &cg);
            update(&head, roll, name, cg);
        }
        else if (choice == 6)
        {
            writeinfile(&head);
        }
        else if (choice == 7)
        {
            mergeSort(&head);
            printf("List sorted by roll.\n");
        }
        else if (choice == 8)
        {
            printf("Enter the roll to search: ");
            scanf("%d", &roll);
            binarySearch(&head, roll);
        }
        else if (choice == 10)
        {
            printf("Exiting program.\n");
            freelist(&head);
        }
        else
        {
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 10);

    return 0;
}

// Adds the ready-made student at the END of the list
void append(student **head, student *newStudent)
{
    if (*head == NULL)
    {
        *head = newStudent;
    }
    else
    {
        student *temp = *head;
        while (temp->link != NULL)
        {
            temp = temp->link;
        }
        temp->link = newStudent;
    }
}

// Inserts the ready-made student so the list stays sorted by roll (small to big)
void insertStudent(student **head, student *newStudent)
{
    if (*head == NULL || (*head)->roll > newStudent->roll)
    {
        newStudent->link = *head;
        *head = newStudent;
    }
    else
    {
        student *temp = *head;
        while (temp->link != NULL && temp->link->roll < newStudent->roll)
        {
            temp = temp->link;
        }
        newStudent->link = temp->link;
        temp->link = newStudent;
    }
}

void display(student **head)
{
    if (*head == NULL)
    {
        printf("List is empty.\n");
        return;
    }

    student *temp = *head;
    printf("\n%-8s %-20s %s\n", "Roll", "Name", "CG");
    while (temp != NULL)
    {
        printf("%-8d %-20s %.2f\n", temp->roll, temp->name, temp->cg);
        temp = temp->link;
    }
}

void search(student **head, int roll)
{
    student *temp = *head;
    while (temp != NULL)
    {
        if (temp->roll == roll)
        {
            printf("Found: roll %d, name %s, cg %.2f\n", temp->roll, temp->name, temp->cg);
            return;
        }
        temp = temp->link;
    }
    printf("Roll %d not found in the list.\n", roll);
}

// Finds the student by roll and changes the name and cg
void update(student **head, int roll, char newName[], float newCg)
{
    student *temp = *head;
    while (temp != NULL)
    {
        if (temp->roll == roll)
        {
            strcpy(temp->name, newName);
            temp->cg = newCg;
            printf("Student with roll %d updated.\n", roll);
            return;
        }
        temp = temp->link;
    }
    printf("Roll %d not found in the list. Update failed.\n", roll);
}

// Binary search on a linked list. The list must be sorted by roll.
// start..end is the part still being searched (end itself is NOT included).
void binarySearch(student **head, int roll)
{
    // check that the list really is sorted
    student *check = *head;
    while (check != NULL && check->link != NULL)
    {
        if (check->roll > check->link->roll)
        {
            printf("List is not sorted by roll. Use merge sort first.\n");
            return;
        }
        check = check->link;
    }

    student *start = *head;
    student *end = NULL;

    while (start != end)
    {
        // find the middle node between start and end (slow moves 1, fast moves 2)
        student *slow = start;
        student *fast = start->link;
        while (fast != end)
        {
            fast = fast->link;
            if (fast != end)
            {
                slow = slow->link;
                fast = fast->link;
            }
        }
        student *mid = slow;

        if (mid->roll == roll)
        {
            printf("Found: roll %d, name %s, cg %.2f\n", mid->roll, mid->name, mid->cg);
            return;
        }
        else if (mid->roll < roll)
        {
            start = mid->link;      // look in the right half
        }
        else
        {
            end = mid;              // look in the left half
        }
    }
    printf("Roll %d not found in the list.\n", roll);
}

// Joins two sorted lists (a and b) into one sorted list, by roll
student *merge(student *a, student *b)
{
    if (a == NULL)
    {
        return b;
    }
    if (b == NULL)
    {
        return a;
    }

    if (a->roll <= b->roll)
    {
        a->link = merge(a->link, b);
        return a;
    }
    else
    {
        b->link = merge(a, b->link);
        return b;
    }
}

// Merge sort: split in the middle, sort both halves, merge them
void mergeSort(student **head)
{
    student *first = *head;

    // 0 or 1 student: already sorted
    if (first == NULL || first->link == NULL)
    {
        return;
    }

    // find the middle (slow moves 1, fast moves 2)
    student *slow = first;
    student *fast = first->link;
    while (fast != NULL && fast->link != NULL)
    {
        slow = slow->link;
        fast = fast->link->link;
    }

    // cut the list into two halves
    student *second = slow->link;
    slow->link = NULL;

    mergeSort(&first);
    mergeSort(&second);

    *head = merge(first, second);
}

// Writes every student to a text file, one line each: roll;name;cg
void writeinfile(student **head)
{
    FILE *fp = fopen(FILENAME, "w");
    if (fp == NULL)
    {
        printf("Could not open %s for writing.\n", FILENAME);
        return;
    }

    int count = 0;
    student *temp = *head;
    while (temp != NULL)
    {
        fprintf(fp, "Roll: %d;Name: %s;Cg: %.2f\n", temp->roll, temp->name, temp->cg);
        temp = temp->link;
        count++;
    }
    fclose(fp);
    printf("%d student(s) written to %s.\n", count, FILENAME);
}

void freelist(student **head)
{
    while (*head != NULL)
    {
        student *temp = *head;
        *head = (*head)->link;
        free(temp);
    }
}