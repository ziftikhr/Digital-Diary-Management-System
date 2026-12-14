#pragma once

#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include<conio.h>
#include<dir.h>
#include<dirent.h>
#include<process.h>

typedef struct Address
{
    char house [50];
    char road [50];
    char city [50];
    char country [50];
}Address;

typedef struct Personal_Info
{
    char name[50];
    char phone[20];
    char mail[50];
    char dob[15];
    Address home;
}P_info;

typedef struct balance
{
    double income;
    double expend;
    double saving; 
}balance;

void start();
void signup();
void login();
int logout();
void menu();
void account();
void personal();
void add_dates();
void edit_personal();
void edit_pass();
void journal_entry(char *year, char *day);
void journal_remove(char *year, char *day);
void journal_search();
void journal_search_key();
void journal_search_time();
void print_linewise(FILE *fp);
void delete_line_i_f(FILE *src, FILE *dlt, int line_i, int line_f);
void write_ac(char* f_name, balance b_write);
balance read_ac(char* f_name);
balance sum_ac(balance a, balance b);
void update(char* c_path, char* n_path);
balance update_ins(char* f_name, balance up);
void search(char *str, char *file_name, char *year);
void schedule();
void copy_f(FILE *rpc, FILE *src);
void add_schedule(int init, int final, char* b_path);
void remove_schedule(int init, int final, char* b_path);
void exits();
void achievements();
void add_achievement();
void remove_achievement();
void t_print_linewise(FILE *fp);
void t_delete_line_i_f(FILE *src, FILE *rpc, FILE *dlt, int line_i, int line_f);
void mark_done();
void tasks();
void task_add(char *f_name);
void savings();
void add_accounts();
balance acc_entry(char* f_name);
void see_accounts();