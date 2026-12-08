#include "emp.h"

int admin_menu(EMP *emp, int *count, int *used_id, char *admin_pass, char *recovery)
{
    int choice = -1;
    int c;

    while (1)
    {
        clear_screen();
        printf("\n");
        printf("  +===========================================================+\n");
        printf("  |                 ADMIN PANEL  (Total: %-3d)                 |\n", *count);
        printf("  +=============================+=============================+\n");
        printf("  |  [1]  Show All Employees    |  [8]  Give Salary Raise     |\n");
        printf("  |  [2]  Search by ID          |  [9]  Sort by Salary        |\n");
        printf("  |  [3]  Search by Name        |  [10] Department Report     |\n");
        printf("  |  [4]  Update Employee       |  [11] Salary Report         |\n");
        printf("  |  [5]  Delete Employee       |  [12] New Month (Reset)     |\n");
        printf("  |  [6]  Mark Attendance       |  [13] Change Admin Password |\n");
        printf("  |  [7]  Salary Slip           |                             |\n");
        printf("  +-----------------------------+-----------------------------+\n");
        printf("  |  [14] Switch to Employee Login                            |\n");
        printf("  |  [15] Switch to Employee Sign Up                          |\n");
        printf("  |  [0]  Logout (Main Menu)                                  |\n");
        printf("  +===========================================================+\n");
        printf("  Enter your choice: ");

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
                show_all_employees(emp, *count);
                pause_screen();
                break;
            case 2:
                search_by_id(emp, *count);
                pause_screen();
                break;
            case 3:
                search_by_name(emp, *count);
                pause_screen();
                break;
            case 4:
                update_employee(emp, *count);
                break;
            case 5:
                delete_employee(emp, count, used_id);
                pause_screen();
                break;
            case 6:
                mark_attendance(emp, *count);
                pause_screen();
                break;
            case 7:
                salary_slip(emp, *count, -1);
                pause_screen();
                break;
            case 8:
                give_raise(emp, *count);
                pause_screen();
                break;
            case 9:
                sort_by_salary(emp, *count);
                pause_screen();
                break;
            case 10:
                department_report(emp, *count);
                pause_screen();
                break;
            case 11:
                salary_report(emp, *count);
                pause_screen();
                break;
            case 12:
                new_month(emp, *count);
                pause_screen();
                break;
            case 13:
                change_admin_password(admin_pass, recovery);
                pause_screen();
                break;
            case 14:
                return 2;
            case 15:
                return 3;
            case 0:
                return 0;
            default:
                printf("\n  [!] Wrong choice. Try again.\n");
                pause_screen();
                break;
        }
    }
}

int employee_menu(EMP *emp, int count, int index)
{
    int choice = -1;
    int c;
    EMP *p = emp + index;

    while (1)
    {
        clear_screen();
        printf("\n");
        printf("  +===========================================+\n");
        printf("  |              EMPLOYEE PANEL               |\n");
        printf("  +===========================================+\n");
        printf("  Logged in: %s (ID: %d)\n", p->name, p->id);
        printf("  +-------------------------------------------+\n");
        printf("  |  [1] View My Profile                      |\n");
        printf("  |  [2] Update My Information                |\n");
        printf("  |  [3] View My Salary Slip                  |\n");
        printf("  |  [4] Change My Password                   |\n");
        printf("  +-------------------------------------------+\n");
        printf("  |  [5] Switch to Admin Login                |\n");
        printf("  |  [6] Switch Employee Account              |\n");
        printf("  |  [0] Logout (Main Menu)                   |\n");
        printf("  +===========================================+\n");
        printf("  Enter your choice: ");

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
                view_my_profile(emp, index);
                pause_screen();
                break;
            case 2:
                update_my_profile(emp, count, index);
                break;
            case 3:
                salary_slip(emp, count, index);
                pause_screen();
                break;
            case 4:
                change_my_password(emp, count, index);
                pause_screen();
                break;
            case 5:
                return 1;
            case 6:
                return 2;
            case 0:
                return 0;
            default:
                printf("\n  [!] Wrong choice. Try again.\n");
                pause_screen();
                break;
        }
    }
}

int main()
{
    EMP emp[100];
    int used_id[10000] = {0};
    int count = 0;
    char admin_pass[30];
    char recovery[30];
    int admin_ready;

    int next_action = 0;
    int role;
    int emp_index;
    int c;

    admin_ready = load_admin(admin_pass, recovery);
    load_employees(emp, &count, used_id);

    while (next_action != 4)
    {
        if (next_action == 0)
        {
            clear_screen();
            printf("\n");
            printf("  +===========================================+\n");
            printf("  |        EMPLOYEE MANAGEMENT SYSTEM         |\n");
            printf("  +===========================================+\n");
            printf("  |  Registered Employees: %-3d                |\n", count);
            printf("  +-------------------------------------------+\n");
            printf("  |  [1] Admin Login                          |\n");
            printf("  |  [2] Employee Login                       |\n");
            printf("  |  [3] Employee Sign Up                     |\n");
            printf("  |  [0] Exit                                 |\n");
            printf("  +===========================================+\n");
            printf("  Enter your choice: ");

            if (scanf("%d", &role) != 1)
            {
                role = -1;
                while ((c = getchar()) != '\n' && c != EOF)
                {
                }
            }

            switch (role)
            {
                case 1:
                    next_action = 1;
                    break;
                case 2:
                    next_action = 2;
                    break;
                case 3:
                    next_action = 3;
                    break;
                case 0:
                    next_action = 4;
                    printf("\n  Goodbye!\n");
                    break;
                default:
                    printf("\n  [!] Wrong choice. Try again.\n");
                    pause_screen();
                    break;
            }
        }
        else if (next_action == 1)
        {
            if (admin_ready == 0)
            {
                setup_admin(admin_pass, recovery);
                admin_ready = 1;
                next_action = admin_menu(emp, &count, used_id, admin_pass, recovery);
            }
            else if (admin_login(admin_pass, recovery) == 1)
            {
                next_action = admin_menu(emp, &count, used_id, admin_pass, recovery);
            }
            else
            {
                next_action = 0;
            }
        }
        else if (next_action == 2)
        {
            emp_index = employee_login(emp, count);
            if (emp_index != -1)
            {
                next_action = employee_menu(emp, count, emp_index);
            }
            else
            {
                next_action = 0;
            }
        }
        else if (next_action == 3)
        {
            if (employee_signup(emp, &count, used_id) == 1)
            {
                next_action = 2;
            }
            else
            {
                next_action = 0;
            }
        }
    }

    return 0;
}
