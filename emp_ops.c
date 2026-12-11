#include "emp.h"

void load_employees(EMP *emp, int *count, int *used_id)
{
    FILE *fp;
    EMP *p;

    fp = fopen("employees.txt", "r");
    if (fp == NULL)
    {
        *count = 0;
        return;
    }

    *count = 0;
    p = emp;

    while ((*count) < 100 &&
           fscanf(fp, " %d|%29[^|]|%39[^|]|%29[^|]|%29[^|]|%19[^|]|%29[^|]|%24[^|]|%39[^|]|%39[^|]|%39[^|]|%f|%d|%d",
                  &p->id, p->password, p->name, p->dept, p->desg,
                  p->phone, p->district, p->nid, p->father_name,
                  p->mother_name, p->prev_company, &p->salary,
                  &p->present, &p->absent) == 14)
    {
        if (p->id >= 1 && p->id < 10000)
        {
            used_id[p->id] = 1;
        }
        p++;
        (*count)++;
    }

    fclose(fp);
}

void save_employees(EMP *emp, int count)
{
    FILE *fp;
    EMP *p;
    int i;

    fp = fopen("employees.txt", "w");
    if (fp == NULL)
    {
        printf("\n  [!] Cannot open employees.txt\n");
        return;
    }

    for (i = 0; i < count; i++)
    {
        p = emp + i;
        fprintf(fp, "%d|%s|%s|%s|%s|%s|%s|%s|%s|%s|%s|%.2f|%d|%d\n",
                p->id, p->password, p->name, p->dept, p->desg,
                p->phone, p->district, p->nid, p->father_name,
                p->mother_name, p->prev_company, p->salary,
                p->present, p->absent);
    }

    fclose(fp);
}

int find_employee(EMP *emp, int count, int id)
{
    EMP *p;
    int i;

    for (i = 0; i < count; i++)
    {
        p = emp + i;
        if (p->id == id)
        {
            return i;
        }
    }

    return -1;
}

void show_all_employees(EMP *emp, int count)
{
    EMP *p;
    int i;

    if (count == 0)
    {
        printf("\n  [!] No employees registered yet.\n");
        return;
    }

    printf("\n  ========================================================\n");
    printf("                    ALL EMPLOYEES LIST\n");
    printf("  ========================================================\n");

    for (i = 0; i < count; i++)
    {
        p = emp + i;
        printf("\n  [%d] Employee ID : %d\n", i + 1, p->id);
        printf("      Full Name   : %s\n", p->name);
        printf("      Department  : %s\n", p->dept);
        printf("      Designation : %s\n", p->desg);
        printf("      Phone       : %s\n", p->phone);
        printf("      District    : %s\n", p->district);
        printf("      NID Number  : %s\n", p->nid);
        printf("      Salary      : %.2f\n", p->salary);
        printf("      Attendance  : Present %d  |  Absent %d\n", p->present, p->absent);
        printf("  --------------------------------------------------------\n");
    }

    printf("  Total Employees: %d\n", count);
}

void search_by_id(EMP *emp, int count)
{
    int id;
    int pos;

    printf("\n  Enter Employee ID to search: ");
    scanf("%d", &id);

    pos = find_employee(emp, count, id);
    if (pos == -1)
    {
        printf("\n  [!] Employee not found.\n");
        return;
    }

    view_my_profile(emp, pos);
}

void search_by_name(EMP *emp, int count)
{
    EMP *p;
    char search_name[40];
    int i;
    int found = 0;

    printf("\n  Enter Full Name to search: ");
    scanf(" %39[^\n]", search_name);

    for (i = 0; i < count; i++)
    {
        p = emp + i;
        if (strcmp(p->name, search_name) == 0)
        {
            view_my_profile(emp, i);
            found = 1;
        }
    }

    if (found == 0)
    {
        printf("\n  [!] Employee not found.\n");
    }
}

void update_employee(EMP *emp, int count)
{
    EMP *p;
    int id;
    int pos;
    int choice = -1;
    int c;
    float new_salary;

    printf("\n  Enter Employee ID to update: ");
    if (scanf("%d", &id) != 1)
    {
        while ((c = getchar()) != '\n' && c != EOF)
        {
        }
        printf("\n  [!] Invalid ID. Please enter a number.\n");
        pause_screen();
        return;
    }

    pos = find_employee(emp, count, id);
    if (pos == -1)
    {
        printf("\n  [!] Employee not found.\n");
        pause_screen();
        return;
    }

    p = emp + pos;

    while (choice != 0)
    {
        clear_screen();
        printf("\n  +========================================+\n");
        printf("  |        UPDATE EMPLOYEE (ID: %-4d)      |\n", p->id);
        printf("  +========================================+\n");
        printf("  Name : %s\n", p->name);
        printf("  ------------------------------------------\n");
        printf("  [1] Full Name\n");
        printf("  [2] Department\n");
        printf("  [3] Designation\n");
        printf("  [4] Phone Number\n");
        printf("  [5] District\n");
        printf("  [6] NID Number\n");
        printf("  [7] Basic Salary\n");
        printf("  [8] Update All Information\n");
        printf("  [0] Done / Back\n");
        printf("  ------------------------------------------\n");
        printf("  What do you want to update? ");

        if (scanf("%d", &choice) != 1)
        {
            choice = -1;
            while ((c = getchar()) != '\n' && c != EOF)
            {
            }
        }

        switch (choice)
        {
            case 1:
                printf("\n  Current Name : %s\n", p->name);
                printf("  New Name     : ");
                scanf(" %39[^\n]", p->name);
                save_employees(emp, count);
                printf("\n  [OK] Name updated!\n");
                pause_screen();
                break;
            case 2:
                printf("\n  Current Department : %s\n", p->dept);
                printf("  New Department     : ");
                scanf(" %29[^\n]", p->dept);
                save_employees(emp, count);
                printf("\n  [OK] Department updated!\n");
                pause_screen();
                break;
            case 3:
                printf("\n  Current Designation : %s\n", p->desg);
                printf("  New Designation     : ");
                scanf(" %29[^\n]", p->desg);
                save_employees(emp, count);
                printf("\n  [OK] Designation updated!\n");
                pause_screen();
                break;
            case 4:
                printf("\n  Current Phone : %s\n", p->phone);
                printf("  New Phone     : ");
                scanf(" %19[^\n]", p->phone);
                save_employees(emp, count);
                printf("\n  [OK] Phone number updated!\n");
                pause_screen();
                break;
            case 5:
                printf("\n  Current District : %s\n", p->district);
                printf("  New District     : ");
                scanf(" %29[^\n]", p->district);
                save_employees(emp, count);
                printf("\n  [OK] District updated!\n");
                pause_screen();
                break;
            case 6:
                printf("\n  Current NID : %s\n", p->nid);
                printf("  New NID     : ");
                scanf(" %24[^\n]", p->nid);
                save_employees(emp, count);
                printf("\n  [OK] NID updated!\n");
                pause_screen();
                break;
            case 7:
                printf("\n  Current Salary : %.2f\n", p->salary);
                printf("  New Salary (numbers only, e.g. 45000): ");
                if (scanf("%f", &new_salary) != 1 || new_salary < 0)
                {
                    while ((c = getchar()) != '\n' && c != EOF)
                    {
                    }
                    printf("\n  [!] Invalid salary. Enter a positive number only.\n");
                }
                else
                {
                    while ((c = getchar()) != '\n' && c != EOF)
                    {
                    }
                    p->salary = new_salary;
                    save_employees(emp, count);
                    printf("\n  [OK] Salary updated to %.2f!\n", p->salary);
                }
                pause_screen();
                break;
            case 8:
                printf("\n  New Full Name    : ");
                scanf(" %39[^\n]", p->name);
                printf("  New Department   : ");
                scanf(" %29[^\n]", p->dept);
                printf("  New Designation  : ");
                scanf(" %29[^\n]", p->desg);
                printf("  New Phone Number : ");
                scanf(" %19[^\n]", p->phone);
                printf("  New District     : ");
                scanf(" %29[^\n]", p->district);
                printf("  New NID Number   : ");
                scanf(" %24[^\n]", p->nid);
                printf("  New Basic Salary (numbers only): ");
                if (scanf("%f", &new_salary) != 1 || new_salary < 0)
                {
                    while ((c = getchar()) != '\n' && c != EOF)
                    {
                    }
                    printf("\n  [!] Invalid salary. Kept previous salary %.2f.\n", p->salary);
                }
                else
                {
                    while ((c = getchar()) != '\n' && c != EOF)
                    {
                    }
                    p->salary = new_salary;
                }
                save_employees(emp, count);
                printf("\n  [OK] All information updated!\n");
                pause_screen();
                break;
            case 0:
                break;
            default:
                printf("\n  [!] Wrong choice. Try again.\n");
                pause_screen();
                break;
        }
    }
}
void update_my_profile(EMP *emp, int count, int index)
{
    EMP *p = emp + index;
    int choice = -1;
    int c;

    while (choice != 0)
    {
        clear_screen();
        printf("\n  +========================================+\n");
        printf("  |         UPDATE MY INFORMATION          |\n");
        printf("  +========================================+\n");
        printf("  ID   : %d\n", p->id);
        printf("  Name : %s\n", p->name);
        printf("  ------------------------------------------\n");
        printf("  [1] Full Name\n");
        printf("  [2] Department\n");
        printf("  [3] Designation\n");
        printf("  [4] Phone Number\n");
        printf("  [5] District\n");
        printf("  [6] NID Number\n");
        printf("  [7] Father's Name\n");
        printf("  [8] Mother's Name\n");
        printf("  [9] Previous Company\n");
        printf("  [0] Done / Back\n");
        printf("  ------------------------------------------\n");
        printf("  What do you want to update? ");

        if (scanf("%d", &choice) != 1)
        {
            choice = -1;
            while ((c = getchar()) != '\n' && c != EOF)
            {
            }
        }

        switch (choice)
        {
            case 1:
                printf("\n  Current Name : %s\n", p->name);
                printf("  New Name     : ");
                scanf(" %39[^\n]", p->name);
                save_employees(emp, count);
                printf("\n  [OK] Name updated!\n");
                pause_screen();
                break;
            case 2:
                printf("\n  Current Department : %s\n", p->dept);
                printf("  New Department     : ");
                scanf(" %29[^\n]", p->dept);
                save_employees(emp, count);
                printf("\n  [OK] Department updated!\n");
                pause_screen();
                break;
            case 3:
                printf("\n  Current Designation : %s\n", p->desg);
                printf("  New Designation     : ");
                scanf(" %29[^\n]", p->desg);
                save_employees(emp, count);
                printf("\n  [OK] Designation updated!\n");
                pause_screen();
                break;
            case 4:
                printf("\n  Current Phone : %s\n", p->phone);
                printf("  New Phone     : ");
                scanf(" %19[^\n]", p->phone);
                save_employees(emp, count);
                printf("\n  [OK] Phone number updated!\n");
                pause_screen();
                break;
            case 5:
                printf("\n  Current District : %s\n", p->district);
                printf("  New District     : ");
                scanf(" %29[^\n]", p->district);
                save_employees(emp, count);
                printf("\n  [OK] District updated!\n");
                pause_screen();
                break;
            case 6:
                printf("\n  Current NID : %s\n", p->nid);
                printf("  New NID     : ");
                scanf(" %24[^\n]", p->nid);
                save_employees(emp, count);
                printf("\n  [OK] NID updated!\n");
                pause_screen();
                break;
            case 7:
                printf("\n  Current Father's Name : %s\n", p->father_name);
                printf("  New Father's Name     : ");
                scanf(" %39[^\n]", p->father_name);
                save_employees(emp, count);
                printf("\n  [OK] Father's name updated!\n");
                pause_screen();
                break;
            case 8:
                printf("\n  Current Mother's Name : %s\n", p->mother_name);
                printf("  New Mother's Name     : ");
                scanf(" %39[^\n]", p->mother_name);
                save_employees(emp, count);
                printf("\n  [OK] Mother's name updated!\n");
                pause_screen();
                break;
            case 9:
                printf("\n  Current Previous Company : %s\n", p->prev_company);
                printf("  New Previous Company     : ");
                scanf(" %39[^\n]", p->prev_company);
                save_employees(emp, count);
                printf("\n  [OK] Previous company updated!\n");
                pause_screen();
                break;
            case 0:
                break;
            default:
                printf("\n  [!] Wrong choice. Try again.\n");
                pause_screen();
                break;
        }
    }
}

void delete_employee(EMP *emp, int *count, int *used_id)
{
    int id;
    int pos;
    int i;

    printf("\n  Enter Employee ID to delete: ");
    scanf("%d", &id);

    pos = find_employee(emp, *count, id);
    if (pos == -1)
    {
        printf("\n  [!] Employee not found.\n");
        return;
    }

    if (id >= 1 && id < 10000)
    {
        used_id[id] = 0;
    }

    for (i = pos; i < (*count) - 1; i++)
    {
        *(emp + i) = *(emp + i + 1);
    }

    (*count)--;
    save_employees(emp, *count);
    printf("\n  [OK] Employee deleted!\n");
}

void mark_attendance(EMP *emp, int count)
{
    EMP *p;
    int id;
    int pos;
    int choice;

    printf("\n  Enter Employee ID: ");
    scanf("%d", &id);

    pos = find_employee(emp, count, id);
    if (pos == -1)
    {
        printf("\n  [!] Employee not found.\n");
        return;
    }

    p = emp + pos;
    printf("  Employee: %s (Present: %d, Absent: %d)\n", p->name, p->present, p->absent);
    printf("  Today is:  1 = Present   2 = Absent : ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        if (p->present < 30)
        {
            p->present++;
        }
        save_employees(emp, count);
        printf("\n  [OK] Marked Present. Total Present: %d\n", p->present);
    }
    else if (choice == 2)
    {
        if (p->absent < 30)
        {
            p->absent++;
        }
        save_employees(emp, count);
        printf("\n  [OK] Marked Absent. Total Absent: %d\n", p->absent);
    }
    else
    {
        printf("\n  [!] Wrong choice.\n");
    }
}

void salary_slip(EMP *emp, int count, int index)
{
    EMP *p;
    int id;
    int pos;
    int c;
    float per_day;
    float deduction;
    float net;

    if (index == -1)
    {
        printf("\n  Enter Employee ID: ");
        if (scanf("%d", &id) != 1)
        {
            while ((c = getchar()) != '\n' && c != EOF)
            {
            }
            printf("\n  [!] Invalid ID. Please enter a number.\n");
            return;
        }
        pos = find_employee(emp, count, id);
        if (pos == -1)
        {
            printf("\n  [!] Employee not found.\n");
            return;
        }
    }
    else
    {
        pos = index;
    }

    p = emp + pos;

    per_day   = p->salary / 30.0f;
    deduction = per_day * p->absent;
    net       = p->salary - deduction;

    printf("\n  +========================================+\n");
    printf("  |              SALARY SLIP               |\n");
    printf("  +========================================+\n");
    printf("  ID           : %d\n", p->id);
    printf("  Name         : %s\n", p->name);
    printf("  Department   : %s\n", p->dept);
    printf("  Designation  : %s\n", p->desg);
    printf("  ------------------------------------------\n");
    printf("  Basic Salary : %.2f\n", p->salary);
    printf("  Present Days : %d\n", p->present);
    printf("  Absent Days  : %d\n", p->absent);
    printf("  Deduction    : %.2f\n", deduction);
    printf("  ------------------------------------------\n");
    printf("  NET SALARY   : %.2f\n", net);
    printf("  +========================================+\n");

    if (p->salary <= 0)
    {
        printf("\n  [!] Salary is 0.00. Set Basic Salary from Admin Panel -> [4] Update Employee -> [7].\n");
    }
}
void give_raise(EMP *emp, int count)
{
    EMP *p;
    int id;
    int pos;
    int c;
    float percent;
    float base;

    printf("\n  Enter Employee ID: ");
    if (scanf("%d", &id) != 1)
    {
        while ((c = getchar()) != '\n' && c != EOF)
        {
        }
        printf("\n  [!] Invalid ID. Please enter a number.\n");
        return;
    }

    pos = find_employee(emp, count, id);
    if (pos == -1)
    {
        printf("\n  [!] Employee not found.\n");
        return;
    }

    p = emp + pos;

    if (p->salary <= 0)
    {
        printf("\n  [!] Current salary of %s is 0.00.\n", p->name);
        printf("  Enter starting Basic Salary (numbers only, e.g. 45000): ");
        if (scanf("%f", &base) != 1 || base <= 0)
        {
            while ((c = getchar()) != '\n' && c != EOF)
            {
            }
            printf("\n  [!] Invalid salary.\n");
            return;
        }
        while ((c = getchar()) != '\n' && c != EOF)
        {
        }
        p->salary = base;
        save_employees(emp, count);
        printf("\n  [OK] Starting salary set to %.2f!\n", p->salary);
        return;
    }

    printf("  Old salary of %s: %.2f\n", p->name, p->salary);
    printf("  Raise in percent (example 10): ");
    if (scanf("%f", &percent) != 1 || percent <= 0)
    {
        while ((c = getchar()) != '\n' && c != EOF)
        {
        }
        printf("\n  [!] Invalid percentage.\n");
        return;
    }
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }

    p->salary = p->salary + (p->salary * percent / 100.0f);

    save_employees(emp, count);
    printf("\n  [OK] New salary: %.2f\n", p->salary);
}

void sort_by_salary(EMP *emp, int count)
{
    EMP temp;
    int i;
    int j;

    if (count == 0)
    {
        printf("\n  [!] No employees yet.\n");
        return;
    }

    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - 1 - i; j++)
        {
            if ((emp + j)->salary < (emp + j + 1)->salary)
            {
                temp = *(emp + j);
                *(emp + j) = *(emp + j + 1);
                *(emp + j + 1) = temp;
            }
        }
    }

    save_employees(emp, count);
    printf("\n  [OK] Sorted by salary (highest first).\n");
    show_all_employees(emp, count);
}

void department_report(EMP *emp, int count)
{
    EMP *p;
    char dept[30];
    int i;
    int number = 0;
    float total = 0;

    printf("\n  Enter department name: ");
    scanf(" %29[^\n]", dept);

    printf("\n  --------------------------------------------------------\n");
    for (i = 0; i < count; i++)
    {
        p = emp + i;
        if (strcmp(p->dept, dept) == 0)
        {
            printf("  ID: %d  |  Name: %s\n", p->id, p->name);
            printf("  Designation: %s  |  Salary: %.2f\n", p->desg, p->salary);
            printf("  --------------------------------------------------------\n");
            number++;
            total = total + p->salary;
        }
    }

    if (number == 0)
    {
        printf("  [!] No employee in this department.\n");
        return;
    }

    printf("\n  Employees in %s : %d\n", dept, number);
    printf("  Total salary      : %.2f\n", total);
}

void salary_report(EMP *emp, int count)
{
    EMP *p;
    int i;
    float total = 0;
    float highest;
    float lowest;

    if (count == 0)
    {
        printf("\n  [!] No employees yet.\n");
        return;
    }

    highest = emp->salary;
    lowest  = emp->salary;

    for (i = 0; i < count; i++)
    {
        p = emp + i;
        total = total + p->salary;

        if (p->salary > highest)
        {
            highest = p->salary;
        }
        if (p->salary < lowest)
        {
            lowest = p->salary;
        }
    }

    printf("\n  +========================================+\n");
    printf("  |             SALARY REPORT              |\n");
    printf("  +========================================+\n");
    printf("  Total employees : %d\n", count);
    printf("  Total salary    : %.2f\n", total);
    printf("  Average salary  : %.2f\n", total / count);
    printf("  Highest salary  : %.2f\n", highest);
    printf("  Lowest salary   : %.2f\n", lowest);
    printf("  +========================================+\n");
}

void new_month(EMP *emp, int count)
{
    EMP *p;
    int i;
    int choice;

    printf("\n  Reset present and absent days of everyone to 0?  1 = Yes   0 = No : ");
    scanf("%d", &choice);

    if (choice != 1)
    {
        printf("\n  Cancelled.\n");
        return;
    }

    for (i = 0; i < count; i++)
    {
        p = emp + i;
        p->present = 0;
        p->absent  = 0;
    }

    save_employees(emp, count);
    printf("\n  [OK] New month started.\n");
}

void view_my_profile(EMP *emp, int index)
{
    EMP *p = emp + index;

    printf("\n  +========================================+\n");
    printf("  |            EMPLOYEE PROFILE            |\n");
    printf("  +========================================+\n");
    printf("  Employee ID      : %d\n", p->id);
    printf("  Full Name        : %s\n", p->name);
    printf("  Department       : %s\n", p->dept);
    printf("  Designation      : %s\n", p->desg);
    printf("  Phone Number     : %s\n", p->phone);
    printf("  District         : %s\n", p->district);
    printf("  NID Number       : %s\n", p->nid);
    printf("  Father's Name    : %s\n", p->father_name);
    printf("  Mother's Name    : %s\n", p->mother_name);
    printf("  Previous Company : %s\n", p->prev_company);
    printf("  ------------------------------------------\n");
    printf("  Basic Salary     : %.2f\n", p->salary);
    printf("  Present Days     : %d\n", p->present);
    printf("  Absent Days      : %d\n", p->absent);
    printf("  +========================================+\n");
}

void change_my_password(EMP *emp, int count, int index)
{
    EMP *p = emp + index;
    char old_pass[30];

    printf("\n  Enter Current Password : ");
    hide_password(old_pass);

    if (strcmp(old_pass, p->password) != 0)
    {
        printf("\n  [!] Wrong password.\n");
        return;
    }

    printf("  Enter New Password     : ");
    hide_password(p->password);

    save_employees(emp, count);
    printf("\n  [OK] Password updated!\n");
}
