#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SUBJECT_COUNT 5
#define FILENAME "student.dat"

const char *subjects[SUBJECT_COUNT] = {
    "English",
    "Introduction to Computer",
    "Korean Listening",
    "Korean Speaking",
    "C Programming"
};

struct Student {
    int id;
    char name[50];
    int enrollDate;  // positive integer
    float marks[SUBJECT_COUNT];
};

// Clear stdin buffer
void clearInputBuffer() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}

// Check if ID exists
int idExists(int id) {
    FILE *fp = fopen(FILENAME, "rb");
    if (!fp) return 0;
    struct Student s;
    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.id == id) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

// Validate name
int isValidName(const char *name) {
    for (int i = 0; name[i] != '\0'; i++) {
        if (!isalpha(name[i]) && name[i] != ' ') {
            return 0;
        }
    }
    return 1;
}

// Add student
void addStudent() {
    struct Student s;
    FILE *fp = fopen(FILENAME, "ab");
    if (!fp) {
        printf("Error opening file.\n");
        return;
    }

    // ID
    while (1) {
        printf("Enter Student ID: ");
        if (scanf("%d", &s.id) != 1) {
            printf("Invalid input. Try again.\n");
            clearInputBuffer();
            continue;
        }
        if (s.id < 0) {
            printf("ID must be >= 0.\n");
            continue;
        }
        if (idExists(s.id)) {
            printf("%d ID already exists.\n",s.id);
            fclose(fp);
            return;
        }
        clearInputBuffer();
        break;
    }

    // Name
    while (1) {
        printf("Enter Name (letters & spaces only): ");
        fgets(s.name, sizeof(s.name), stdin);
        s.name[strcspn(s.name, "\n")] = '\0';
        if (strlen(s.name) == 0 || !isValidName(s.name)) {
            printf("Invalid name. Try again.\n");
        } else {
            break;
        }
    }

    // Enroll date
    while (1) {
        printf("Enter Enroll Date (positive number): ");
        if (scanf("%d", &s.enrollDate) != 1) {
            printf("Invalid input.\n");
            clearInputBuffer();
            continue;
        }
          if (s.enrollDate <= 0) {
            printf("Enroll date must be positive.\n");
            continue;
        }
        clearInputBuffer();
        break;
    }

    // Marks
    for (int i = 0; i < SUBJECT_COUNT; i++) {
        while (1) {
            printf("Enter marks for %s (0-100): ", subjects[i]);
            if (scanf("%f", &s.marks[i]) != 1) {
                printf("Invalid input.\n");
                clearInputBuffer();
                continue;
            }
            if (s.marks[i] < 0 || s.marks[i] > 100) {
                printf("Marks must be 0-100.\n");
                continue;
            }
            clearInputBuffer();
            break;
        }
    }

    fwrite(&s, sizeof(s), 1, fp);
    printf("Student added successfully.\n");
    fclose(fp);
}

// Display
void displayAllStudents() {
    FILE *fp = fopen(FILENAME, "rb");
    if (!fp) {
        printf("No records found.\n");
        return;
    }

    struct Student s;
    while (fread(&s, sizeof(s), 1, fp)) {
        float total = 0;
        printf("\nID: %d\nName: %s\nEnroll Date: %d\n", s.id, s.name, s.enrollDate);
        for (int i = 0; i < SUBJECT_COUNT; i++) {
            printf("%s: %.2f\n", subjects[i], s.marks[i]);
            total += s.marks[i];
        }
        printf("Average: %.2f\n", total / SUBJECT_COUNT);
    }

    fclose(fp);
}

// Search
void searchStudent() {
    int id, found = 0;
    printf("Enter ID to search: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    FILE *fp = fopen(FILENAME, "rb");
    if (!fp) {
        printf("No records found.\n");
        return;
    }

    struct Student s;
    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.id == id) {
            float total = 0;
            printf("\nID: %d\nName: %s\nEnroll Date: %d\n", s.id, s.name, s.enrollDate);
            for (int i = 0; i < SUBJECT_COUNT; i++) {
                printf("%s: %.2f\n", subjects[i], s.marks[i]);
                total += s.marks[i];
            }
            printf("Average: %.2f\n", total / SUBJECT_COUNT);
            found = 1;
            break;
        }
    }
    if (!found) printf("Student not found.\n");

    fclose(fp);
}

// Delete
void deleteStudent() {
    int id, found = 0;
    printf("Enter ID to delete: ");
    if (scanf("%d", &id) != 1) {
        printf("Invalid input.\n");
        clearInputBuffer();
        return;
    }
    clearInputBuffer();

    FILE *fp = fopen(FILENAME, "rb");
    FILE *temp = fopen("temp.dat", "wb");
    if (!fp || !temp) {
        printf("File error.\n");
        if (fp) fclose(fp);
        if (temp) fclose(temp);
        return;
    }

    struct Student s;
    while (fread(&s, sizeof(s), 1, fp)) {
        if (s.id != id) {
            fwrite(&s, sizeof(s), 1, temp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);
    remove(FILENAME);
    rename("temp.dat", FILENAME);

    if (found)
        printf("Student deleted.\n");
    else
        printf("Student not found.\n");
}

// Main
int main() {
    int choice;
    do {
        printf("Student Record System ");
        printf("\n1. Add Student\n2. Display All\n3. Search\n4. Delete\n5. Exit\nChoice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input.\n");
            clearInputBuffer();
            continue;
        }
        clearInputBuffer();

        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayAllStudents(); break;
            case 3: searchStudent(); break;
            case 4: deleteStudent(); break;
            case 5: printf("Goodbye.\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 5);

    return 0;
}
