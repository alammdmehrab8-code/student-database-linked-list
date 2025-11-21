#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Student {
    int roll;
    char name[50];
    float marks;
    struct Student *next;
} Student;

Student *head = NULL;

Student* createStudent(int roll, char name[], float marks) {
    Student *newNode = (Student*)malloc(sizeof(Student));
    newNode->roll = roll;
    strcpy(newNode->name, name);
    newNode->marks = marks;
    newNode->next = NULL;
    return newNode;
}

void addStudent() {
    int roll;
    char name[50];
    float marks;

    printf("\nEnter Roll No: ");
    scanf("%d", &roll);

    printf("Enter Name: ");
    scanf(" %[^\n]s", name);

    printf("Enter Marks: ");
    scanf("%f", &marks);

    Student *newNode = createStudent(roll, name, marks);

    if (head == NULL) {
        head = newNode;
    } else {
        Student *temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }

    printf("\nStudent Added Successfully!\n");
}

void displayStudents() {
    if (head == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    Student *temp = head;
    printf("\n--- Student List ---\n");
    while (temp != NULL) {
        printf("\nRoll No: %d", temp->roll);
        printf("\nName: %s", temp->name);
        printf("\nMarks: %.2f\n", temp->marks);
        temp = temp->next;
    }
}

void searchStudent() {
    int roll, found = 0;
    printf("\nEnter Roll No to Search: ");
    scanf("%d", &roll);

    Student *temp = head;
    while (temp != NULL) {
        if (temp->roll == roll) {
            printf("\nStudent Found!");
            printf("\nName: %s", temp->name);
            printf("\nMarks: %.2f\n", temp->marks);
            found = 1;
            return;
        }
        temp = temp->next;
    }
    if (!found)
        printf("\nStudent not found!\n");
}

void deleteStudent() {
    if (head == NULL) {
        printf("\nNo records to delete!\n");
        return;
    }

    int roll;
    printf("\nEnter Roll No to Delete: ");
    scanf("%d", &roll);

    Student *temp = head;
    Student *prev = NULL;

    if (temp != NULL && temp->roll == roll) {
        head = temp->next;
        free(temp);
        printf("\nStudent Deleted Successfully!\n");
        return;
    }

    while (temp != NULL && temp->roll != roll) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\nStudent not found!\n");
        return;
    }

    prev->next = temp->next;
    free(temp);
    printf("\nStudent Deleted Successfully!\n");
}

int main() {
    int choice;

    do {
        printf("\n\n--- STUDENT DATABASE (LINKED LIST) ---");
        printf("\n1. Add Student");
        printf("\n2. Display Students");
        printf("\n3. Search Student");
        printf("\n4. Delete Student");
        printf("\n5. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5: printf("\nThank you!"); break;
            default: printf("\nInvalid choice!");
        }
    } while (choice != 5);

    return 0;
}
