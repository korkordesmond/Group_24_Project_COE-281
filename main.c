#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>


/* ─────────────────────────── Constant Variables ─────────────────────────── */
#define MAX_STUDENTS 100
#define MAX_SUBJECTS 10
#define FILE_NAME    "studentData.csv" // .csv was used since it is human readable and simple


/* ─────────────────────────── Stucture Definition ─────────────────────────── */

//"typedef struct" was used so we dont need always add "struct" when we want to access a Student variable
typedef struct {
    char  name[100];
    int   total_subjects;
    float scores[MAX_SUBJECTS];
    float average;
} Student;

Student students[MAX_STUDENTS]; //creates 100 student slots
int     total_students = 0;


/* ─────────────────────────── Function Declarations ─────────────────────────── */
void addData();
void saveData();
void loadData();
void clearBuffer();
void displayData();
void sortStudents();
void searchStudent();
float classAverage();
void updateStudent();
void deleteStudent();
void showStatistics();
char grade(float average);
void inputScores(Student *student);
float computeAverage(float scores[], int length);

/* ─────────────────────────── Main Function ─────────────────────────── */
int main() {
    char response;

    printf("\n======================= STUDENT GRADES MANAGER =======================\n");

    FILE *file = fopen(FILE_NAME, "r");
    if (file) { fclose(file); loadData(); }

    while (true) {
        printf("\n[A]: Add Students      [D]: Display All        [S]: Search\n"
               "[U]: Update Scores     [X]: Delete Student     [T]: Statistics\n"
               "[O]: Sort Students     [W]: Save to File       [L]: Load from File\n"
               "[Q]: Quit\n"
               " Enter an Option: ");

        scanf(" %c", &response);
        getchar();
        response = toupper(response);

        switch (response) {
            case 'A': addData();        break;
            case 'D': displayData();    break;
            case 'S': searchStudent();  break;
            case 'U': updateStudent();  break;
            case 'X': deleteStudent();  break;
            case 'T': showStatistics(); break;
            case 'O': sortStudents();   break;
            case 'W': saveData();       break;
            case 'L': loadData();       break;
            case 'Q':
                saveData();
                printf("\n===========================================================\n");
                printf("                 Bye! Program terminated :(");
                printf("\n===========================================================\n");
                return 0;
            default:
                printf("\n\t\tError: Invalid Option\n");
        }
    }
}

//clears any excess newline character
void clearBuffer() {
    while (getchar() != '\n');
}

// return grade of the average
char grade(float average) {
    if      (average >= 70) return 'A';
    else if (average >= 65) return 'B';
    else if (average >= 60) return 'C';
    else if (average >= 55) return 'D';
    else if (average >= 50) return 'E';
    else                return 'F';
}

//returns average of scores
float computeAverage(float scores[], int length) {
    float total = 0;
    for (int i = 0; i < length; i++) total += scores[i];
    return total / length;
}

//returns class average
float classAverage() {
    if (total_students == 0) return 0.0f;
    float total = 0;
    for (int i = 0; i < total_students; i++) total += students[i].average;
    return total / total_students;
}

//return index of student if name is found else -1
int findStudent(const char *name) {
    for (int i = 0; i < total_students; i++)
        if (strcasecmp(students[i].name, name) == 0)
            return i;
    return -1;
}

//validate and accepts scores from student
void inputScores(Student *student) {
    while (1) {
        printf("  Enter number of subjects (1-%d): ", MAX_SUBJECTS);
        if (scanf("%d", &student->total_subjects) == 1 &&
            student->total_subjects >= 1 && student->total_subjects <= MAX_SUBJECTS) {
            clearBuffer();
            break;
        } else {
            printf("\t\tError: Must be between 1 and %d.\n", MAX_SUBJECTS);
            clearBuffer();
        }
    }

    for (int j = 0; j < student->total_subjects; j++) {
        while (1) {
            printf("  Subject %d score (0-100): ", j + 1);
            if (scanf("%f", &student->scores[j]) == 1 &&
                student->scores[j] >= 0 && student->scores[j] <= 100) {
                clearBuffer();
                break;
            } else {
                printf("\t\tError: Invalid score.\n");
                clearBuffer();
            }
        }
    }

    student->average = computeAverage(student->scores, student->total_subjects);
}

//displays students data
void displayData() {
    if (total_students == 0) {
        printf("\n\t\tError: No Data to Display\n");
        return;
    }
    printf("\n========================== STUDENTS DATA ==========================\n");
    printf("\n------------------------------------------------------------------\n");
    printf("%-4s | %-25s | %-8s | %-10s | %-7s|\n",
           "S/N", "NAME", "SUBJECTS", "AVERAGE", "GRADE");
    printf("------------------------------------------------------------------\n");
    for (int i = 0; i < total_students; i++) {
        printf("%4d | %-25s | %-8d | %-10.2f | %-7c|\n",
               i + 1,
               students[i].name,
               students[i].total_subjects,
               students[i].average,
               grade(students[i].average));
    }
    printf("------------------------------------------------------------------\n");
    printf("Class Average: %.2f\n", classAverage());
}

//allows user to add data
void addData() {
    int student_count;

    while (1) {
        printf("\nEnter the number of students to add: ");
        if (scanf("%d", &student_count) == 1 &&
            student_count > 0 &&
            (total_students + student_count) <= MAX_STUDENTS) {
            clearBuffer();
            break;
        } else {
            printf("\n\t\tError: Invalid input. Try again.\n");
            clearBuffer();
        }
    }

    int start = total_students; //mark the start as the end of the former data(total students)
    total_students += student_count; //updates total students by adding the number of new students

    for (int i = start; i < total_students; i++) {
        printf("\nSTUDENT %d\n", i + 1);

        while (1) {
            printf("  Enter fullname: ");
            fgets(students[i].name, sizeof(students[i].name), stdin);
            students[i].name[strcspn(students[i].name, "\n")] = '\0';//removes the newline character that fgets automatically adds 

            //ensures name is not empty
            if (strlen(students[i].name) == 0) {
                printf("\t\tError: Name cannot be empty.\n");
                continue;
            }
            int hasDigit = 0;

            //ensures name does not contain any digit
            for (int k = 0; students[i].name[k]; k++)
                if (isdigit(students[i].name[k])) { hasDigit = 1; break; }
            if (hasDigit) { printf("\t\tError: Name must not contain numbers.\n"); continue; }

            int duplicate = 0;
            //ensures no duplications
            for (int k = 0; k < i; k++)
                if (strcasecmp(students[k].name, students[i].name) == 0) { duplicate = 1; break; }
            if (duplicate) { printf("\t\tError: Student already exists.\n"); continue; }

            break;
        }

        inputScores(&students[i]);

        printf("\t\tAdded  %s's data!  Average: %.2f | Grade: %c\n",
               students[i].name, students[i].average, grade(students[i].average));
    }

    saveData();
}

//allows user to search for a student
void searchStudent(void) {
    char name[100];
    printf("\nEnter name to search: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    int i = findStudent(name);
    if (i == -1) { printf("\n\t\tError: Student not found.\n"); return; }

    printf("\n-------------------------------------------------------\n");
    printf("  Name     : %s\n",   students[i].name);
    printf("  Subjects : %d\n",   students[i].total_subjects);
    for (int j = 0; j < students[i].total_subjects; j++)
        printf("    Subject %d : %.2f\n", j + 1, students[i].scores[j]);
    printf("  Average  : %.2f\n", students[i].average);
    printf("  Grade    : %c\n",   grade(students[i].average));
    printf("-------------------------------------------------------\n");
}

//allows user to update a user's scores
void updateStudent() {
    char name[100];
    printf("\nEnter student name to update: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    int i = findStudent(name);
    if (i == -1) { printf("\n\t\tError: Student not found.\n"); return; }

    printf("Re-enter scores for %s:\n", students[i].name);
    inputScores(&students[i]);

    printf("\n\t\tUpdated %s's data!  Average: %.2f | Grade: %c\n",
           students[i].name, students[i].average, grade(students[i].average));
}

//allows user to delete a user
void deleteStudent() {
    char name[100];
    printf("\nEnter student name to delete: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';

    int i = findStudent(name);
    if (i == -1) { printf("\n\t\tError: Student not found.\n"); return; }

    //overwrites student with the next student and update the indexes of the ones following
    for (int j = i; j < total_students - 1; j++)
        students[j] = students[j + 1];
    total_students--;

    printf("\n\t\tStudent '%s' deleted.\n", name);
}

//show class statistics
void showStatistics() {
    if (total_students == 0) { printf("\n\t\tError: No Data to Display\n"); return; }

    float high = students[0].average, low = students[0].average;
    int   high_index = 0, low_index = 0;
    int   grade_distributions[6] = {0};

    for (int i = 0; i < total_students; i++) {
        if (students[i].average > high) { high = students[i].average; high_index = i; }
        if (students[i].average < low)  { low  = students[i].average; low_index = i; }

        switch (grade(students[i].average)) {
            case 'A': grade_distributions[0]++; break;
            case 'B': grade_distributions[1]++; break;
            case 'C': grade_distributions[2]++; break;
            case 'D': grade_distributions[3]++; break;
            case 'E': grade_distributions[4]++; break;
            default:  grade_distributions[5]++; break;
        }
    }

    printf("\n==================== CLASS STATISTICS ====================\n");
    printf("  Total Students : %d\n",   total_students);
    printf("  Class Average  : %.2f\n", classAverage());
    printf("  Highest Average: %.2f  (%s)\n", high, students[high_index].name);
    printf("  Lowest Average : %.2f  (%s)\n", low,  students[low_index].name);
    printf("\n  Grade Distribution:\n");
    printf("    A (70-100) : %d students\n", grade_distributions[0]);
    printf("    B (65-69)  : %d students\n", grade_distributions[1]);
    printf("    C (60-64)  : %d students\n", grade_distributions[2]);
    printf("    D (55-59)  : %d students\n", grade_distributions[3]);
    printf("    E (50-54)  : %d students\n", grade_distributions[4]);
    printf("    F (0-49)   : %d students\n", grade_distributions[5]);
    printf("==========================================================\n");
}

//sorts the students
void sortStudents() {
    if (total_students == 0) { printf("\n\t\tError: No Data to Sort\n"); return; }

    printf("\nSort by:\n");
    printf("  [1] Name (A-Z)\n");
    printf("  [2] Average (High to Low)\n");
    printf("  [3] Average (Low to High)\n");
    printf("  Enter option: ");

    int choice;
    if (scanf("%d", &choice) != 1 || choice < 1 || choice > 3) {
        printf("\n\t\tError: Invalid option.\n");
        clearBuffer();
        return;
    }
    clearBuffer();

    for (int i = 0; i < total_students - 1; i++) {
        for (int j = 0; j < total_students - i - 1; j++) {
            int swap = 0;
            //checks if we must swap
            if (choice == 1) swap = strcmp(students[j].name, students[j+1].name) > 0;
            if (choice == 2) swap = students[j].average < students[j+1].average;
            if (choice == 3) swap = students[j].average > students[j+1].average;

            if (swap) {
                Student tmp   = students[j];
                students[j]   = students[j+1];
                students[j+1] = tmp;
            }
        }
    }

    displayData();
}

//save records to csv file 
void saveData() {
    FILE *file = fopen(FILE_NAME, "w");
    if (!file) { printf("\n\t\tError: Could not open file for saving.\n"); return; }

    //first line 
    fprintf(file, "name,total_subjects");
    for (int j = 0; j < MAX_SUBJECTS; j++)
        fprintf(file, ",subject%d", j + 1);
    fprintf(file, ",average\n");

    //line per student
    for (int i = 0; i < total_students; i++) {
        fprintf(file, "%s,%d", students[i].name, students[i].total_subjects);
        for (int j = 0; j < MAX_SUBJECTS; j++) {
            if (j < students[i].total_subjects)
                fprintf(file, ",%.2f", students[i].scores[j]);
            else
                fprintf(file, ",");//empty cell for unused slots
        }
        fprintf(file, ",%.2f\n", students[i].average);
    }

    fclose(file);
    printf("\n\t\tData saved successfully to \"%s\"\n", FILE_NAME);
}

//load records from csv file
void loadData() {
    FILE *file = fopen(FILE_NAME, "r");
    if (!file) { printf("\n\t\tError: No saved data found.\n"); return; }

    char line[512];
    total_students = 0;

    //skips first line
    if (!fgets(line, sizeof(line), file)) { fclose(file); return; }

    //parse data for each line
    while (fgets(line, sizeof(line), file) && total_students < MAX_STUDENTS) {
        line[strcspn(line, "\n")] = '\0';
        if (strlen(line) == 0) continue;

        Student *student = &students[total_students];
        char *token;

        // getting name
        token = strtok(line, ",");//break line into token where they are separated by the comma
        if (!token) continue; 
        strncpy(student->name, token, sizeof(student->name) - 1);
        student->name[sizeof(student->name) - 1] = '\0';

        // getting total_subjects 
        token = strtok(NULL, ",");//gets the second part after the comma
        if (!token) continue;
        student->total_subjects = atoi(token);//atoi converts the string to an integer

        // getting scores (MAX_SUBJECTS columns) 
        for (int j = 0; j < MAX_SUBJECTS; j++) {
            token = strtok(NULL, ",");
            student->scores[j] = (token && strlen(token) > 0) ? atof(token) : 0.0f;
        }

        //getting average 
        token = strtok(NULL, ",");
        student->average = token ? atof(token) : computeAverage(student->scores, student->total_subjects);

        total_students++;
    }

    fclose(file);
    printf("\n\t\tData loaded successfully from \"%s\"\n", FILE_NAME);
}
