#include <stdio.h>
#include <stdlib.h>

struct node {
    int data;
    struct node *prev;
    struct node *next;
};

struct node *head = NULL;

void create() {
    int n, value, i;
    struct node *newnode;
    struct node *last = NULL;

    printf("How many nodes? ");
    scanf("%d", &n);

    if (n < 1) {
        printf("Number of nodes must be at least 1.\n");
        return;
    }

    if (head != NULL) {
        printf("A list already exists. Deleting it and creating a new one.\n");
        while (head != NULL) {
            newnode = head;
            head = head->next;
            free(newnode);
        }
    }

    printf("Enter %d values: ", n);
    for (i = 0; i < n; i++) {
        scanf("%d", &value);

        newnode = (struct node *)malloc(sizeof(struct node));
        newnode->data = value;
        newnode->next = NULL;
        newnode->prev = last;

        if (head == NULL) {
            head = newnode;
        } else {
            last->next = newnode;
        }
        last = newnode;
    }
    printf("List created.\n");
}

void insert_left(int target, int value) {
    struct node *temp = head;
    struct node *newnode;

    while (temp != NULL && temp->data != target) {
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("%d not found.\n", target);
        return;
    }

    newnode = (struct node *)malloc(sizeof(struct node));
    newnode->data = value;
    newnode->next = temp;
    newnode->prev = temp->prev;

    if (temp->prev != NULL) {
        temp->prev->next = newnode;
    } else {
        head = newnode;
    }
    temp->prev = newnode;

    printf("Inserted %d to the left of %d.\n", value, target);
}

void delete_value(int value) {
    struct node *temp = head;

    while (temp != NULL && temp->data != value) {
        temp = temp->next;
    }
    if (temp == NULL) {
        printf("%d not found.\n", value);
        return;
    }

    if (temp->prev != NULL) {
        temp->prev->next = temp->next;
    } else {
        head = temp->next;
    }
    if (temp->next != NULL) {
        temp->next->prev = temp->prev;
    }

    free(temp);
    printf("Deleted %d.\n", value);
}

void display() {
    struct node *temp = head;

    if (temp == NULL) {
        printf("List is empty.\n");
        return;
    }
    printf("NULL <-> ");
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    int choice, value, target;

    while (1) {
        printf("\n--- Doubly Linked List ---\n");
        printf("1. Create\n");
        printf("2. Insert to the left of a node\n");
        printf("3. Delete by value\n");
        printf("4. Display\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            create();
        } else if (choice == 2) {
            printf("Insert to the left of which value? ");
            scanf("%d", &target);
            printf("Enter new value: ");
            scanf("%d", &value);
            insert_left(target, value);
        } else if (choice == 3) {
            printf("Enter value to delete: ");
            scanf("%d", &value);
            delete_value(value);
        } else if (choice == 4) {
            display();
        } else if (choice == 5) {
            printf("Goodbye!\n");
            return 0;
        } else {
            printf("Invalid choice.\n");
        }
    }
}