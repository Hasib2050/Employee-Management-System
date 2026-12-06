#ifndef EMP_H
#define EMP_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>

typedef struct Employee
{
    int   id;
    char  password[30];
    char  name[40];
    char  dept[30];
    char  desg[30];
    char  phone[20];
    char  district[30];
    char  nid[25];
    char  father_name[40];
    char  mother_name[40];
    char  prev_company[40];
    float salary;
    int   present;
    int   absent;
} EMP;

void clear_screen();
void pause_screen();
void hide_password(char *pass);

int  load_admin(char *admin_pass, char *recovery);
void setup_admin(char *admin_pass, char *recovery);
void save_admin(char *admin_pass, char *recovery);
int  admin_login(char *admin_pass, char *recovery);
void change_admin_password(char *admin_pass, char *recovery);

int  employee_signup(EMP *emp, int *count, int *used_id);
int  employee_login(EMP *emp, int count);

void load_employees(EMP *emp, int *count, int *used_id);
void save_employees(EMP *emp, int count);
int  find_employee(EMP *emp, int count, int id);

void show_all_employees(EMP *emp, int count);
void search_by_id(EMP *emp, int count);
void search_by_name(EMP *emp, int count);
void update_employee(EMP *emp, int count);
void delete_employee(EMP *emp, int *count, int *used_id);
void mark_attendance(EMP *emp, int count);
void salary_slip(EMP *emp, int count, int index);
void give_raise(EMP *emp, int count);
void sort_by_salary(EMP *emp, int count);
void department_report(EMP *emp, int count);
void salary_report(EMP *emp, int count);
void new_month(EMP *emp, int count);

void view_my_profile(EMP *emp, int index);
void update_my_profile(EMP *emp, int count, int index);
void change_my_password(EMP *emp, int count, int index);

#endif
