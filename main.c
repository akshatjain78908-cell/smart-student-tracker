/*
 * Student Management System
 * First-semester BTech CSE mini project
 * Concepts: structures, functions, loops, conditions, arrays, file handling
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STUDENTS 100
#define FILE_NAME "students.dat"

struct Student {
    int rollNo;
    char name[50];
    float marks;
};

struct Student students[MAX_STUDENTS];
int count = 0;

void loadRecords(void);
void saveRecords(void);
void addStudent(void);
void displayStudents(void);
void searchStudent(void);
void updateStudent(void);
void deleteStudent(void);
char calculateGrade(float marks);
void clearInputBuffer(void);

int main(void) {
    int choice;

    loadRecords();

    do {
        printf("\n====================================\n");
        printf("      STUDENT MANAGEMENT SYSTEM\n");
        printf("====================================\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Exit\n");
        printf("------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clearInputBuffer();
            choice = 0;
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchStudent(); break;
            case 4: updateStudent(); break;
            case 5: deleteStudent(); break;
            case 6:
                saveRecords();
                printf("Thank you for using the system!\n");
                break;
            default:
                printf("Please choose a number from 1 to 6.\n");
        }
    } while (choice != 6);

    return 0;
}

void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Discard extra input */
    }
}

void loadRecords(void) {
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL) {
        count = 0;
        return;
    }

    count = (int)fread(students, sizeof(struct Student), MAX_STUDENTS, fp);
    fclose(fp);
}

void saveRecords(void) {
    FILE *fp = fopen(FILE_NAME, "wb");

    if (fp == NULL) {
        printf("Error: Could not save records.\n");
        return;
    }

    fwrite(students, sizeof(struct Student), count, fp);
    fclose(fp);
}

char calculateGrade(float marks) {
    if (marks >= 90) return 'A';
    if (marks >= 80) return 'B';
    if (marks >= 70) return 'C';
    if (marks >= 60) return 'D';
    if (marks >= 40) return 'E';
    return 'F';
}

void addStudent(void) {
    int roll, i;

    if (count >= MAX_STUDENTS) {
        printf("Student limit reached.\n");
        return;
    }

    printf("Enter roll number: ");
    if (scanf("%d", &roll) != 1) {
        printf("Invalid roll number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    for (i = 0; i < count; i++) {
        if (students[i].rollNo == roll) {
            printf("This roll number already exists.\n");
            return;
        }
    }

    students[count].rollNo = roll;

    printf("Enter student name: ");
    if (fgets(students[count].name, sizeof(students[count].name), stdin) == NULL) {
        printf("Could not read name.\n");
        return;
    }
    students[count].name[strcspn(students[count].name, "\n")] = '\0';

    printf("Enter marks (0-100): ");
    if (scanf("%f", &students[count].marks) != 1 ||
        students[count].marks < 0 || students[count].marks > 100) {
        printf("Invalid marks. Enter a value from 0 to 100.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    count++;
    saveRecords();
    printf("Student added successfully!\n");
}

void displayStudents(void) {
    int i;

    if (count == 0) {
        printf("No student records found.\n");
        return;
    }

    printf("\n%-10s %-25s %-10s %-10s\n", "Roll No", "Name", "Marks", "Grade");
    printf("-----------------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        printf("%-10d %-25s %-10.2f %-10c\n",
               students[i].rollNo,
               students[i].name,
               students[i].marks,
               calculateGrade(students[i].marks));
    }
}

void searchStudent(void) {
    int roll, i;

    printf("Enter roll number to search: ");
    if (scanf("%d", &roll) != 1) {
        printf("Invalid roll number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    for (i = 0; i < count; i++) {
        if (students[i].rollNo == roll) {
            printf("\nStudent found!\n");
            printf("Roll Number : %d\n", students[i].rollNo);
            printf("Name        : %s\n", students[i].name);
            printf("Marks       : %.2f\n", students[i].marks);
            printf("Grade       : %c\n", calculateGrade(students[i].marks));
            return;
        }
    }

    printf("Student with roll number %d was not found.\n", roll);
}

void updateStudent(void) {
    int roll, i;
    float newMarks;
    char newName[50];

    printf("Enter roll number to update: ");
    if (scanf("%d", &roll) != 1) {
        printf("Invalid roll number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    for (i = 0; i < count; i++) {
        if (students[i].rollNo == roll) {
            printf("Enter new name: ");
            if (fgets(newName, sizeof(newName), stdin) == NULL) {
                printf("Could not read name.\n");
                return;
            }
            newName[strcspn(newName, "\n")] = '\0';

            printf("Enter new marks (0-100): ");
            if (scanf("%f", &newMarks) != 1 || newMarks < 0 || newMarks > 100) {
                printf("Invalid marks. Update cancelled.\n");
                clearInputBuffer();
                return;
            }
            clearInputBuffer();

            strcpy(students[i].name, newName);
            students[i].marks = newMarks;
            saveRecords();
            printf("Student record updated successfully!\n");
            return;
        }
    }

    printf("Student not found.\n");
}

void deleteStudent(void) {
    int roll, i, j;

    printf("Enter roll number to delete: ");
    if (scanf("%d", &roll) != 1) {
        printf("Invalid roll number.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    for (i = 0; i < count; i++) {
        if (students[i].rollNo == roll) {
            for (j = i; j < count - 1; j++) {
                students[j] = students[j + 1];
            }
            count--;
            saveRecords();
            printf("Student record deleted successfully!\n");
            return;
        }
    }

    printf("Student not found.\n");
}
