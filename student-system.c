#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS 100
#define MAX_NAME_LENGTH 50
#define MAX_ID_LENGTH 20

typedef struct {
    char id[MAX_ID_LENGTH];
    char name[MAX_NAME_LENGTH];
    int age;
    float gpa;
    char grade;
} Student;

typedef struct {
    Student students[MAX_STUDENTS];
    int count;
} StudentManagementSystem;

void initializeSystem(StudentManagementSystem *system) {
    system->count = 0;
}

char calculateGrade(float gpa) {
    if (gpa >= 3.7) return 'A';
    if (gpa >= 3.0) return 'B';
    if (gpa >= 2.0) return 'C';
    return 'D';
}

void addStudent(StudentManagementSystem *system) {
    if (system->count >= MAX_STUDENTS) {
        printf("Cannot add more students. Maximum capacity reached.\n");
        return;
    }

    Student newStudent;
    
    printf("Enter Student ID: ");
    scanf("%s", newStudent.id);
    getchar();
    
    printf("Enter Student Name: ");
    fgets(newStudent.name, MAX_NAME_LENGTH, stdin);
    newStudent.name[strcspn(newStudent.name, "\n")] = 0;
    
    printf("Enter Age: ");
    scanf("%d", &newStudent.age);
    
    printf("Enter GPA: ");
    scanf("%f", &newStudent.gpa);
    
    newStudent.grade = calculateGrade(newStudent.gpa);
    
    system->students[system->count] = newStudent;
    system->count++;
    
    printf("Student added successfully!\n");
}

void displayAllStudents(StudentManagementSystem *system) {
    if (system->count == 0) {
        printf("No students in the system.\n");
        return;
    }
    
    printf("\n=== ALL STUDENTS ===\n");
    printf("%-15s %-20s %-5s %-6s %-6s\n", "ID", "Name", "Age", "GPA", "Grade");
    printf("------------------------------------------------------------\n");
    
    for (int i = 0; i < system->count; i++) {
        printf("%-15s %-20s %-5d %-6.2f %-6c\n",
               system->students[i].id,
               system->students[i].name,
               system->students[i].age,
               system->students[i].gpa,
               system->students[i].grade);
    }
}

void searchStudent(StudentManagementSystem *system) {
    if (system->count == 0) {
        printf("No students in the system.\n");
        return;
    }
    
    char searchId[MAX_ID_LENGTH];
    printf("Enter Student ID to search: ");
    scanf("%s", searchId);
    
    for (int i = 0; i < system->count; i++) {
        if (strcmp(system->students[i].id, searchId) == 0) {
            printf("\n=== STUDENT FOUND ===\n");
            printf("ID: %s\n", system->students[i].id);
            printf("Name: %s\n", system->students[i].name);
            printf("Age: %d\n", system->students[i].age);
            printf("GPA: %.2f\n", system->students[i].gpa);
            printf("Grade: %c\n", system->students[i].grade);
            return;
        }
    }
    
    printf("Student with ID '%s' not found.\n", searchId);
}

void updateStudent(StudentManagementSystem *system) {
    if (system->count == 0) {
        printf("No students in the system.\n");
        return;
    }
    
    char updateId[MAX_ID_LENGTH];
    printf("Enter Student ID to update: ");
    scanf("%s", updateId);
    
    for (int i = 0; i < system->count; i++) {
        if (strcmp(system->students[i].id, updateId) == 0) {
            printf("Updating student: %s\n", system->students[i].name);
            
            printf("Enter new Age (current: %d): ", system->students[i].age);
            scanf("%d", &system->students[i].age);
            
            printf("Enter new GPA (current: %.2f): ", system->students[i].gpa);
            scanf("%f", &system->students[i].gpa);
            
            system->students[i].grade = calculateGrade(system->students[i].gpa);
            
            printf("Student information updated successfully!\n");
            return;
        }
    }
    
    printf("Student with ID '%s' not found.\n", updateId);
}

void deleteStudent(StudentManagementSystem *system) {
    if (system->count == 0) {
        printf("No students in the system.\n");
        return;
    }
    
    char deleteId[MAX_ID_LENGTH];
    printf("Enter Student ID to delete: ");
    scanf("%s", deleteId);
    
    for (int i = 0; i < system->count; i++) {
        if (strcmp(system->students[i].id, deleteId) == 0) {
            for (int j = i; j < system->count - 1; j++) {
                system->students[j] = system->students[j + 1];
            }
            system->count--;
            printf("Student deleted successfully!\n");
            return;
        }
    }
    
    printf("Student with ID '%s' not found.\n", deleteId);
}

void displayStatistics(StudentManagementSystem *system) {
    if (system->count == 0) {
        printf("No students in the system.\n");
        return;
    }
    
    float totalGPA = 0;
    int aCount = 0, bCount = 0, cCount = 0, dCount = 0;
    int youngest = system->students[0].age;
    int oldest = system->students[0].age;
    
    for (int i = 0; i < system->count; i++) {
        totalGPA += system->students[i].gpa;
        
        switch (system->students[i].grade) {
            case 'A': aCount++; break;
            case 'B': bCount++; break;
            case 'C': cCount++; break;
            case 'D': dCount++; break;
        }
        
        if (system->students[i].age < youngest) youngest = system->students[i].age;
        if (system->students[i].age > oldest) oldest = system->students[i].age;
    }
    
    printf("\n=== SYSTEM STATISTICS ===\n");
    printf("Total Students: %d\n", system->count);
    printf("Average GPA: %.2f\n", totalGPA / system->count);
    printf("Age Range: %d - %d years\n", youngest, oldest);
    printf("\nGrade Distribution:\n");
    printf("A: %d students\n", aCount);
    printf("B: %d students\n", bCount);
    printf("C: %d students\n", cCount);
    printf("D: %d students\n", dCount);
}

void saveToFile(StudentManagementSystem *system) {
    FILE *file = fopen("students.dat", "wb");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    
    fwrite(&system->count, sizeof(int), 1, file);
    fwrite(system->students, sizeof(Student), system->count, file);
    
    fclose(file);
    printf("Data saved to file successfully!\n");
}

void loadFromFile(StudentManagementSystem *system) {
    FILE *file = fopen("students.dat", "rb");
    if (file == NULL) {
        printf("No previous data found.\n");
        return;
    }
    
    fread(&system->count, sizeof(int), 1, file);
    fread(system->students, sizeof(Student), system->count, file);
    
    fclose(file);
    printf("Data loaded from file successfully!\n");
}

void displayMenu() {
    printf("\n=== STUDENT MANAGEMENT SYSTEM ===\n");
    printf("1. Add Student\n");
    printf("2. Display All Students\n");
    printf("3. Search Student\n");
    printf("4. Update Student\n");
    printf("5. Delete Student\n");
    printf("6. Display Statistics\n");
    printf("7. Save Data to File\n");
    printf("8. Load Data from File\n");
    printf("9. Exit\n");
    printf("Choose an option: ");
}

int main() {
    StudentManagementSystem system;
    initializeSystem(&system);
    
    int choice;
    
    printf("Welcome to Student Management System!\n");
    
    do {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addStudent(&system);
                break;
            case 2:
                displayAllStudents(&system);
                break;
            case 3:
                searchStudent(&system);
                break;
            case 4:
                updateStudent(&system);
                break;
            case 5:
                deleteStudent(&system);
                break;
            case 6:
                displayStatistics(&system);
                break;
            case 7:
                saveToFile(&system);
                break;
            case 8:
                loadFromFile(&system);
                break;
            case 9:
                printf("Thank you for using the system. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 9);
    
    return 0;
}
