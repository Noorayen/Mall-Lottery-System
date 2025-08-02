#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NAME_LEN 50
#define CONTACT_LEN 15

struct node {
    int id;
    char name[NAME_LEN];
    char contact[CONTACT_LEN];
    struct node *next;
};

struct node* head = NULL;
int id_counter = 1;

int isContactDuplicate(const char *contact) {
    struct node *temp = head;
    if (!head) return 0;

    do {
        if (strcmp(temp->contact, contact) == 0)
            return 1;
        temp = temp->next;
    } while (temp != head);

    return 0;
}

void addParticipant() {
    char name[NAME_LEN], contact[CONTACT_LEN];

    printf("Enter participant name: ");
    scanf(" %[^\n]", name);
    printf("Enter participant contact: ");
    scanf("%s", contact);

    if (isContactDuplicate(contact)) {
        printf("Error: Contact already exists! Duplicate entries not allowed.\n");
        return;
    }

    struct node *newNode = (struct node*)malloc(sizeof(struct node));
    newNode->id = id_counter++;
    strcpy(newNode->name, name);
    strcpy(newNode->contact, contact);

    if (!head) {
        head = newNode;
        newNode->next = head;
    } else {
        struct node *temp = head;
        while (temp->next != head)
            temp = temp->next;
        temp->next = newNode;
        newNode->next = head;
    }

    printf("Participant '%s' added successfully.\n", name);
}

void displayParticipants() {
    if (!head) {
        printf("No participants registered.\n");
        return;
    }

    printf("\n--- Participants ---\n");
    struct node *temp = head;
    do {
        printf("ID: %d, Name: %s, Contact: %s\n", temp->id, temp->name, temp->contact);
        temp = temp->next;
    } while (temp != head);
    printf("--------------------\n");
}

int countParticipants() {
    if (!head) return 0;
    int count = 0;
    struct node *temp = head;
    do {
        count++;
        temp = temp->next;
    } while (temp != head);
    return count;
}

struct node* runLottery() {
    if (!head || head->next == head) return head;

    int k = (rand() % 5) + 1;
    printf("Randomly chosen step count (k): %d\n", k);

    struct node *p = head, *q = NULL;

    FILE *fp = fopen("lottery_results.txt", "w");
    if (!fp) {
        printf("Failed to open log file.\n");
        return NULL;
    }

    while (p->next != head) p = p->next;
    q = p;
    p = head;

    while (p->next != p) {
        for (int count = 1; count < k; count++) {
            q = p;
            p = p->next;
        }
        printf("Eliminated: ID %d, Name: %s\n", p->id, p->name);
        fprintf(fp, "Eliminated: ID %d, Name: %s, Contact: %s\n", p->id, p->name, p->contact);
        q->next = p->next;
        if (p == head) head = p->next;
        free(p);
        p = q->next;
    }

    printf("\n==> Winner: ID %d, Name: %s, Contact: %s\n", p->id, p->name, p->contact);
    fprintf(fp, "Winner: ID %d, Name: %s, Contact: %s\n", p->id, p->name, p->contact);
    fclose(fp);

    return p;
}

void clearList() {
    if (!head) return;
    struct node *temp = head, *nextNode;
    while (temp->next != head) {
        nextNode = temp->next;
        free(temp);
        temp = nextNode;
    }
    free(temp);
    head = NULL;
    id_counter = 1;
}

void showMenu() {
    printf("\n=== Mall Lottery System ===\n");
    printf("1. Add Participant\n");
    printf("2. View Participants\n");
    printf("3. Start Lottery (random k)\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
}

int main() {
    int choice;

    srand(time(NULL));  // Seed RNG

    while (1) {
        showMenu();
        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            printf("Invalid input.\n");
            continue;
        }

        switch (choice) {
            case 1:
                addParticipant();
                break;

            case 2:
                displayParticipants();
                break;

            case 3:
                if (countParticipants() < 2) {
                    printf("At least 2 participants are required to start the lottery.\n");
                    break;
                }
                struct node *winner = runLottery();
                free(winner);
                head = NULL;
                break;

            case 4:
                clearList();
                printf("Exiting program.\n");
                exit(0);

            default:
                printf("Invalid menu choice. Try again.\n");
        }
    }

    return 0;
}
