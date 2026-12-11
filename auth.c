#include "emp.h"

void clear_screen()
{
    system("cls");
}

void pause_screen()
{
    printf("\n  Press any key to continue...");
    getch();
}

void hide_password(char *pass)
{
    int i = 0;
    char ch;

    while (1)
    {
        ch = getch();

        if (ch == 13 || ch == 10)
        {
            if (i > 0)
            {
                pass[i] = '\0';
                printf("\n");
                break;
            }
        }
        else if (ch == 8)
        {
            if (i > 0)
            {
                i--;
                printf("\b \b");
            }
        }
        else if (ch != '|' && i < 29)
        {
            pass[i] = ch;
            i++;
            printf("*");
        }
    }
}

void save_admin(char *admin_pass, char *recovery)
{
    FILE *fp;

    fp = fopen("admin.txt", "w");
    if (fp == NULL)
    {
        printf("\n  [!] Cannot open admin.txt\n");
        return;
    }

    fprintf(fp, "%s|%s\n", admin_pass, recovery);
    fclose(fp);
}

int load_admin(char *admin_pass, char *recovery)
{
    FILE *fp;

    fp = fopen("admin.txt", "r");
    if (fp == NULL)
    {
        return 0;
    }

    if (fscanf(fp, "%29[^|]|%29[^\n]", admin_pass, recovery) == 2)
    {
        fclose(fp);
        return 1;
    }

    fclose(fp);
    return 0;
}

void setup_admin(char *admin_pass, char *recovery)
{
    clear_screen();
    printf("\n  +======================================+\n");
    printf("  |        FIRST TIME ADMIN SETUP        |\n");
    printf("  +======================================+\n\n");

    printf("  Create Admin Password  : ");
    hide_password(admin_pass);

    printf("  Create Backup Password : ");
    hide_password(recovery);

    save_admin(admin_pass, recovery);
    printf("\n  [OK] Admin account created and saved!\n");
    pause_screen();
}

int admin_login(char *admin_pass, char *recovery)
{
    char typed[30];
    char rec_typed[30];
    int tries;
    int choice = 0;
    int c;
    clear_screen();
    printf("\n  +======================================+\n");
    printf("  |             ADMIN LOGIN              |\n");
    printf("  +======================================+\n\n");

    for (tries = 1; tries <= 3; tries++)
    {
        printf("  Enter Admin Password (try %d of 3): ", tries);
        hide_password(typed);

        if (strcmp(typed, admin_pass) == 0)
        {
            printf("\n  [OK] Admin login successful!\n");
            pause_screen();
            return 1;
        }
        printf("  [!] Wrong password.\n\n");
    }

    printf("  3 attempts failed!\n");
    printf("  Forgot password?  1 = Reset   0 = Back : ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        printf("\n  Enter Backup Password : ");
        hide_password(rec_typed);

        if (strcmp(rec_typed, recovery) == 0)
        {
            printf("  Enter New Password    : ");
            hide_password(admin_pass);
            save_admin(admin_pass, recovery);
            printf("\n  [OK] Password reset done!\n");
            pause_screen();
            return 1;
        }
        else
        {
            printf("\n  [!] Wrong backup password.\n");
        }
    }

    pause_screen();
    return 0;
}

void change_admin_password(char *admin_pass, char *recovery)
{
    char old_pass[30];

    printf("\n  Enter Current Password : ");
    hide_password(old_pass);

    if (strcmp(old_pass, admin_pass) != 0)
    {
        printf("\n  [!] Wrong password.\n");
        return;
    }

    printf("  Enter New Password     : ");
    hide_password(admin_pass);
    save_admin(admin_pass, recovery);

    printf("\n  [OK] Admin password changed!\n");
}

int employee_signup(EMP *emp, int *count, int *used_id)
{
    EMP *p;
    int id;
    int choice;
    int c;

    clear_screen();
    printf("\n  +======================================+\n");
    printf("  |           EMPLOYEE SIGN UP           |\n");
    printf("  +======================================+\n\n");

    if (*count == 100)
    {
        printf("  [!] Sorry, the employee list is full.\n");
        pause_screen();
        return 0;
    }

    printf("  Choose Employee ID (1 - 9999) : ");
    if (scanf("%d", &id) != 1 || id < 1 || id >= 10000)
    {
        while ((c = getchar()) != '\n' && c != EOF)
        {
        }
        printf("\n  [!] Invalid ID. Please enter a number between 1 and 9999.\n");
        pause_screen();
        return 0;
    }

    if (used_id[id] == 1)
    {
        printf("\n  [!] Employee ID %d already exists! Duplicate ID is not allowed.\n", id);
        pause_screen();
        return 0;
    }

    p = emp + (*count);
    p->id = id;

    printf("  Create Password               : ");
    hide_password(p->password);

    printf("  Enter Full Name               : ");
    scanf(" %39[^\n]", p->name);

    printf("  Enter Department              : ");
    scanf(" %29[^\n]", p->dept);

    printf("  Enter Designation             : ");
    scanf(" %29[^\n]", p->desg);

    printf("  Enter Phone Number            : ");
    scanf(" %19[^\n]", p->phone);

    printf("  Enter District                : ");
    scanf(" %29[^\n]", p->district);

    printf("  Enter NID Number              : ");
    scanf(" %24[^\n]", p->nid);

    printf("\n  --- Security Questions (For Password Recovery) ---\n");
    printf("  Enter Father's Name           : ");
    scanf(" %39[^\n]", p->father_name);

    printf("  Enter Mother's Name           : ");
    scanf(" %39[^\n]", p->mother_name);

    printf("  Previous Company (or None)    : ");
    scanf(" %39[^\n]", p->prev_company);

    p->salary  = 0;
    p->present = 0;
    p->absent  = 0;

    used_id[id] = 1;
    (*count)++;
    save_employees(emp, *count);

    printf("\n  [OK] Sign up successful! Welcome, %s!\n", p->name);
    printf("\n  Login now?  1 = Yes   0 = Main Menu : ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        return 1;
    }
    return 0;
}

int employee_login(EMP *emp, int count)
{
    int id;
    int index;
    int tries;
    int choice;
    char typed_pass[30];
    char f_name[40];
    char m_name[40];
    char prev_comp[40];
    EMP *p;

    clear_screen();
    printf("\n  +======================================+\n");
    printf("  |            EMPLOYEE LOGIN            |\n");
    printf("  +======================================+\n\n");

    if (count == 0)
    {
        printf("  [!] No employees registered yet. Please sign up first.\n");
        pause_screen();
        return -1;
    }

    printf("  Enter Employee ID : ");
    scanf("%d", &id);

    index = find_employee(emp, count, id);
    if (index == -1)
    {
        printf("\n  [!] Employee ID not found.\n");
        pause_screen();
        return -1;
    }

    p = emp + index;

    for (tries = 1; tries <= 3; tries++)
    {
        printf("  Enter Password (try %d of 3): ", tries);
        hide_password(typed_pass);

        if (strcmp(typed_pass, p->password) == 0)
        {
            printf("\n  [OK] Welcome back, %s!\n", p->name);
            pause_screen();
            return index;
        }
        printf("  [!] Wrong password.\n\n");
    }

    printf("  3 attempts failed!\n");
    printf("  Forgot password?  1 = Recover Password   0 = Back : ");
    scanf("%d", &choice);

    if (choice == 1)
    {
        printf("\n  --- Verify Your Identity ---\n");
        printf("  Enter Father's Name        : ");
        scanf(" %39[^\n]", f_name);

        printf("  Enter Mother's Name        : ");
        scanf(" %39[^\n]", m_name);

        printf("  Enter Previous Company     : ");
        scanf(" %39[^\n]", prev_comp);

        if (strcmp(f_name, p->father_name) == 0 &&
            strcmp(m_name, p->mother_name) == 0 &&
            strcmp(prev_comp, p->prev_company) == 0)
        {
            printf("\n  [OK] Identity verified!\n");
            printf("  Enter New Password         : ");
            hide_password(p->password);
            save_employees(emp, count);
            printf("\n  [OK] Password reset successful! Logging you in...\n");
            pause_screen();
            return index;
        }
        else
        {
            printf("\n  [!] Information did not match. Recovery failed.\n");
        }
    }

    pause_screen();
    return -1;
}
