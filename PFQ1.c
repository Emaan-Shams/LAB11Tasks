#include <stdio.h>
#include <string.h>

#define MAX 100   // maximum number of students

typedef struct {
    char name[50];
    int roll;
    int marks[3];
    float percentage;
    char grade[3];
} Student;

Student students[MAX];
int count = 0;

// Function to calculate percentage and grade
void calculateResult(Student *s) {
    int total = s->marks[0] + s->marks[1] + s->marks[2];
    s->percentage = total / 3.0;

    if (s->percentage >= 90) strcpy(s->grade, "A+");
    else if (s->percentage >= 80) strcpy(s->grade, "A");
    else if (s->percentage >= 70) strcpy(s->grade, "B+");
    else if (s->percentage >= 60) strcpy(s->grade, "B");
    else if (s->percentage >= 50) strcpy(s->grade, "C");
    else strcpy(s->grade, "F");
}

// Add student with input validation
void addStudent() {
    if (count >= MAX) {
        printf("Cannot add more students!\n");
        return;
    }

    Student s;
    printf("Enter name: ");
    scanf(" %[^\n]", s.name);
    printf("Enter roll number: ");
    scanf("%d", &s.roll);

    int i;
    for (i = 0; i < 3; i++) {
        int valid = 0;
        while (!valid) {
            printf("Enter marks for subject %d (0-100): ", i+1);
            if (scanf("%d", &s.marks[i]) != 1) {
                // scanf failed (non-numeric input)
                printf("Invalid input! Please enter a number.\n");
                // clear the buffer
                while (getchar() != '\n');
            } else if (s.marks[i] < 0 || s.marks[i] > 100) {
                printf("Marks must be between 0 and 100.\n");
            } else {
                valid = 1; // input is valid
            }
        }
    }

    calculateResult(&s);
    students[count++] = s;
    printf("Student added successfully!\n");
}


// Display all students
void displayStudents() {
    int i;
    printf("\n%-10s %-10s %-10s %-10s\n", "Roll", "Name", "Percent", "Grade");
    for (i = 0; i < count; i++) {
        printf("%-10d %-10s %-10.2f %-10s\n", students[i].roll, students[i].name,
               students[i].percentage, students[i].grade);
    }
}

// Search by roll number
void searchByRoll() {
    int roll, i;
    printf("Enter roll number: ");
    scanf("%d", &roll);
    for (i = 0; i < count; i++) {
        if (students[i].roll == roll) {
            printf("Found: %s (Roll %d) - %.2f%% Grade %s\n",
                   students[i].name, students[i].roll,
                   students[i].percentage, students[i].grade);
            return;
        }
    }
    printf("Student not found!\n");
}

// Search by name
void searchByName() {
    char name[50];
    int i;
    printf("Enter name: ");
    scanf(" %[^\n]", name);
    for (i = 0; i < count; i++) {
        if (strcmp(students[i].name, name) == 0) {
            printf("Found: %s (Roll %d) - %.2f%% Grade %s\n",
                   students[i].name, students[i].roll,
                   students[i].percentage, students[i].grade);
            return;
        }
    }
    printf("Student not found!\n");
}

// Find students by grade
void findByGrade() {
    char grade[3];
    int i;
    printf("Enter grade (A+, A, B+, B, C, F): ");
    scanf("%s", grade);
    printf("Students with grade %s:\n", grade);
    for (i = 0; i < count; i++) {
        if (strcmp(students[i].grade, grade) == 0) {
            printf("%s (Roll %d) - %.2f%%\n", students[i].name,
                   students[i].roll, students[i].percentage);
        }
    }
}

// Calculate class average
void classAverage() {
    int i;
    float sum = 0;
    for (i = 0; i < count; i++) sum += students[i].percentage;
    float avg = sum / count;
    printf("Class average = %.2f%%\n", avg);

    printf("Above average:\n");
    for (i = 0; i < count; i++) {
        if (students[i].percentage > avg)
            printf("%s (%.2f%%)\n", students[i].name, students[i].percentage);
    }

    printf("Below average:\n");
    for (i = 0; i < count; i++) {
        if (students[i].percentage < avg)
            printf("%s (%.2f%%)\n", students[i].name, students[i].percentage);
    }
}

// Display rank list
void displayRank() {
    int i, j;
    // Simple bubble sort by percentage
    for (i = 0; i < count-1; i++) {
        for (j = 0; j < count-i-1; j++) {
            if (students[j].percentage < students[j+1].percentage) {
                Student temp = students[j];
                students[j] = students[j+1];
                students[j+1] = temp;
            }
        }
    }

    printf("\nRank List:\n");
    for (i = 0; i < count; i++) {
        printf("Rank %d: %s (Roll %d) - %.2f%% Grade %s\n",
               i+1, students[i].name, students[i].roll,
               students[i].percentage, students[i].grade);
    }
}

// Menu
int main() {
    int choice;
    do {
        printf("\n--- Student Record System ---\n");
        printf("1. Add Student\n");
        printf("2. Display All Students\n");
        printf("3. Search by Roll Number\n");
        printf("4. Search by Name\n");
        printf("5. Find Students by Grade\n");
        printf("6. Class Average\n");
        printf("7. Display Rank List\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: searchByRoll(); break;
            case 4: searchByName(); break;
            case 5: findByGrade(); break;
            case 6: classAverage(); break;
            case 7: displayRank(); break;
            case 0: printf("Exiting...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while(choice != 0);

    return 0;
}

