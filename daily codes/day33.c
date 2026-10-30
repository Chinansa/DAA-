#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

struct Node* removeNthFromEnd(struct Node* head, int n) {
    int length = 0;
    struct Node* temp = head;

    // Find length
    while (temp != NULL) {
        length++;
        temp = temp->next;
    }

    // If first node has to be removed
    if (n == length) {
        temp = head;
        head = head->next;
        free(temp);
        return head;
    }

    // Find node before the node to delete
    temp = head;

    for (int i = 1; i < length - n; i++) {
        temp = temp->next;
    }

    struct Node* deleteNode = temp->next;
    temp->next = deleteNode->next;

    free(deleteNode);

    return head;
}

int main() {
    struct Node *head, *second, *third, *fourth, *fifth;

    head = malloc(sizeof(struct Node));
    second = malloc(sizeof(struct Node));
    third = malloc(sizeof(struct Node));
    fourth = malloc(sizeof(struct Node));
    fifth = malloc(sizeof(struct Node));

    head->data = 1;
    head->next = second;

    second->data = 2;
    second->next = third;

    third->data = 3;
    third->next = fourth;

    fourth->data = 4;
    fourth->next = fifth;

    fifth->data = 5;
    fifth->next = NULL;

    int n = 2;

    head = removeNthFromEnd(head, n);

    struct Node* temp = head;

    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }

    return 0;
}