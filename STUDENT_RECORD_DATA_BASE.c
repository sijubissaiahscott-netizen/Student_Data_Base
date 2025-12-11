#include <stdio.h>
#include <string.h>

#define FILE_NAME "student_records.txt"

void addRecords() {
    FILE *fp;
    int numStudents, age;
    char name[50], course[60];

    printf("\nHow many students do you want to record? ");
    scanf("%d", &numStudents);
    getchar();  

    fp = fopen(FILE_NAME, "a");  

    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }

    for (int i = 1; i <= numStudents; i++) {
        printf("\n--- Student %d ---\n", i);

        printf("Enter Name: ");
        fgets(name, sizeof(name), stdin);

        printf("Enter Age: ");
        scanf("%d", &age);
        getchar();

        printf("Enter Section: ");
        fgets(course, sizeof(course), stdin);

        fprintf(fp, "Student %d\n", i);
        fprintf(fp, "Name: %s", name);
        fprintf(fp, "Age: %d\n", age);
        fprintf(fp, "Section: %s", course);
        fprintf(fp, "--------------------------\n\n");
    }

    fclose(fp);

    printf("\nStudent records successfully saved!\n");
}

void viewRecords() {
    FILE *fp;
    char line[200];

    fp = fopen(FILE_NAME, "r");

    if (fp == NULL) {
        printf("\nNo records found! Add some records first.\n");
        return;
    }

    printf("\n========== STUDENT DATABASE ==========\n\n");

    while (fgets(line, sizeof(line), fp)) {
        printf("%s", line);
    }

    fclose(fp);

    printf("\n=========== END OF RECORDS ===========\n");
}

void countStudentsInSection() {
    FILE *fp;
    char sectionName[60], line[200];
    int count = 0;

    printf("\nEnter the section name to count students: ");
    getchar();
    fgets(sectionName, sizeof(sectionName), stdin);

    fp = fopen(FILE_NAME, "r");

    if (fp == NULL) {
        printf("\nNo records found!\n");
        return;
    }

    
    do {
        if (fgets(line, sizeof(line), fp) == NULL)
            break;

        if (strstr(line, "Section: ") != NULL) {
            if (strstr(line, sectionName) != NULL) {
                count++;
            }
        }

    } while (!feof(fp));

    fclose(fp);

    printf("\nTotal students in section '%s' : %d\n", sectionName, count);
}

int main() {
    int choice;

    do {
        printf("\n===== STUDENT RECORD DATABASE SYSTEM =====\n");
        printf("1. Add Student Records\n");
        printf("2. View Student Records\n");
        printf("3. Count Students in a Section\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addRecords();
                break;
            case 2:
                viewRecords();
                break;
            case 3:
                countStudentsInSection();
                break;
            case 4:
                printf("\nExiting program...\n");
                break;
            default:
                printf("\nInvalid option. Try again.\n");
        }

    } while (choice != 4);

    return 0;
}
