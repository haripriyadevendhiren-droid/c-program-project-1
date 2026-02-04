#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

struct Student {
    int roll;
    char name[50];
    char dept[20];
    char attendance[10];
};

struct Student students[MAX];
int count = 0;

// Add student (with positive roll validation)
void addStudent() {
    printf("\n--- Add Student ---\n");

    // VALIDATE ROLL NUMBER
    do {
        printf("Enter Roll Number (positive only): ");
        scanf("%d", &students[count].roll);

        if (students[count].roll <= 0) {
            printf("? Invalid! Roll number must be positive.\n");
        }

    } while (students[count].roll <= 0);

    printf("Enter Name: ");
    scanf(" %[^\n]s", students[count].name);

    printf("Enter Department: ");
    scanf(" %[^\n]s", students[count].dept);

    strcpy(students[count].attendance, "Not Marked");

    count++;
    printf("? Student added successfully!\n");
}


// Mark attendance (using switch)
void markAttendance() {
    int roll, i, found = 0;
    printf("\nEnter Roll Number to mark attendance: ");
    scanf("%d", &roll);

    for (i = 0; i < count; i++) {
        if (students[i].roll == roll) {
            found = 1;
            char ch;

            while (1) {
                printf("Mark Attendance for %s (P/A): ", students[i].name);
                scanf(" %c", &ch);

                switch (ch) {
                    case 'P':
                    case 'p':
                        strcpy(students[i].attendance, "Present");
                        printf("Attendance Updated! (Present)\n");
                        return;

                    case 'A':
                    case 'a':
                        strcpy(students[i].attendance, "Absent");
                        printf("Attendance Updated! (Absent)\n");
                        return;

                    default:
                        printf("? Invalid choice! Please enter P or A.\n");
                        break;
                }
            }
        }
    }

    if (!found) {
        printf("Student not found!\n");
    }
}


// View attendance
void viewAttendance() {
    printf("\n--- Attendance List ---\n");
    for (int i = 0; i < count; i++) {
        printf("Roll: %d | Name: %s | Dept: %s | Attendance: %s\n",
               students[i].roll,
               students[i].name,
               students[i].dept,
               students[i].attendance);
    }
}


// Save data to file
void saveToFile() {
    FILE *fp = fopen("attendance.txt", "w");
    if (!fp) {
        printf("Error opening file!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d,%s,%s,%s\n",
                students[i].roll,
                students[i].name,
                students[i].dept,
                students[i].attendance);
    }

    fclose(fp);
    printf("\nData saved to attendance.txt successfully!\n");
}


// Main menu
int main() {
    int choice;

    while (1) {
        printf("\n--- Attendance Management System ---\n");
        printf("1. Add Student\n");
        printf("2. Mark Attendance\n");
        printf("3. View Attendance\n");
        printf("4. Save to File\n");
        printf("5. Exit\n");
        printf("Enter Your Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addStudent(); break;
            case 2: markAttendance(); break;
            case 3: viewAttendance(); break;
            case 4: saveToFile(); break;
            case 5: exit(0);
            default: printf("Invalid Choice!\n");
        }
    }

    return 0;
}
