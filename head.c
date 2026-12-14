#include"head.h"

char uname[50], pass[50], path[100], buf[200], file_path[200], today[10], cyear[5], s_path[100], buf_day[10];

void start()
{
    mkdir("C:\\DMS");
    int t = 1;
    while (t)
    {
        
        fflush(stdin);
        system("cls");
        strcpy(path, "C:\\DMS\\");
        time_t raw;
        time(&raw);
        struct tm* info = localtime(&raw);
        strftime(today, 10, "%m %d", info);
        strftime(cyear, 5, "%Y", info);
        printf("\n\n"
            "\t\t\t *************************************\n"
            "\t\t\t :::Digital Diary Management System:::\n"
            "\t\t\t *************************************\n"
            "\n\n"
            "\t\t\t\t [1]  LOGIN\n"
            "\t\t\t\t [2]  Create Account\n"
            "\t\t\t\t [3]  Exit\n"
            "\n\n");
        int choice;
        printf("\t\t\t Enter choice : ");      scanf("%d", &choice);
        switch(choice)
        {
        case    1:
            {
                login();
                break;
            }
        case    2:
            {
                signup();
                break;
            }
        case    3:
            {
                t = 0;
                exits();
                break;
            }
        default :
            {
                printf("\n\t Wrong input, please try again!\n\n");
                system("pause");
                system("cls");
                // start();
            }
        }
    }
    
}

void signup()
{
    fflush(stdin);
    system("cls");
    int choice;
    printf(
        "\n\n"
        "\t\t\t ::::: SIGNUP PORTAL :::::\n"
        "\n\n"
    );
    printf("\t\t\t Username : ");   gets(uname);
    printf("\t\t\t Password : ");   gets(pass);
    strcpy(file_path, path);
    strcat(file_path, uname);
    int check = mkdir(file_path);
    if(check)
    {
        printf(
            "\t\t\tSorry This username is already taken .\n"
            "\t\t\t [1] Try again.\n"
            "\t\t\t [Press any key] Return home\n"
        );
        fflush(stdin);
        printf("Enter choice : "); scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            signup();
            break;
        
        default:
            return;
        }
    }
    else
    {
        strcat(path, uname);
        strcat(path, "\\");
        strcpy(buf, path);
        strcat(buf, "Personal_Info");
        int response = mkdir(buf);
        
        strcpy(buf, path);
        strcat(buf, "Journals");
        mkdir(buf);
        strcpy(buf, path);
        strcat(buf, "Savings");
        mkdir(buf);
        strcpy(buf, path);
        strcat(buf, "Savings\\grand.txt");
        balance intit = {
            .income = 0,
            .expend = 0,
            .saving = 0
        };
        write_ac(buf, intit);

        mkdir(buf);
        strcpy(buf, path);
        strcat(buf, "Schedule");
        mkdir(buf);
        strcpy(buf, path);
        strcat(buf, "Achievements");
        mkdir(buf);
        strcpy(buf, path);
        strcat(buf, "Dates");
        mkdir(buf);
        strcpy(buf, path);
        strcat(buf, "Dates\\Repeat");
        mkdir(buf);
        strcpy(buf, path);
        strcat(buf, "Dates\\Non Repeat");
        mkdir(buf);
        strcpy(buf, path);
        strcat(buf, "Tasks");
        mkdir(buf);

        if(!response)
        {
            printf("\t\t\t Success!!\n");
            
            strcpy(file_path, path);
            strcat(file_path, "Personal_Info\\pass.txt");
            
            FILE* fp = fopen(file_path, "w");
            fprintf(fp, "%s\n", pass);
            fclose(fp);
            
            system("pause");
            personal();
            system("cls");
            printf(
                "\t\t Signup process complete Redirecting to Home page\n"
                "\t\t Your Username : %s\n"
                "\t\t Your Password : %s\n", uname, pass
            );
            system("pause");
        }
        else
        {
            printf("Failed!");
            system("pause");
        }
    }
}

void personal()
{
    fflush(stdin);
    system("cls");
    printf("\t\t\t::::Personal Information::::\n");
    P_info user;
    printf("\t\t Name : ");         gets(user.name);
    printf("\n");
    printf("\t\t Phone : ");        gets(user.phone);
    printf("\n");
    printf("\t\t Email : ");        gets(user.mail);
    printf("\n");
    printf("\t\t Date of Birth [DD MM YYYY] : ");        gets(user.dob);
    printf("\n");
    printf(
        "\t\t Address \n"
        "\t\t\t House : ");         gets(user.home.house);
    printf("\n");
    printf("\t\t\t Road : ");       gets(user.home.road);
    printf("\n");
    printf("\t\t\t City : ");       gets(user.home.city);
    printf("\n");
    printf("\t\t\t Country : ");    gets(user.home.country);
    printf("\n");
    strcpy(file_path, path);
    strcat(file_path, "Personal_Info\\p_i.txt");
    FILE* fp = fopen(file_path, "w");
    fprintf(fp, "Name : %s\n", user.name);
    fprintf(fp, "Phone : %s\n", user.phone);
    fprintf(fp, "Email : %s\n", user.mail);
    fprintf(fp, "DOB : %s\n", user.dob);
    fprintf(fp, "Home_house : %s\n", user.home.house);
    fprintf(fp, "Home_road : %s\n", user.home.road);
    fprintf(fp, "Home_city : %s\n", user.home.city);
    fprintf(fp, "Home_country : %s\n", user.home.country);
    fclose(fp);
    strcpy(buf, "1");
    
    buf[0] = user.dob[3];
    buf[1] = user.dob[4];
    buf[2] = user.dob[2];
    buf[3] = user.dob[0];
    buf[4] = user.dob[1];
    buf[5] = '\0';
    
    strcpy(file_path, path);
    strcat(file_path, "Dates\\Repeat\\");
    strcat(file_path, buf);
    strcat(file_path, ".txt");
    fp = fopen(file_path, "w");
    fprintf(fp, "It's your Birthday...HAPPY BIRTHDAY...\n");
    fclose(fp);
}

void add_dates()
{
    fflush(stdin);
    system("cls");
    strcpy(file_path, path);
    strcat(file_path, "Dates\\");
    printf(
        "\t\t\t::::Add dates to be notified::::\n"
        "\t\t\t [1] Repeat\n"
        "\t\t\t [2] Non repeat\n"
    );
    int choice;
    printf("\t\t\t Enter choice : ");      scanf("%d", &choice);
    switch(choice)
    {
    case    1:
        {
            strcat(file_path, "Repeat\\");
            break;
        }
    case    2:
        {
            strcat(file_path, "Non Repeat\\");
            break;
        }
    default :
        {
            printf("\n\t Wrong input, Redirecting to main menu!\n\n");
            system("pause");
            system("cls");
            return;
        }
    }
    fflush(stdin);
    char date[10];
    printf("\t\t\t Enter Date [MM DD]: ");      gets(date);
    strcat(file_path, date);
    strcat(file_path, ".txt");
    FILE *fp = fopen(file_path, "a");
    char ch;
    printf("\n\nEnter Message\n\n");
    fflush(stdin);
    while((ch = getchar()) != EOF)
    {
        putc(ch, fp);
    }
    fprintf(fp, "\n");
    fclose(fp);
    printf("\n Done here..\n");
    system("pause");

}

void edit_personal()
{
    fflush(stdin);
    system("cls");
    strcpy(file_path, path);
    strcat(file_path, "Personal_Info\\p_i.txt");
    FILE* fp = fopen(file_path, "r+");
    printf("\t\t\t Your Personal Details\n");
    if(fp)
        {
            char b;
            b = fgetc(fp);
            while (b != EOF)
            {
                printf("%c", b);
                b = fgetc(fp);
            }
        }
    fseek(fp, 0, SEEK_SET);
    printf(
        "\n\n"
        "\t\t\t ____Edit Personal Details____\n"
        "\t\t\t [1] Name\n"
        "\t\t\t [2] Phone\n"
        "\t\t\t [3] Email\n"
        "\t\t\t [4] Address\n"
        "\t\t\t [5] Back\n"
        "\n\n"
    );
    P_info user;
    fscanf(fp, "Name : %[^\n]\n", user.name);
    fscanf(fp, "Phone : %[^\n]\n", user.phone);
    fscanf(fp, "Email : %[^\n]\n", user.mail);
    fscanf(fp, "DOB : %[^\n]\n", user.dob);
    fscanf(fp, "Home_house : %[^\n]\n", user.home.house);
    fscanf(fp, "Home_road : %[^\n]\n", user.home.road);
    fscanf(fp, "Home_city : %[^\n]\n", user.home.city);
    fscanf(fp, "Home_country : %[^\n]\n", user.home.country);

    int choice;
	printf("\t\t Enter choice : ");              scanf("%d",&choice);
    switch (choice)
    {
    case 1:
    {
        fflush(stdin);
        printf("\t\t Name : ");         gets(user.name);
        break;
    }
    case 2:
    {
        fflush(stdin);
        printf("\t\t Phone : ");        gets(user.phone);
        break;
    }
    case 3:
    {
        fflush(stdin);
        printf("\t\t Email : ");        gets(user.mail);
        break;
    }
    case 4:
    {
        fflush(stdin);
        printf(
            "\t\t Address \n"
            "\t\t\t House : ");         gets(user.home.house);
        printf("\n");   fflush(stdin);
        printf("\t\t\t Road : ");       gets(user.home.road);
        printf("\n");   fflush(stdin);
        printf("\t\t\t City : ");       gets(user.home.city);
        printf("\n");   fflush(stdin);
        printf("\t\t\t Country : ");    gets(user.home.country);
        printf("\n");   
        break;
    }
    case 5:
    {
        return;
    }
    default:
    {
        printf("\tWrong Input..\n");
        fclose(fp);
        system("pause");
        return;
    }
    }

    char t_pass[50];
    printf("\t\t Enter password to save changes : "); gets(t_pass);
    int check = strcmp(pass, t_pass);

    if(check)
    {
        printf("\t\t Wrong password!!\n");
        fclose(fp);
        system("pause");
        return;
    }
    else
    {
        fseek(fp, 0, SEEK_SET);
        fprintf(fp, "Name : %s\n", user.name);
        fprintf(fp, "Phone : %s\n", user.phone);
        fprintf(fp, "Email : %s\n", user.mail);
        fprintf(fp, "DOB : %s\n", user.dob);
        fprintf(fp, "Home_house : %s\n", user.home.house);
        fprintf(fp, "Home_road : %s\n", user.home.road);
        fprintf(fp, "Home_city : %s\n", user.home.city);
        fprintf(fp, "Home_country : %s\n", user.home.country);
        fclose(fp);
    }
}

void edit_pass()
{
    fflush(stdin);
    system("cls");
    printf(
        "\n\n"
        "\t\t\t ____Change Password____\n"
        "\t\t\t Enter Current Password : "
    );
    char t_pass[50];
    gets(t_pass);
    int check = strcmp(pass, t_pass);

    if(check)
    {
        printf("\t\t Wrong password!!\n");
        system("pause");
        return;
    }
    else
    {
        printf(
            "\n\n"
            "\t\t\t Enter New Password : "
        );
        fflush(stdin);
        gets(pass);
        strcpy(file_path, path);
        strcat(file_path, "Personal_Info\\pass.txt");
        FILE* fp = fopen(file_path, "w");
            fprintf(fp, "%s\n", pass);
            fclose(fp);
        system("cls");
            printf(
                "\t\t Password changed..!!\n"
                "\t\t Your Username : %s\n"
                "\t\t Your Password : %s\n", uname, pass
            );
            system("pause");
            return;
    }
}

void account()
{
    fflush(stdin);
    system("cls");
    
    printf(
        "\n\n"
        "\t\t\t _______Account Settings_______\n"
        "\t\t\t [1] Edit Personal Details\n"
        "\t\t\t [2] Change Password\n"
        "\t\t\t [3] Back\n"
        "\n\n"
    );
    int choice;
	printf("\t\t Enter choice : ");              scanf("%d",&choice);
    switch (choice)
    {
    case 1:
        edit_personal();
        break;
    case 2:
        edit_pass();
        break;
    case 3:
        return;
    default:
        printf("\nWrong input, Redirecting to main menu...\n");
        system("pause");
        break;
    }
    return;
}

void login()
{
    fflush(stdin);
    system("cls");
    char t_name[50], t_pass[50];
    printf("\n\n"
           "\t\t\t ::::: LOGIN PORTAL :::::\n"
           "\n\n");
    printf("\t Enter username : ");             scanf("%s", t_name);
    printf("\t Enter password : ");             scanf("%s", t_pass);

    strcpy(file_path, path);
    strcat(file_path, t_name);
    strcat(file_path, "\\Personal_Info\\pass.txt");
    FILE* fp = fopen(file_path, "r");

    if(!fp)
    {
        printf("\t\t Couldn't find any account. Signup First!\n");
        fclose(fp);
        system("pause");
        start();
    }
    else
    {
        fscanf(fp, "%[^\n]", pass);
        int p = strcmp(pass, t_pass);
        if(p)
        {
            printf(
                "\n\n"
                "\t\t\t Login Failed!!\n"
                "\n\n"
                "\t\t\t Invalid Password\n"
                );
            printf("\n\t\t\t Redirecting to Homepage\n");
            fclose(fp);
            system("pause");
            system("cls");
            return;
        }
        else
        {
            printf("\t\t\t Login Successful !!!\n");
            fclose(fp);
            strcat(path, t_name);
            strcat(path, "\\");
            strcpy(uname, t_name);
            system("pause");
            menu();
        }
    }
}

int logout()
{
    printf("\t\t Confirm Logout??\n"
            "\t\t [1] Yes\n"
            "\t\t [2] No\n"
            "\n\n");
    int q;
    printf("Enter choice : ");              scanf("%d",&q);
    switch (q)
    {
    case    1:
    {
        
        strcpy(file_path, path);
        strcat(file_path, "Dates\\Non Repeat\\");
        strcat(file_path, today);
        strcat(file_path, ".txt");
        remove(file_path);
        // start();
        // break;
        return 0;
    }
    case    2:
        // menu();
        return 1;
        break;
    default:
        printf("\t\t wrong input\n");
        system("pause");
        return 1;
        // menu();
        // break;
    }
}

void journal_entry(char *year, char *day)
{
    fflush(stdin);
    system("cls");
    time_t raw;
    time(&raw);
    struct tm *info = localtime(&raw);
    char buffer[50], check[50], ch;
    strftime(buffer, sizeof(buffer), "%b %d, %Y", info);
    strftime(check, sizeof(check), "[%H:%M]", info);
    strcpy(buf, path);
    strcat(buf, "\\Journals\\");
    strcat(buf, year);
    mkdir(buf);
    strcpy(file_path, buf);
    strcat(file_path, "\\");
    strcat(file_path, day);
    strcat(file_path, ".txt");

    FILE *fp = fopen(file_path, "a");
    printf("\n\n\t\t\tCurrently it is %s of %s", check, buffer);
    fprintf(fp, "%s  ", check);
    printf("\n\nWriting Entry for %s %s .....\n\n", day, year);
    fflush(stdin);
    while((ch = getchar()) != EOF)
    {
        putc(ch, fp);
        if(ch == '\n') fprintf(fp, "         ");
    }
    fprintf(fp, "\n");
    fclose(fp);
    printf("\n Done here..\n");
    system("pause");
    return;
}

void journal_remove(char *year, char *day)
{
    fflush(stdin);
    system("cls");
    int initial, final;
    printf("\n\n\tEntry from [%s %s]\n\n", year, day);
    strcpy(file_path, s_path);
    strcat(file_path, year);
    strcat(file_path, "\\");
    strcpy(buf, file_path);
    strcat(buf, "del.txt");
    strcat(file_path, day);
    strcat(file_path, ".txt");
    FILE *fp1 = fopen(file_path, "r");
    FILE *fp2 = fopen(buf, "w");
    print_linewise(fp1);
    rewind(fp1);
    printf("\n\nDelete from Line : "); 
    scanf("%d", &initial);
    printf("to Line : "); 
    scanf("%d", &final);
    delete_line_i_f(fp1, fp2, initial, final);
    fclose(fp2);
    fclose(fp1);
    remove(file_path);
    rename(buf, file_path);
    system("pause");
}

void journal_search()
{
    fflush(stdin);
    system("cls");
    strcpy(s_path, path);
    strcat(s_path,"Journals\\");
    printf("\n\n"
           "\t\t\t :::: Search from Journals ::::\n\n"
           "\t\t\t [1]  Search Keywords\n"
           "\t\t\t [2]  Search Entries\n"
           "\n\n");
    int choice;
    printf("\t\t\t Enter choice : ");      scanf("%d", &choice);
    switch(choice)
    {
    case    1:
        {
            journal_search_key();
            break;
        }
    case    2:
        {
            journal_search_time();
            break;
        }
    default :
        {
            printf("\n\t Wrong input, please try again!\n\n");
            system("pause");
            system("cls");
        }
    }
}

void journal_search_key()
{
    fflush(stdin);
	system("cls");
    char key[500];
    printf(
        "\n\n"
        "\t\t Enter Keyword : "
    );
    gets(key);
    DIR *dr = opendir(s_path);
    struct dirent *en;
    char buffer_p[10];
    if(dr)
    {
        while ((en = readdir(dr)) != NULL)
        {
            strcpy(file_path, s_path);
            strcpy(buffer_p, en->d_name);
            if(!strchr(buffer_p, '.'))
            {
                strcat(file_path, buffer_p);
                strcat(file_path,"\\");
                DIR *dr_1 = opendir(file_path);
                struct dirent *en_1;
                char buffer[20], reverse[20];
                if(dr_1)
                {
                    while ((en_1 = readdir(dr_1)) != NULL)
                    {
                        strcpy(buffer, en_1->d_name);
                        strcpy(reverse, buffer);
                        strrev(reverse);
                        if(!strncmp(reverse, "txt", 3))
                        {
                            search(key, buffer, buffer_p);
                        }
                    }
                    closedir(dr_1);
                }
            }
        }
        closedir(dr);
    }
    system("pause");
}

void journal_search_time()
{
    fflush(stdin);
	system("cls");
    char year[10];
    printf(
        "\n\n"
        "\t\t\t :::: Search Entries ::::\n\n"
        "\t\t Enter Year [YYYY] : "
    );
    gets(year);
    strcpy(file_path, s_path);
    strcat(file_path, year);
    strcat(file_path, "\\");
    printf(
        "\n\n"
        "\t\t Which month you wish to follow ?\n "
        "\t\t\t [01] Jan     [05] May     [09] Sep\n"
        "\t\t\t [02] Feb     [06] Jun     [10] Oct\n"
        "\t\t\t [03] Mar     [07] Jul     [11] Nov\n"
        "\t\t\t [04] Apr     [08] Aug     [12] Dec\n"
    );
    char month[5];
    printf("\n\t\t\t Enter Month [MM]: ");      scanf("%s", month);
    strcpy(buf_day, month);
    strcat(buf_day, " ");
    char day[5];
    printf("\n\t\t\t Enter Day [DD]: ");      scanf("%s", day);
    strcat(buf_day, day);
    strcat(file_path, buf_day);
    strcat(file_path, ".txt");
    FILE *fp = fopen(file_path, "r");
    if(!fp)
    {
        printf("\n\t Sorry There is no Entry on this date [%s %s %s]\n", year, month, day);
        printf(
            "\n\n"
            "\t\t\t [1] Add content\n"
            "\t\t\t [2] Back\n"
        );
        fclose(fp);
        int choice;
        printf("\t\t\t Enter choice : ");      scanf("%d", &choice);
        switch(choice)
        {
        case    1:
            {
                journal_entry(year, buf_day);
                break;
            }
        case    2:
            {
                return;
            }
        default :
            {
                printf("\n\t Wrong input!\n\n");
                system("pause");
                system("cls");
            }
        }
    }
    else
    {
        printf("\n\t There is a Entry found on this date [%s %s %s]\n", year, month, day);
        printf(
            "\n\n"
            "\t\t\t [1] Add content\n"
            "\t\t\t [2] Read content\n"
            "\t\t\t [3] Remove content\n"
            "\t\t\t [4] Remove Entry\n"
            "\t\t\t [5] Back\n"
            );
        fclose(fp);
        int choice;
        printf("\t\t\t Enter choice : ");      scanf("%d", &choice);
        switch(choice)
        {
        case    1:
            {
                journal_entry(year, buf_day);
                break;
            }
        case    2:
            {
                system("cls");
                printf("\n\n\t Entry from %s %s\n\n", buf_day, year);
                fp = fopen(file_path, "r");
                char b;
                b = fgetc(fp);
                while (b != EOF)
                {
                    printf("%c", b);
                    b = fgetc(fp);
                }
                fclose(fp);
                system("pause");
                system("cls");
                return;
            }
        case    3:
            {
                journal_remove(year, buf_day);
                break;
            }
        case    4:
            {
                printf(
                    "\n"
                    "\t\t Are you sure ?\n"
                    "\t\t [1] Yes\n"
                    "\t\t [2] Cancel\n"
                );
                int choice;
                printf("\t\t\t Enter choice : ");      scanf("%d", &choice);
                switch(choice)
                {
                case    1:
                    {
                        remove(file_path);
                        system("pause");
                        return;
                    }
                case    2:
                    {
                        return;
                    }
                default :
                    {
                        printf("\n\t Wrong input!\n\n");
                        system("pause");
                        system("cls");
                    }
                }
                return;
            }
        case    5:
            {
                return;
            }
        default :
            {
                printf("\n\t Wrong input!\n\n");
                system("pause");
                system("cls");
            }
        }
    }
}

void search(char *str, char *file_name, char *year)
{
    int line = 1, flag = 0, i;
    char temp[500], f_path[100];
    strcpy(f_path, file_path);
    strcat(f_path, file_name);
    FILE *fp = fopen(f_path, "r");
    if(!fp)
    {
        printf("could not open the file");
        fclose(fp);
        // exit(1);
    }
    else
    {
        while (fgets(temp, 500, fp) != NULL)
        {
            if ((strstr(temp, str)) != NULL)
            {
                printf("A match found on line: %d\t", line);
                printf("%s", temp);
                flag++;
            }
            line++;
        }
        // if (flag == 0)
        //     printf("\nSorry, couldn't find a match.\n");
        if(flag)
        {
            printf("\n\t\t for Entry on [MM DD YYYY] [%.5s %s]\n\n", file_name, year);
            printf("\nOccurence of the word '%s' = %d times\n", str, flag);
        }
        fclose(fp);
    }
}

void print_linewise(FILE *fp)
{
    char temp[500];
    int line = 1;
    while (fgets(temp, 500, fp) != NULL)
        {
            printf("Line: %4d\t", line);
            printf("%s", temp);
            line++;
        }
}

void delete_line_i_f(FILE *src, FILE *dlt, int line_i, int line_f)
{
    char buffer[500];
    int count = 1;
    while ((fgets(buffer, 500, src)) != NULL)
    {
        if (!(count >= line_i && count <= line_f))
        {
            fprintf(dlt, buffer);
        }
        count++;
    }
}

void write_ac(char* f_name, balance b_write)
{
    FILE* fp = fopen(f_name, "w");
    fprintf(fp, "Income      = %10.2lf\n", b_write.income);
    fprintf(fp, "Expendeture = %10.2lf\n", b_write.expend);
    fprintf(fp, "Savings     = %10.2lf\n", b_write.saving);
    fclose (fp);
}

balance read_ac(char* f_name)
{
    balance b_read;
    FILE* fp = fopen(f_name, "r");
    fscanf(fp, "Income      = %lf\n", &b_read.income);
    fscanf(fp, "Expendeture = %lf\n", &b_read.expend);
    fscanf(fp, "Savings     = %lf\n", &b_read.saving);
    fclose (fp);
    return b_read;
}

balance sum_ac(balance a, balance b)
{
    balance sum;
    sum.income = a.income + b.income;
    sum.expend = a.expend + b.expend;
    sum.saving = a.saving + b.saving;
    return sum;
}

void update(char* c_path, char* n_path)
{
    balance b_next, b_new;

    char file_path_n[500];
    DIR *dr = opendir(n_path);
    struct dirent *en;
    char buffer_p[10];
    if(dr)
    {
        while ((en = readdir(dr)) != NULL)
        {
            strcpy(file_path_n, n_path);
            strcpy(buffer_p, en->d_name);
            if(!strchr(buffer_p, '.'))
            {
                strcat(file_path_n, buffer_p);
                strcat(file_path_n,"\\");
                strcat(file_path_n, buffer_p);
                strcat(file_path_n, ".txt");
                FILE* fp_t = fopen(file_path_n, "r");
                if(fp_t)
                {
                    b_next = read_ac(file_path_n);
                    b_new = sum_ac(b_new, b_next);
                    write_ac(c_path, b_new);
                }
                fclose(fp_t);
            }
        }
        closedir(dr);
    }
}

balance update_ins(char* f_name, balance up)
{
    balance present, new;
    FILE* fp_t = fopen(f_name, "a");
    fclose(fp_t);
    present = read_ac(f_name);
    new = sum_ac(up, present);
    write_ac(f_name, new);
    return new;
}

void achievements()
{
    fflush(stdin);
    system("cls");
    strcpy(s_path, path);
    strcat(s_path,"Achievements\\");
    printf("\n\n"
        "\t\t\t :::: Achievements ::::\n\n"
        "\t\t\t [1] Add Achievement\n"
        "\t\t\t [2] See List\n"
        "\t\t\t [3] Remove\n"
        "\n\n");
    int choice;
    printf("\t\t\t Enter choice : ");      scanf("%d", &choice);
    switch(choice)
    {
    case    1:
        {
            add_achievement();
            break;
        }
    case    2:
        {
            system("cls");
            printf("\n\n"
                "\t\t\t :::: Achievements List ::::\n\n"
                "\n\n");
            strcpy(file_path, s_path);
            strcat(file_path, "Achievements.txt");
            FILE* fp = fopen(file_path, "r");
            if(fp)
            {
                char b;
                b = fgetc(fp);
                while (b != EOF)
                {
                    printf("%c", b);
                    b = fgetc(fp);
                }
            }
            else printf("\n\n\t\t Sorry! No Achievements had been recorded yet...\n");
            fclose(fp);
            break;
        }
    case    3:
        {
            remove_achievement();
            break;
        }
    default :
        {
            printf("\n\t Wrong input, please try again!\n\n");
        }
    }
    system("pause");
    system("cls");
}

void add_achievement()
{
    fflush(stdin);
    static char mon_name[12][3] = {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun",
        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
    };
    int year, month, day;
    char date[20], ch;
    printf("\n\t\tEnter Year [YYYY]: "); scanf("%d", &year);
    printf("\n\t\tEnter Month [MM] : "); scanf("%d", &month);
    printf("\n\t\tEnter Day [DD] : "); scanf("%d", &day);
    sprintf(date, "[%.3s %.2d, %.4d]", mon_name[month-1], day, year);
    strcpy(file_path, s_path);
    strcat(file_path, "Achievements.txt");
    FILE* fp = fopen(file_path, "a");
    fprintf(fp, "%s ", date);
    printf("\n\nWriting Achievement for %s.....\n\n", date);
    fflush(stdin);
    while((ch = getchar()) != EOF)
    {
        putc(ch, fp);
        if(ch == '\n') fprintf(fp, "               ");
    }
    fprintf(fp, "\n");
    fclose(fp);
    printf("\n Done here..\n");
}

void remove_achievement()
{
    fflush(stdin);
    system("cls");
    int initial, final;
    printf("\n\n"
        "\t\t\t :::: Achievements List ::::\n\n"
        "\n\n");
    strcpy(file_path, s_path);
    strcat(file_path, "Achievements.txt");
    strcpy(buf, s_path);
    strcat(buf, "del.txt");
    FILE *fp1 = fopen(file_path, "r");
    FILE *fp2 = fopen(buf, "w");
    print_linewise(fp1);
    rewind(fp1);
    printf("\n\nDelete from Line : "); 
    scanf("%d", &initial);
    printf("to Line : "); 
    scanf("%d", &final);
    delete_line_i_f(fp1, fp2, initial, final);
    fclose(fp2);
    fclose(fp1);
    remove(file_path);
    rename(buf, file_path);
}

void t_print_linewise(FILE *fp)
{
    char temp[500];
    int line = 1;
    while (fgets(temp, 500, fp) != NULL)
        {
            printf("%4d.\t", line);
            printf("%s", temp);
            line++;
        }
}

void t_delete_line_i_f(FILE *src, FILE *rpc, FILE *dlt, int line_i, int line_f)
{
    char buffer[500];
    int count = 1;
    while ((fgets(buffer, 500, src)) != NULL)
    {
        if (!(count >= line_i && count <= line_f))
        {
            fprintf(dlt, buffer);
        }
        else
        {
            fprintf(rpc, buffer);
        }
        count++;
    }
}

void mark_done()
{
    fflush(stdin);
    
    int initial, final;

    strcpy(file_path, s_path);
    strcat(file_path, "done.txt");
    FILE *fp2 = fopen(file_path, "a");
    
    strcpy(file_path, s_path);
    strcat(file_path, "undone.txt");
    
    strcpy(buf, s_path);
    strcat(buf, "del.txt");
    
    FILE *fp1 = fopen(file_path, "r");
    FILE *fp3 = fopen(buf, "w");
    
    
    printf("\n\nDone from Line : "); 
    scanf("%d", &initial);
    printf("to Line : "); 
    scanf("%d", &final);
    t_delete_line_i_f(fp1, fp2, fp3, initial, final);
    fclose(fp3);
    fclose(fp2);
    fclose(fp1);
    remove(file_path);
    rename(buf, file_path);
    system("pause");

}

void tasks()
{
    strcpy(s_path, path);
    strcat(s_path,"Tasks\\");
    int t = 1;
    while(t)
    {
        fflush(stdin);
        system("cls");
        strcpy(file_path, s_path);
        strcat(file_path, "undone.txt");
        FILE* fp1 = fopen(file_path, "r");
        if(fp1)
        {
            printf("\n\t\t\t :::: Tasks ::::\n");
            t_print_linewise(fp1);
        }
        fclose(fp1);
        
        strcpy(file_path, s_path);
        strcat(file_path, "done.txt");
        FILE* fp2 = fopen(file_path, "r");
        if(fp2)
        {
            printf("\n\t\t\t :::: Done Tasks ::::\n");
            t_print_linewise(fp2);
        }
        fclose(fp2);
        


        printf("\n\n"
            "\t\t\t :::: Options ::::\n\n"
            "\t\t\t [1] Add Tasks\n"
            "\t\t\t [2] Mark As Done\n"
            "\t\t\t [3] Remove Done list\n"
            "\t\t\t [4] Back\n"
            "\n\n");
        int choice;
        printf("\t\t\t Enter choice : ");      scanf("%d", &choice);
        switch(choice)
        {
        case    1:
            {
                strcpy(file_path, s_path);
                strcat(file_path, "undone.txt");
                task_add(file_path);
                break;
            }
        case    2:
            {
                mark_done();
                break;
            }
        case    3:
            {
                strcpy(file_path, s_path);
                strcat(file_path, "done.txt");
                remove(file_path);
                break;
            }
        case    4:
            {
                t = 0;
                break;
            }
        default :
            {
                printf("\n\t Wrong input, please try again!\n\n");
                system("pause");
            }
        }
    }
    
}

void task_add(char *f_name)
{
    fflush(stdin);
    system("cls");
    printf("\n\n\t Enter Task Within [500] charachters : ");
    FILE *fp = fopen(f_name, "a");
    char text[500];
    gets(text);
    fprintf(fp, "%s\n", text);
    fclose(fp);
    system("pause");
}

void menu()
{
    int t = 1;
    while(t)
    {
        fflush(stdin);
        system("cls");
        strcpy(file_path, path);
        strcat(file_path, "Dates\\Repeat\\");
        strcat(file_path, today);
        strcat(file_path, ".txt");
        FILE* fp1 = fopen(file_path, "r");
        if(fp1)
        {
            printf(
                "\n"
                "\t Today's Message [Repeat]: \n\t"
            );
            char b;
            b = fgetc(fp1);
            while (b != EOF)
            {
                printf("%c", b);
                b = fgetc(fp1);
            }
        }
        fclose(fp1);
        strcpy(file_path, path);
        strcat(file_path, "Dates\\Non Repeat\\");
        strcat(file_path, today);
        strcat(file_path, ".txt");
        FILE* fp2 = fopen(file_path, "r");
        if(fp2)
        {
            printf(
                "\n\n"
                "\t Today's Message [Non Repeat]: \n\t"
            );
            char b;
            b = fgetc(fp2);
            while (b != EOF)
            {
                printf("%c", b);
                b = fgetc(fp2);
            }
        }
        fclose(fp2);
        
        time_t raw;
        time(&raw);
        struct tm *info = localtime(&raw);
        char hr[10], c_time[50];
        strftime(hr, 10, "%H", info);
        strftime(c_time, 50, "%B %d, %Y [%H:%M] Day %j %A", info);
        strcpy(file_path, path);
        strcat(file_path, "Schedule\\");
        strcat(file_path, hr);
        strcat(file_path, ".txt");
        FILE* fp3 = fopen(file_path, "r");
        if(fp3)
        {
            printf(
                "\n"
                "\t Schedule Reminder : \n\t"
            );
            char b;
            b = fgetc(fp3);
            while (b != EOF)
            {
                printf("%c", b);
                b = fgetc(fp3);
            }
        }
        fclose(fp3);

        printf(
            "\n%s", c_time
        );
        printf("\n\n"
            "\t\t\t**********   Main Menu   **********\n\n"
            "\t\t\t [1] Quick Journal\n"
            "\t\t\t [2] Search Journals\n"
            "\t\t\t [3] Add Dates to be notified\n"
            "\t\t\t [4] Savings Calculator\n"
            "\t\t\t [5] Achievements\n"
            "\t\t\t [6] Set Schedule\n"
            "\t\t\t [7] Tasks\n"
            "\t\t\t [8] Account Settings\n"
            "\t\t\t [9] Logout\n"
            "\n\n");
        int choice;
        printf("\t\t Enter choice : ");              scanf("%d",&choice);
        switch(choice)
        {
        case   1:
            {
                journal_entry(cyear, today);
                break;
            }
        case   2:
            {
                journal_search();
                break;
            }
        case   3:
            {
                add_dates();
                break;
            }
        case   4:
            {
                savings();
                break;
            }
        case   5:
            {
                achievements();
                break;
            }
        case   6:
            {
                schedule();
                break;
            }
        case   7:
            {
                tasks();
                break;
            }
        case   8:
            {
                account();
                break;
            }
        case   9:
            {
                t = logout();
                
                break;
            }

        default :
            {
                printf("\n\n\t\t\t\t Invalid choice, please try again!\n");
                system("pause");
                system("cls");
                // menu();
            }
        }
    }
	
    // menu();
}

void schedule()
{
    strcpy(s_path, path);
    strcat(s_path,"Schedule\\");
    fflush(stdin);
    system("cls");
    int init, final;
    printf("\n\n"
        "\t\t\t :::: Set Schedule ::::\n\n"
        "\t\t\t [1] Add Schedule\n"
        "\t\t\t [2] Remove Schedule\n"
        "\n\n");
    int choice;
    printf("\t\t\t Enter choice : ");      scanf("%d", &choice);
    switch(choice)
    {
    case    1:
        {
            printf("\n\t Add Schedule from [HH](24h) : "); scanf("%d", &init);
            printf("\n\t  To [HH](24h) : "); scanf("%d", &final);
            add_schedule(init, final, s_path);
            break;
        }
    case    2:
        {
            printf("\n\t Remove Schedule from [HH](24h) : "); scanf("%d", &init);
            printf("\n\t  To [HH](24h) : "); scanf("%d", &final);
            remove_schedule(init, final, s_path);
            break;
        }
    default :
        {
            printf("\n\t Wrong input, please try again!\n\n");
            system("pause");
        }
    }

}

void copy_f(FILE *rpc, FILE *src)
{
    char buffer[500];
    while ((fgets(buffer, 500, src)) != NULL)
    {
        fprintf(rpc, buffer);
    }
}

void add_schedule(int init, int final, char* b_path)
{
    strcpy(buf, b_path);
    strcat(buf, "del.txt");
    FILE *fp_d = fopen(buf, "w");
    char ch;
    printf("\n\t\t Enter business : \n");
    fflush(stdin);
    while((ch = getchar()) != EOF)
    {
        putc(ch, fp_d);
    }
    fclose(fp_d);
    fp_d = fopen(buf, "r");
    char str[15];
    for (int i = init; i < final; i++)
    {
        sprintf(str, "%.2d.txt", i);
        strcpy(file_path, b_path);
        strcat(file_path, str);
        FILE *fp = fopen(file_path, "w");
        copy_f(fp, fp_d);
        fclose(fp);
        rewind(fp_d);
    }
    fclose(fp_d);
    remove(buf);
    system("pause");
}

void remove_schedule(int init, int final, char* b_path)
{
    char str[15];
    for (int i = init; i < final; i++)
    {
        sprintf(str, "%.2d.txt", i);
        strcpy(file_path, b_path);
        strcat(file_path, str);
        remove(file_path);
    }
    printf("\n\t Schedule remove done\n\n");
    system("pause");
}

void exits()
{
    fflush(stdin);
    system("cls");
    printf("\n\n"
           "\t\t\t *****EXIT PROTOCOL INITIATED*****\n"
           "\n\n"
           "\t\t\t __________System Closing_________\n"
           "\n\n");
    exit(0);
}

void savings()
{
    int t = 1;
    while(t)
    {
        fflush(stdin);
        system("cls");
        strcpy(s_path, path);
        strcat(s_path,"Savings\\");
        printf("\n\n"
            "\t\t\t :::: Savings Calculator ::::\n\n"
            "\t\t\t [1] Add Accounts\n"
            "\t\t\t [2] See Accounts\n"
            "\t\t\t [3] Back\n"
            "\n\n");
        int choice;
        printf("\t\t\t Enter choice : ");      scanf("%d", &choice);
        switch(choice)
        {
        case    1:
            {
                add_accounts();
                break;
            }
        case    2:
            {
                see_accounts();
                break;
            }
        case    3:
            {
                t = 0;
                break;
            }
        default :
            {
                printf("\n\t Wrong input, please try again!\n\n");
                system("pause");
                system("cls");
            }
        }
    }
}

void add_accounts()
{
    balance bal_buf;
    char year[15], month[15], w_buf[15];
    int day;
    fflush(stdin);
    system("cls");
    
    printf("\n\n"
        "\t\t\t :::: Add Accounts ::::\n\n"
        "\t\t\t [1] Yearly\n"
        "\t\t\t [2] monthly\n"
        "\t\t\t [3] Weekly\n"
        "\t\t\t [4] Random\n"
        "\n\n");
    int choice;
    printf("\t\t\t Enter choice : ");      scanf("%d", &choice);
    switch(choice)
    {
    case    1:
        {
            printf("\tEnter Year [YYYY] : "); scanf("%s", year);
            strcpy(file_path, s_path);
            strcat(file_path, year);
            mkdir(file_path);
            strcat(file_path, "\\");
            strcat(file_path, year);
            strcat(file_path, ".txt");

            bal_buf = acc_entry(file_path);

            strcpy(file_path, s_path);
            strcat(file_path, "grand.txt");

            update_ins(file_path, bal_buf);

            break;
        }
    case    2:
        {
            printf("\tEnter Year [YYYY] : "); scanf("%s", year);
            printf("\tEnter Month [MM] : "); scanf("%s", month);
            strcpy(file_path, s_path);
            strcat(file_path, year);
            mkdir(file_path);
            strcat(file_path, "\\");
            strcat(file_path, month);
            mkdir(file_path);
            strcat(file_path, "\\");
            strcat(file_path, month);
            strcat(file_path, ".txt");

            bal_buf = acc_entry(file_path);

            strcpy(file_path, s_path);
            strcat(file_path, year);
            strcat(file_path, "\\");
            strcat(file_path, year);
            strcat(file_path, ".txt");

            /*bal_buf =*/ update_ins(file_path, bal_buf);

            strcpy(file_path, s_path);
            strcat(file_path, "grand.txt");
            
            update_ins(file_path, bal_buf);

            break;
        }
    case    3:
        {
            printf("\tEnter Year [YYYY] : "); scanf("%s", year);
            printf("\tEnter Month [MM] : "); scanf("%s", month);
            printf("\tEnter Day [DD] : "); scanf("%d", &day);
            if(day >= 1 && day <= 7) strcpy(w_buf, "Week_1");
            else if(day >= 8 && day <= 14) strcpy(w_buf, "Week_2");
            else if(day >= 15 && day <= 21) strcpy(w_buf, "Week_3");
            else if(day >= 22 && day <= 28) strcpy(w_buf, "Week_4");
            else strcpy(w_buf, "Week_5");
            strcpy(file_path, s_path);
            strcat(file_path, year);
            mkdir(file_path);
            strcat(file_path, "\\");
            strcat(file_path, month);
            mkdir(file_path);
            strcat(file_path, "\\");
            strcat(file_path, w_buf);
            mkdir(file_path);
            strcat(file_path, "\\");
            strcat(file_path, w_buf);
            strcat(file_path, ".txt");

            bal_buf = acc_entry(file_path);

            strcpy(file_path, s_path);
            strcat(file_path, year);
            strcat(file_path, "\\");
            strcat(file_path, month);
            strcat(file_path, "\\");
            strcat(file_path, month);
            strcat(file_path, ".txt");

            /*bal_buf =*/ update_ins(file_path, bal_buf);

            strcpy(file_path, s_path);
            strcat(file_path, year);
            strcat(file_path, "\\");
            strcat(file_path, year);
            strcat(file_path, ".txt");

            /*bal_buf =*/ update_ins(file_path, bal_buf);

            strcpy(file_path, s_path);
            strcat(file_path, "grand.txt");
            
            update_ins(file_path, bal_buf);

            break;
        }
    case    4:
        {
            strcpy(file_path, s_path);
            strcat(file_path, "grand.txt");

            bal_buf = acc_entry(file_path);

            break;
        }
    default :
        {
            printf("\n\t Wrong input, please try again!\n\n");
        }
    }
    system("pause");
}

balance acc_entry(char* f_name)
{
    fflush(stdin);
    balance present, next, new;
    FILE* fp_t = fopen(f_name, "a");
    fclose(fp_t);
    present = read_ac(f_name);
    printf("\t\t Income      : "); scanf("%lf", &next.income);
    printf("\t\t Expendeture : "); scanf("%lf", &next.expend);
    next.saving = next.income - next.expend;
    new = sum_ac(present, next);
    write_ac(f_name, new);
    return next;
}

void see_accounts()
{
    char year[15], month[15], w_buf[15];
    int day;
    fflush(stdin);
    system("cls");
    
    printf("\n\n"
        "\t\t\t :::: See Accounts ::::\n\n"
        "\t\t\t [1] Yearly\n"
        "\t\t\t [2] monthly\n"
        "\t\t\t [3] Weekly\n"
        "\t\t\t [4] Grand\n"
        "\n\n");
    int choice;
    printf("\t\t\t Enter choice : ");      scanf("%d", &choice);
    switch(choice)
    {
    case    1:
        {
            printf("\tEnter Year [YYYY] : "); scanf("%s", year);
            strcpy(file_path, s_path);
            strcat(file_path, year);
            strcat(file_path, "\\");
            strcat(file_path, year);
            strcat(file_path, ".txt");

            FILE* fp = fopen(file_path, "r");
            if(fp)
            {
                char b;
                b = fgetc(fp);
                while (b != EOF)
                {
                    printf("%c", b);
                    b = fgetc(fp);
                }
            }
            else printf("\n\n\t\t Sorry! No Accounts had been recorded yet...\n");
            fclose(fp);

            break;
        }
    case    2:
        {
            printf("\tEnter Year [YYYY] : "); scanf("%s", year);
            printf("\tEnter Month [MM] : "); scanf("%s", month);
            strcpy(file_path, s_path);
            strcat(file_path, year);
            strcat(file_path, "\\");
            strcat(file_path, month);
            strcat(file_path, "\\");
            strcat(file_path, month);
            strcat(file_path, ".txt");

            FILE* fp = fopen(file_path, "r");
            if(fp)
            {
                char b;
                b = fgetc(fp);
                while (b != EOF)
                {
                    printf("%c", b);
                    b = fgetc(fp);
                }
            }
            else printf("\n\n\t\t Sorry! No Accounts had been recorded yet...\n");
            fclose(fp);

            break;
        }
    case    3:
        {
            printf("\tEnter Year [YYYY] : "); scanf("%s", year);
            printf("\tEnter Month [MM] : "); scanf("%s", month);
            printf("\tEnter Day [DD] : "); scanf("%d", &day);
            if(day >= 1 && day <= 7) strcpy(w_buf, "Week_1");
            else if(day >= 8 && day <= 14) strcpy(w_buf, "Week_2");
            else if(day >= 15 && day <= 21) strcpy(w_buf, "Week_3");
            else if(day >= 22 && day <= 28) strcpy(w_buf, "Week_4");
            else strcpy(w_buf, "Week_5");
            strcpy(file_path, s_path);
            strcat(file_path, year);
            strcat(file_path, "\\");
            strcat(file_path, month);
            strcat(file_path, "\\");
            strcat(file_path, w_buf);
            strcat(file_path, "\\");
            strcat(file_path, w_buf);
            strcat(file_path, ".txt");

            FILE* fp = fopen(file_path, "r");
            if(fp)
            {
                char b;
                b = fgetc(fp);
                while (b != EOF)
                {
                    printf("%c", b);
                    b = fgetc(fp);
                }
            }
            else printf("\n\n\t\t Sorry! No Accounts had been recorded yet...\n");
            fclose(fp);

            break;
        }
    case    4:
        {
            strcpy(file_path, s_path);
            strcat(file_path, "grand.txt");

            FILE* fp = fopen(file_path, "r");
            if(fp)
            {
                char b;
                b = fgetc(fp);
                while (b != EOF)
                {
                    printf("%c", b);
                    b = fgetc(fp);
                }
            }
            else printf("\n\n\t\t Sorry! No Accounts had been recorded yet...\n");
            fclose(fp);

            break;
        }
    default :
        {
            printf("\n\t Wrong input, please try again!\n\n");
        }
    }
    system("pause");
}