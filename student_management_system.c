/*
 * Student Management System in C
 * Features: Add, Display, Search, Update, Delete, Sort students
 * Data persistence using file handling
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STUDENTS 1000
#define NAME_LENGTH 50
#define ROLL_LENGTH 20
#define DEPT_LENGTH 30
#define FILE_NAME "students.dat"

// Student structure
typedef struct {
    char rollNumber[ROLL_LENGTH];
    char name[NAME_LENGTH];
    char department[DEPT_LENGTH];
    int age;
    float gpa;
    int attendedClasses;
    int totalClasses;
} Student;

// Global variables
Student students[MAX_STUDENTS];
int studentCount = 0;

// Function prototypes
void displayMenu();
void addStudent();
void displayAllStudents();
void searchStudent();
void updateStudent();
void deleteStudent();
void sortStudents();
void markAttendance();
void generateReports();
void saveToFile();
void loadFromFile();
void clearInputBuffer();
int findStudentByRollNumber(const char* rollNumber);
void displayStudentHeader();
void displayStudent(const Student* s);
void waitForEnter();

int main() {
    int choice;
    
    // Load existing data
    loadFromFile();
    
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════╗\n");
    printf("║                                                              ║\n");
    printf("║          📚  STUDENT MANAGEMENT SYSTEM  📚                   ║\n");
    printf("║                                                              ║\n");
    printf("╚══════════════════════════════════════════════════════════════╝\n");
    
    do {
        displayMenu();
        printf("\nEnter your choice (1-10): ");
        
        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("\n⚠️  Invalid input! Please enter a number.\n");
            waitForEnter();
            continue;
        }
        clearInputBuffer();
        
        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayAllStudents();
                break;
            case 3:
                searchStudent();
                break;
            case 4:
                updateStudent();
                break;
            case 5:
                deleteStudent();
                break;
            case 6:
                sortStudents();
                break;
            case 7:
                markAttendance();
                break;
            case 8:
                generateReports();
                break;
            case 9:
                saveToFile();
                printf("\n✅ Data saved successfully!\n");
                waitForEnter();
                break;
            case 10:
                saveToFile();
                printf("\n👋 Thank you for using Student Management System!\n");
                printf("   Data saved. Goodbye!\n\n");
                break;
            default:
                printf("\n⚠️  Invalid choice! Please select 1-10.\n");
                waitForEnter();
        }
    } while (choice != 10);
    
    return 0;
}

void displayMenu() {
    printf("\n");
    printf("┌─────────────────────────────────────┐\n");
    printf("│         📋 MAIN MENU                │\n");
    printf("├─────────────────────────────────────┤\n");
    printf("│  1. ➕ Add New Student              │\n");
    printf("│  2. 📋 Display All Students         │\n");
    printf("│  3. 🔍 Search Student               │\n");
    printf("│  4. ✏️  Update Student              │\n");
    printf("│  5. 🗑️  Delete Student              │\n");
    printf("│  6. 📊 Sort Students                │\n");
    printf("│  7. � Mark Attendance              │\n");
    printf("│  8. 📈 Generate Reports             │\n");
    printf("│  9. 💾 Save to File                 │\n");
    printf("│ 10. 🚪 Exit                         │\n");
    printf("└─────────────────────────────────────┘\n");
}

void addStudent() {
    if (studentCount >= MAX_STUDENTS) {
        printf("\n⚠️  Maximum student limit reached!\n");
        waitForEnter();
        return;
    }
    
    Student newStudent;
    printf("\n══════════ ADD NEW STUDENT ══════════\n");
    
    // Get roll number
    printf("Enter Roll Number: ");
    fgets(newStudent.rollNumber, ROLL_LENGTH, stdin);
    newStudent.rollNumber[strcspn(newStudent.rollNumber, "\n")] = 0;
    
    // Check if roll number already exists
    if (findStudentByRollNumber(newStudent.rollNumber) != -1) {
        printf("\n⚠️  Student with this roll number already exists!\n");
        waitForEnter();
        return;
    }
    
    // Get name
    printf("Enter Name: ");
    fgets(newStudent.name, NAME_LENGTH, stdin);
    newStudent.name[strcspn(newStudent.name, "\n")] = 0;
    
    // Get department
    printf("Enter Department: ");
    fgets(newStudent.department, DEPT_LENGTH, stdin);
    newStudent.department[strcspn(newStudent.department, "\n")] = 0;
    
    // Get age
    printf("Enter Age: ");
    while (scanf("%d", &newStudent.age) != 1 || newStudent.age < 1 || newStudent.age > 150) {
        clearInputBuffer();
        printf("⚠️  Invalid age! Please enter a valid age (1-150): ");
    }
    clearInputBuffer();
    
    // Get GPA
    printf("Enter GPA (0.0 - 4.0): ");
    while (scanf("%f", &newStudent.gpa) != 1 || newStudent.gpa < 0.0 || newStudent.gpa > 4.0) {
        clearInputBuffer();
        printf("⚠️  Invalid GPA! Please enter a valid GPA (0.0 - 4.0): ");
    }
    clearInputBuffer();
    
    // Initialize attendance
    newStudent.attendedClasses = 0;
    newStudent.totalClasses = 0;
    
    // Add student to array
    students[studentCount] = newStudent;
    studentCount++;
    
    printf("\n✅ Student added successfully!\n");
    waitForEnter();
}

void displayAllStudents() {
    if (studentCount == 0) {
        printf("\n📭 No students found in the database.\n");
        waitForEnter();
        return;
    }
    
    printf("\n═══════════════════════════════════════════════════════════════════════════════════\n");
    printf("                              📋 ALL STUDENTS LIST                                  \n");
    printf("═══════════════════════════════════════════════════════════════════════════════════\n");
    
    displayStudentHeader();
    
    for (int i = 0; i < studentCount; i++) {
        displayStudent(&students[i]);
    }
    
    printf("═══════════════════════════════════════════════════════════════════════════════════\n");
    printf("Total Students: %d\n", studentCount);
    waitForEnter();
}

void searchStudent() {
    if (studentCount == 0) {
        printf("\n📭 No students found in the database.\n");
        waitForEnter();
        return;
    }
    
    int searchChoice;
    printf("\n══════════ SEARCH STUDENT ══════════\n");
    printf("1. Search by Roll Number\n");
    printf("2. Search by Name\n");
    printf("Enter choice: ");
    
    if (scanf("%d", &searchChoice) != 1) {
        clearInputBuffer();
        printf("\n⚠️  Invalid input!\n");
        waitForEnter();
        return;
    }
    clearInputBuffer();
    
    if (searchChoice == 1) {
        char rollNumber[ROLL_LENGTH];
        printf("Enter Roll Number to search: ");
        fgets(rollNumber, ROLL_LENGTH, stdin);
        rollNumber[strcspn(rollNumber, "\n")] = 0;
        
        int index = findStudentByRollNumber(rollNumber);
        if (index != -1) {
            printf("\n✅ Student found!\n");
            displayStudentHeader();
            displayStudent(&students[index]);
        } else {
            printf("\n❌ Student with roll number '%s' not found.\n", rollNumber);
        }
    } else if (searchChoice == 2) {
        char name[NAME_LENGTH];
        printf("Enter Name to search: ");
        fgets(name, NAME_LENGTH, stdin);
        name[strcspn(name, "\n")] = 0;
        
        int found = 0;
        printf("\n");
        displayStudentHeader();
        
        for (int i = 0; i < studentCount; i++) {
            if (strstr(students[i].name, name) != NULL) {
                displayStudent(&students[i]);
                found = 1;
            }
        }
        
        if (!found) {
            printf("❌ No students found with name containing '%s'.\n", name);
        }
    } else {
        printf("\n⚠️  Invalid choice!\n");
    }
    
    waitForEnter();
}

void updateStudent() {
    if (studentCount == 0) {
        printf("\n📭 No students found in the database.\n");
        waitForEnter();
        return;
    }
    
    char rollNumber[ROLL_LENGTH];
    printf("\n══════════ UPDATE STUDENT ══════════\n");
    printf("Enter Roll Number of student to update: ");
    fgets(rollNumber, ROLL_LENGTH, stdin);
    rollNumber[strcspn(rollNumber, "\n")] = 0;
    
    int index = findStudentByRollNumber(rollNumber);
    if (index == -1) {
        printf("\n❌ Student with roll number '%s' not found.\n", rollNumber);
        waitForEnter();
        return;
    }
    
    printf("\nCurrent student information:\n");
    displayStudentHeader();
    displayStudent(&students[index]);
    
    printf("\n══════════ ENTER NEW INFORMATION ══════════\n");
    
    printf("Enter New Name (or press Enter to keep '%s'): ", students[index].name);
    char newName[NAME_LENGTH];
    fgets(newName, NAME_LENGTH, stdin);
    if (newName[0] != '\n') {
        newName[strcspn(newName, "\n")] = 0;
        strcpy(students[index].name, newName);
    }
    
    printf("Enter New Department (or press Enter to keep '%s'): ", students[index].department);
    char newDept[DEPT_LENGTH];
    fgets(newDept, DEPT_LENGTH, stdin);
    if (newDept[0] != '\n') {
        newDept[strcspn(newDept, "\n")] = 0;
        strcpy(students[index].department, newDept);
    }
    
    printf("Enter New Age (or -1 to keep %d): ", students[index].age);
    int newAge;
    if (scanf("%d", &newAge) == 1 && newAge != -1) {
        if (newAge > 0 && newAge <= 150) {
            students[index].age = newAge;
        }
    }
    clearInputBuffer();
    
    printf("Enter New GPA (or -1 to keep %.2f): ", students[index].gpa);
    float newGpa;
    if (scanf("%f", &newGpa) == 1 && newGpa != -1) {
        if (newGpa >= 0.0 && newGpa <= 4.0) {
            students[index].gpa = newGpa;
        }
    }
    clearInputBuffer();
    
    printf("\n✅ Student information updated successfully!\n");
    waitForEnter();
}

void deleteStudent() {
    if (studentCount == 0) {
        printf("\n📭 No students found in the database.\n");
        waitForEnter();
        return;
    }
    
    char rollNumber[ROLL_LENGTH];
    printf("\n══════════ DELETE STUDENT ══════════\n");
    printf("Enter Roll Number of student to delete: ");
    fgets(rollNumber, ROLL_LENGTH, stdin);
    rollNumber[strcspn(rollNumber, "\n")] = 0;
    
    int index = findStudentByRollNumber(rollNumber);
    if (index == -1) {
        printf("\n❌ Student with roll number '%s' not found.\n", rollNumber);
        waitForEnter();
        return;
    }
    
    printf("\nStudent to be deleted:\n");
    displayStudentHeader();
    displayStudent(&students[index]);
    
    printf("\n⚠️  Are you sure you want to delete this student? (y/n): ");
    char confirm;
    scanf("%c", &confirm);
    clearInputBuffer();
    
    if (tolower(confirm) == 'y') {
        for (int i = index; i < studentCount - 1; i++) {
            students[i] = students[i + 1];
        }
        studentCount--;
        printf("\n✅ Student deleted successfully!\n");
    } else {
        printf("\n❎ Deletion cancelled.\n");
    }
    
    waitForEnter();
}

void sortStudents() {
    if (studentCount == 0) {
        printf("\n📭 No students found in the database.\n");
        waitForEnter();
        return;
    }
    
    int sortChoice;
    printf("\n══════════ SORT STUDENTS ══════════\n");
    printf("1. Sort by Roll Number\n");
    printf("2. Sort by Name (Alphabetical)\n");
    printf("3. Sort by GPA (High to Low)\n");
    printf("4. Sort by Age\n");
    printf("Enter choice: ");
    
    if (scanf("%d", &sortChoice) != 1) {
        clearInputBuffer();
        printf("\n⚠️  Invalid input!\n");
        waitForEnter();
        return;
    }
    clearInputBuffer();
    
    Student temp;
    for (int i = 0; i < studentCount - 1; i++) {
        for (int j = 0; j < studentCount - i - 1; j++) {
            int shouldSwap = 0;
            
            switch (sortChoice) {
                case 1:
                    if (strcmp(students[j].rollNumber, students[j + 1].rollNumber) > 0)
                        shouldSwap = 1;
                    break;
                case 2:
                    if (strcasecmp(students[j].name, students[j + 1].name) > 0)
                        shouldSwap = 1;
                    break;
                case 3:
                    if (students[j].gpa < students[j + 1].gpa)
                        shouldSwap = 1;
                    break;
                case 4:
                    if (students[j].age > students[j + 1].age)
                        shouldSwap = 1;
                    break;
                default:
                    printf("\n⚠️  Invalid choice!\n");
                    waitForEnter();
                    return;
            }
            
            if (shouldSwap) {
                temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }
    
    printf("\n✅ Students sorted successfully!\n");
    waitForEnter();
}

void markAttendance() {
    if (studentCount == 0) {
        printf("\n📭 No students found in the database.\n");
        waitForEnter();
        return;
    }
    
    char rollNumber[ROLL_LENGTH];
    printf("\n══════════ MARK ATTENDANCE ══════════\n");
    printf("Enter Roll Number of student to mark: ");
    fgets(rollNumber, ROLL_LENGTH, stdin);
    rollNumber[strcspn(rollNumber, "\n")] = 0;
    
    int index = findStudentByRollNumber(rollNumber);
    if (index == -1) {
        printf("\n❌ Student with roll number '%s' not found.\n", rollNumber);
        waitForEnter();
        return;
    }
    
    printf("\nCurrent Attendance: %d/%d (%.1f%%)\n", 
        students[index].attendedClasses, students[index].totalClasses,
        students[index].totalClasses == 0 ? 0.0 : ((float)students[index].attendedClasses / students[index].totalClasses) * 100.0);
        
    int attended, total;
    printf("Enter additional classes attended: ");
    scanf("%d", &attended);
    printf("Enter additional total classes held: ");
    scanf("%d", &total);
    clearInputBuffer();
    
    if (attended >= 0 && total >= attended) {
        students[index].attendedClasses += attended;
        students[index].totalClasses += total;
        printf("\n✅ Attendance updated successfully!\n");
    } else {
        printf("\n⚠️  Invalid input! Total must be >= attended, and both must be >= 0.\n");
    }
    waitForEnter();
}

void generateReports() {
    if (studentCount == 0) {
        printf("\n📭 No students found in the database.\n");
        waitForEnter();
        return;
    }
    
    printf("\n══════════ ANALYTICS & REPORTS ══════════\n");
    
    float totalGpa = 0.0;
    int lowAttendanceCount = 0;
    
    for (int i = 0; i < studentCount; i++) {
        totalGpa += students[i].gpa;
        
        float attPct = (students[i].totalClasses == 0) ? 100.0 : ((float)students[i].attendedClasses / students[i].totalClasses) * 100.0;
        if (attPct < 75.0 && students[i].totalClasses > 0) {
            lowAttendanceCount++;
        }
    }
    
    printf("📊 System Overview:\n");
    printf("  Total Enrolled Students : %d\n", studentCount);
    printf("  Average System GPA      : %.2f\n", totalGpa / studentCount);
    printf("  Students below 75%% Att. : %d\n", lowAttendanceCount);
    
    if (lowAttendanceCount > 0) {
        printf("\n⚠️  Students requiring attention (Low Attendance):\n");
        displayStudentHeader();
        for (int i = 0; i < studentCount; i++) {
            float attPct = (students[i].totalClasses == 0) ? 100.0 : ((float)students[i].attendedClasses / students[i].totalClasses) * 100.0;
            if (attPct < 75.0 && students[i].totalClasses > 0) {
                displayStudent(&students[i]);
            }
        }
        printf("└──────────────┴────────────────────────────┴─────────────────────┴─────┴───────┴────────────┘\n");
    }
    
    waitForEnter();
}

void saveToFile() {
    FILE *file = fopen(FILE_NAME, "wb");
    if (file == NULL) {
        printf("\n⚠️  Error opening file for writing!\n");
        return;
    }
    
    fwrite(&studentCount, sizeof(int), 1, file);
    fwrite(students, sizeof(Student), studentCount, file);
    
    fclose(file);
}

void loadFromFile() {
    FILE *file = fopen(FILE_NAME, "rb");
    if (file == NULL) {
        studentCount = 0;
        return;
    }
    
    fread(&studentCount, sizeof(int), 1, file);
    if (studentCount > MAX_STUDENTS) {
        studentCount = MAX_STUDENTS;
    }
    
    fread(students, sizeof(Student), studentCount, file);
    
    fclose(file);
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int findStudentByRollNumber(const char* rollNumber) {
    for (int i = 0; i < studentCount; i++) {
        if (strcmp(students[i].rollNumber, rollNumber) == 0) {
            return i;
        }
    }
    return -1;
}

void displayStudentHeader() {
    printf("┌──────────────┬────────────────────────────┬─────────────────────┬─────┬───────┬────────────┐\n");
    printf("│ Roll Number  │ Name                       │ Department          │ Age │  GPA  │ Attendance │\n");
    printf("├──────────────┼────────────────────────────┼─────────────────────┼─────┼───────┼────────────┤\n");
}

void displayStudent(const Student* s) {
    float attPct = (s->totalClasses == 0) ? 0.0 : ((float)s->attendedClasses / s->totalClasses) * 100.0;
    printf("│ %-12s │ %-26s │ %-19s │ %3d │ %.2f  │ %6.1f%%   │\n", 
           s->rollNumber, s->name, s->department, s->age, s->gpa, attPct);
}

void waitForEnter() {
    printf("\nPress Enter to continue...");
    getchar();
}
