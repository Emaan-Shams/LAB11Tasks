#include <stdio.h>
#include <string.h>
#include <time.h>

struct Employee {
    int id;
    char name[50];
    char department[20];
    char designation[20];
    float salary;
    int joinDay, joinMonth, joinYear;
    char phone[20];
    char email[50];
    int experience;
};

int calculateExperience(int d, int m, int y) {
    time_t t = time(NULL);
    struct tm *current = localtime(&t);
    int years = current->tm_year + 1900 - y;
    if (m > (current->tm_mon + 1) || (m == (current->tm_mon + 1) && d > current->tm_mday)) years--;
    return years;
}

void flushInput() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

int main() {
    struct Employee employees[100];
    int n, i=0, j, choice;
    char searchDept[20], searchDesig[20];
    int searchExp;
    float totalSalary;
    printf("Enter number of employees: ");
    scanf("%d", &n);
    flushInput();
    for(i=0;i<n;i++) {
        printf("\nEmployee %d\n", i+1);
        printf("Enter Employee ID: ");
        scanf("%d", &employees[i].id);
        flushInput();
        printf("Enter Name: ");
        fgets(employees[i].name, sizeof(employees[i].name), stdin);
        employees[i].name[strcspn(employees[i].name, "\n")] = 0;
        printf("Enter Department (IT/HR/Finance/Marketing/Operations): ");
        fgets(employees[i].department, sizeof(employees[i].department), stdin);
        employees[i].department[strcspn(employees[i].department, "\n")] = 0;
        printf("Enter Designation (Intern/Junior/Senior/Manager/Director): ");
        fgets(employees[i].designation, sizeof(employees[i].designation), stdin);
        employees[i].designation[strcspn(employees[i].designation, "\n")] = 0;
        printf("Enter Salary: ");
        scanf("%f", &employees[i].salary);
        flushInput();
        printf("Enter Date of Joining (dd mm yyyy): ");
        scanf("%d %d %d", &employees[i].joinDay, &employees[i].joinMonth, &employees[i].joinYear);
        flushInput();
        printf("Enter Phone: ");
        fgets(employees[i].phone, sizeof(employees[i].phone), stdin);
        employees[i].phone[strcspn(employees[i].phone, "\n")] = 0;
        printf("Enter Email: ");
        fgets(employees[i].email, sizeof(employees[i].email), stdin);
        employees[i].email[strcspn(employees[i].email, "\n")] = 0;
        employees[i].experience = calculateExperience(employees[i].joinDay, employees[i].joinMonth, employees[i].joinYear);
    }
    do {
        printf("\n1. Department-wise salary stats\n2. Annual appraisal\n3. Search by department\n4. Search by designation\n5. Search by experience\n6. Promotion eligibility\n7. Exit\nEnter choice: ");
        scanf("%d", &choice);
        flushInput();
        if(choice==1) {
            totalSalary=0;
            for(i=0;i<n;i++) totalSalary+=employees[i].salary;
            printf("Average Salary: %.2f\n", totalSalary/n);
            for(i=0;i<n;i++) printf("%s %s %.2f\n", employees[i].name, employees[i].department, employees[i].salary);
        }
        else if(choice==2) {
            for(i=0;i<n;i++) {
                int perf;
                printf("Enter performance percent increment (5-15) for %s: ", employees[i].name);
                scanf("%d", &perf);
                flushInput();
                if(perf>=5 && perf<=15) employees[i].salary += employees[i].salary*perf/100.0;
            }
        }
        else if(choice==3) {
            printf("Enter Department: ");
            fgets(searchDept, sizeof(searchDept), stdin);
            searchDept[strcspn(searchDept, "\n")] = 0;
            for(i=0;i<n;i++) if(strcmp(employees[i].department,searchDept)==0) printf("%s %s %.2f\n", employees[i].name, employees[i].department, employees[i].salary);
        }
        else if(choice==4) {
            printf("Enter Designation: ");
            fgets(searchDesig, sizeof(searchDesig), stdin);
            searchDesig[strcspn(searchDesig, "\n")] = 0;
            for(i=0;i<n;i++) if(strcmp(employees[i].designation,searchDesig)==0) printf("%s %s %.2f\n", employees[i].name, employees[i].designation, employees[i].salary);
        }
        else if(choice==5) {
            printf("Enter minimum years of experience: ");
            scanf("%d", &searchExp);
            flushInput();
            for(i=0;i<n;i++) if(employees[i].experience>=searchExp) printf("%s %d years\n", employees[i].name, employees[i].experience);
        }
        else if(choice==6) {
            for(i=0;i<n;i++) if(employees[i].experience>3) printf("%s eligible for promotion (%d years)\n", employees[i].name, employees[i].experience);
        }
    } while(choice!=7);
    return 0;
}

