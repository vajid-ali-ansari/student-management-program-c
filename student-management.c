#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define structure for student data
struct Student {
   int rollNumber;
    char name[50];
    int age;
    char branch[20];
};

// Function to add a new student to the file
void addStudent() {
    FILE *file = fopen("students.dat", "ab");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    struct Student s;
    printf("Enter Roll Number(1-100): ");
    scanf("%d", &s.rollNumber);
    printf("Enter Name: ");
    scanf(" %[^\n]s", s.name);
    printf("Enter Age: ");
    scanf("%d", &s.age);
    printf("Enter Branch: ");
    scanf(" %[^\n]s", s.branch);

    fwrite(&s, sizeof(struct Student), 1, file);
    fclose(file);
    printf("Student record added successfully!\n");
}

// Function to display all student records
void viewStudents() {
    FILE *file = fopen("students.dat", "rb");
    if (file == NULL) {
        printf("No records found!\n");
        return;
    }

    struct Student s;
    printf("\n=== Student Records ===\n");
    while (fread(&s, sizeof(struct Student), 1, file)) {
        printf("Roll: %d, Name: %s, Age: %d, Branch: %s\n",
               s.rollNumber, s.name, s.age, s.branch);
    }
    fclose(file);
}

// Function to search a student by roll number
void searchStudent() {
    FILE *file = fopen("students.dat", "rb");
    if (file == NULL) {
        printf("No records found!\n");
        return;
    }

    int roll;
    printf("Enter Roll Number to search: ");
    scanf("%d", &roll);

    struct Student s;
    int found = 0;
    while (fread(&s, sizeof(struct Student), 1, file)) {
        if (s.rollNumber == roll) {
            printf("Found Student: Roll: %d, Name: %s, Age: %d, Branch: %s\n",
                   s.rollNumber, s.name, s.age, s.branch);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Student not found.\n");
    }
    fclose(file);
}

// Function to delete a student record
void deleteStudent() {
    FILE *file = fopen("students.dat", "rb");
    if (file == NULL) {
        printf("No records to delete!\n");
        return;
    }

    FILE *tempFile = fopen("temp.dat", "wb");
    int roll;
    printf("Enter Roll Number to delete: ");
    scanf("%d", &roll);

    struct Student s;
    int found = 0;
    while (fread(&s, sizeof(struct Student), 1, file)) {
        if (s.rollNumber == roll) {
            found = 1;
            printf("Student deleted: Roll: %d, Name: %s\n", s.rollNumber, s.name);
        } else {
            fwrite(&s, sizeof(struct Student), 1, tempFile);
        }
    }

    fclose(file);
    fclose(tempFile);

    if (found) {
        remove("students.dat");
        rename("temp.dat", "students.dat");
    } else {
        remove("temp.dat");
        printf("Student not found.\n");
    }
}

// Function to update a student record
void updateStudent() {
    FILE *file = fopen("students.dat", "rb");
    if (file == NULL) {
        printf("No records to update!\n");
        return;
    }

    FILE *tempFile = fopen("temp.dat", "wb");
    int roll;
    printf("Enter Roll Number to update: ");
    scanf("%d", &roll);

    struct Student s;
    int found = 0;
    while (fread(&s, sizeof(struct Student), 1, file)) {
        if (s.rollNumber == roll) {
            found = 1;
            printf("Enter new Name: ");
            scanf(" %[^\n]s", s.name);
            printf("Enter new Age: ");
            scanf("%d", &s.age);
            printf("Enter new Branch: ");
            scanf(" %[^\n]s", s.branch);
        }
        fwrite(&s, sizeof(struct Student), 1, tempFile);
    }

    fclose(file);
    fclose(tempFile);

    if (found) {
        remove("students.dat");
        rename("temp.dat", "students.dat");
        printf("Student record updated successfully!\n");
    } else {
        remove("temp.dat");
        printf("Student not found.\n");
    }
}

// Main function with menu
int main() {
    int choice;
    while (1) {
        printf("\n=== Student Management System ===\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student\n");
        printf("4. Delete Student\n");
        printf("5. Update Student\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                viewStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                deleteStudent();
                break;
            case 5:
                updateStudent();
                break;
            case 6:
                printf("Exiting program.\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}
