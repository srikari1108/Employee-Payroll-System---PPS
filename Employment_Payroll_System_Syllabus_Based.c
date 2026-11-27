#include <stdio.h>
#include <string.h>

#define MAX 100

struct Employee
{
    int id;
    char name[50];
    char department[30];
    char designation[30];
    float basicSalary;
    float hra, da, deductions;
    float grossSalary, netSalary;
};

struct Employee emp[MAX];
int count = 0;

// Function declarations
void loadEmployees();
int saveEmployees();
void addEmployee();
void displayEmployees();
void searchEmployee();
void calculateSalary(int index);
void generatePayslip();
void payrollSummary();
void sortEmployees();
int findEmployee(int id);
int readInteger(char message[]);
float readSalary(char message[]);
void readText(char message[], char text[], int size);

// Read integer input
int readInteger(char message[])
{
    char input[100];
    int value;
    char extra;

    while (1)
    {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL)
            continue;

        if (sscanf(input, "%d %c", &value, &extra) == 1)
            return value;

        printf("Invalid input! Enter a number.\n");
    }
}

// Read salary input
float readSalary(char message[])
{
    char input[100];
    float value;
    char extra;

    while (1)
    {
        printf("%s", message);

        if (fgets(input, sizeof(input), stdin) == NULL)
            continue;

        if (sscanf(input, "%f %c", &value, &extra) == 1 &&
            value > 0 && value <= 1000000000.0f)
            return value;

        printf("Invalid salary! Enter a positive amount.\n");
    }
}

// Read text input
void readText(char message[], char text[], int size)
{
    while (1)
    {
        int length;
        int ch;

        printf("%s", message);

        if (fgets(text, size, stdin) == NULL)
            continue;

        length = strcspn(text, "\n");

        if (text[length] == '\n')
            text[length] = '\0';
        else
        {
            while ((ch = getchar()) != '\n' && ch != EOF);
        }

        if (strlen(text) == 0 || strchr(text, '|') != NULL)
        {
            printf("Invalid input! Try again.\n");
            continue;
        }

        return;
    }
}

// Calculate salary
void calculateSalary(int index)
{
    emp[index].hra = emp[index].basicSalary * 0.20f;
    emp[index].da = emp[index].basicSalary * 0.10f;

    emp[index].grossSalary =
        emp[index].basicSalary +
        emp[index].hra +
        emp[index].da;

    emp[index].deductions =
        emp[index].basicSalary * 0.05f;

    emp[index].netSalary =
        emp[index].grossSalary -
        emp[index].deductions;
}

// Find employee
int findEmployee(int id)
{
    int i;

    for (i = 0; i < count; i++)
    {
        if (emp[i].id == id)
            return i;
    }

    return -1;
}

// Save employee records
int saveEmployees()
{
    FILE *fp;
    int i;

    fp = fopen("employees.txt", "w");

    if (fp == NULL)
        return 0;

    for (i = 0; i < count; i++)
    {
        if (fprintf(fp, "%d|%s|%s|%s|%.2f\n",
                    emp[i].id,
                    emp[i].name,
                    emp[i].department,
                    emp[i].designation,
                    emp[i].basicSalary) < 0)
        {
            fclose(fp);
            return 0;
        }
    }

    if (fclose(fp) != 0)
        return 0;

    return 1;
}

// Load employee records
void loadEmployees()
{
    FILE *fp;
    struct Employee temp;

    fp = fopen("employees.txt", "r");

    if (fp == NULL)
        return;

    while (count < MAX)
    {
        if (fscanf(fp, "%d|%49[^|]|%29[^|]|%29[^|]|%f\n",
                   &temp.id,
                   temp.name,
                   temp.department,
                   temp.designation,
                   &temp.basicSalary) != 5)
            break;

        if (temp.id <= 0 || temp.basicSalary <= 0 ||
            findEmployee(temp.id) != -1)
            continue;

        emp[count] = temp;
        calculateSalary(count);
        count++;
    }

    fclose(fp);
}

// Add employee
void addEmployee()
{
    int id;

    if (count >= MAX)
    {
        printf("Employee limit reached!\n");
        return;
    }

    printf("\n--- ADD EMPLOYEE ---\n");

    id = readInteger("Enter Employee ID: ");

    if (id <= 0 || findEmployee(id) != -1)
    {
        printf("Invalid or duplicate Employee ID!\n");
        return;
    }

    emp[count].id = id;

    readText("Enter Employee Name: ",
             emp[count].name, 50);

    readText("Enter Department: ",
             emp[count].department, 30);

    readText("Enter Designation: ",
             emp[count].designation, 30);

    emp[count].basicSalary =
        readSalary("Enter Basic Salary: ");

    calculateSalary(count);
    count++;

    if (saveEmployees())
        printf("\nEmployee added and saved successfully!\n");
    else
        printf("\nEmployee added in memory, but saving failed!\n");
}

// Display employee details
void displayEmployees()
{
    int i;

    if (count == 0)
    {
        printf("\nNo employee records found!\n");
        return;
    }

    printf("\n========== EMPLOYEE DETAILS ==========\n");

    for (i = 0; i < count; i++)
    {
        calculateSalary(i);

        printf("\nEmployee ID   : %d", emp[i].id);
        printf("\nName          : %s", emp[i].name);
        printf("\nDepartment    : %s", emp[i].department);
        printf("\nDesignation   : %s", emp[i].designation);
        printf("\nBasic Salary  : %.2f", emp[i].basicSalary);
        printf("\nGross Salary  : %.2f", emp[i].grossSalary);
        printf("\nNet Salary    : %.2f\n", emp[i].netSalary);
    }
}

// Search employee
void searchEmployee()
{
    int id, index;

    id = readInteger("\nEnter Employee ID to search: ");

    index = findEmployee(id);

    if (index == -1)
    {
        printf("Employee not found!\n");
        return;
    }

    calculateSalary(index);

    printf("\nEmployee Found!\n");
    printf("ID          : %d\n", emp[index].id);
    printf("Name        : %s\n", emp[index].name);
    printf("Department  : %s\n", emp[index].department);
    printf("Designation : %s\n", emp[index].designation);
    printf("Basic Salary: %.2f\n", emp[index].basicSalary);
    printf("Net Salary  : %.2f\n", emp[index].netSalary);
}

// Generate payslip
void generatePayslip()
{
    int id, index;
    FILE *fp;
    char filename[50];

    id = readInteger("\nEnter Employee ID: ");

    index = findEmployee(id);

    if (index == -1)
    {
        printf("Employee not found!\n");
        return;
    }

    calculateSalary(index);

    sprintf(filename, "payslip_%d.txt", id);

    fp = fopen(filename, "w");

    if (fp == NULL)
    {
        printf("Unable to create payslip!\n");
        return;
    }

    fprintf(fp, "====================================\n");
    fprintf(fp, "          COMPANY PAYSLIP           \n");
    fprintf(fp, "====================================\n");

    fprintf(fp, "\nEmployee ID   : %d", emp[index].id);
    fprintf(fp, "\nEmployee Name : %s", emp[index].name);
    fprintf(fp, "\nDepartment    : %s", emp[index].department);
    fprintf(fp, "\nDesignation   : %s\n", emp[index].designation);

    fprintf(fp, "\n------------------------------------\n");
    fprintf(fp, "             SALARY DETAILS         \n");
    fprintf(fp, "------------------------------------\n");

    fprintf(fp, "\nBasic Salary  : Rs. %.2f", emp[index].basicSalary);
    fprintf(fp, "\nHRA           : Rs. %.2f", emp[index].hra);
    fprintf(fp, "\nDA            : Rs. %.2f", emp[index].da);
    fprintf(fp, "\nGross Salary  : Rs. %.2f", emp[index].grossSalary);
    fprintf(fp, "\nDeductions    : Rs. %.2f", emp[index].deductions);

    fprintf(fp, "\n------------------------------------\n");
    fprintf(fp, "\nNET SALARY    : Rs. %.2f\n", emp[index].netSalary);

    fprintf(fp, "\n====================================\n");
    fprintf(fp, "          END OF PAYSLIP            \n");
    fprintf(fp, "====================================\n");

    if (fclose(fp) != 0)
    {
        printf("Error saving payslip!\n");
        return;
    }

    printf("\nPayslip generated successfully!\n");
    printf("File name: %s\n", filename);
}

// Sort employees by ID using Bubble Sort
void sortEmployees()
{
    int i, j;
    struct Employee temp;

    if (count == 0)
    {
        printf("\nNo employee records available to sort!\n");
        return;
    }

    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - i - 1; j++)
        {
            if (emp[j].id > emp[j + 1].id)
            {
                temp = emp[j];
                emp[j] = emp[j + 1];
                emp[j + 1] = temp;
            }
        }
    }

    if (saveEmployees())
        printf("\nEmployee records sorted by ID and saved successfully!\n");
    else
        printf("\nRecords sorted, but saving failed!\n");

    displayEmployees();
}

// Payroll summary
void payrollSummary()
{
    int i;
    float totalGross = 0, totalNet = 0;

    if (count == 0)
    {
        printf("\nNo employee records available!\n");
        return;
    }

    for (i = 0; i < count; i++)
    {
        calculateSalary(i);

        totalGross += emp[i].grossSalary;
        totalNet += emp[i].netSalary;
    }

    printf("\n========== PAYROLL SUMMARY ==========\n");
    printf("Total Employees : %d\n", count);
    printf("Total Gross Pay : Rs. %.2f\n", totalGross);
    printf("Total Net Pay   : Rs. %.2f\n", totalNet);
}

// Main function
int main()
{
    int choice;

    loadEmployees();

    printf("\n====================================\n");
    printf("   EMPLOYMENT PAYROLL SYSTEM\n");
    printf("====================================\n");

    do
    {
        printf("\n1. Add Employee");
        printf("\n2. Display Employee Details");
        printf("\n3. Search Employee");
        printf("\n4. Generate Payslip");
        printf("\n5. Payroll Summary");
        printf("\n6. Sort Employees by ID");
        printf("\n7. Exit");

        printf("\n\nEnter your choice: ");

        choice = readInteger("");

        switch (choice)
        {
            case 1:
                addEmployee();
                break;

            case 2:
                displayEmployees();
                break;

            case 3:
                searchEmployee();
                break;

            case 4:
                generatePayslip();
                break;

            case 5:
                payrollSummary();
                break;

            case 6:
                sortEmployees();
                break;

            case 7:
                if (saveEmployees())
                    printf("\nEmployee records saved successfully!\n");
                else
                    printf("\nWarning: Unable to save employee records!\n");

                printf("Thank you for using the Payroll System!\n");
                break;

            default:
                printf("\nInvalid choice! Select 1 to 7.\n");
        }

    } while (choice != 7);

    return 0;
}