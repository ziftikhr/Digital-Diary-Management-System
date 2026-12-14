# Digital Diary Management System

A console-based personal diary for Windows, written in C. It keeps journals, reminders, schedules, tasks and savings in password-protected user accounts, and stores everything in plain text files.

We built this in 2023 as a team project for the **Structured Programming** course, in the 2nd semester of our 1st year of undergrad.

![Home screen](screenshots/home.png)
![Main menu](screenshots/main-menu.png)

## Features

- **Accounts:** sign up, log in, edit personal details and change the password
- **Journal:** write timestamped entries, search them by keyword or date, and remove lines or whole entries
- **Date reminders:** yearly repeating or one-time messages, shown on the main menu on the day (your birthday is added at signup)
- **Schedule:** set a reminder for a range of hours, shown on the main menu during those hours
- **Tasks:** add tasks, mark them as done and clear the done list
- **Achievements:** keep a dated list of achievements
- **Savings calculator:** record income and expenditure by week, month or year, with totals carried up to the larger periods

## Build and run

You need Windows and GCC (MinGW). The code uses Windows-only features such as `conio.h`, `dir.h` and `system("cls")`.

```sh
gcc main.c head.c -o diary.exe
.\diary.exe
```

The compiler warns about `gets()`; the program still builds.

When writing multi-line text (journal entries, reminders, schedules, achievements), finish by pressing **Enter**, then **Ctrl+Z**, then **Enter**.

## Project structure

| File | Purpose |
| --- | --- |
| `main.c` | Entry point |
| `head.h` | Structs and function declarations |
| `head.c` | All program logic |

User data is saved in `C:\DMS\<username>\`, with a folder for each feature.

## What we practised

Structs, functions, pointers, strings, file handling and directory operations in C.

## Known limitations

This is first-year coursework, kept as it was written:

- Passwords and diary data are stored as unencrypted text, so don't use it for anything private.
- Input is read with `gets()` and unbounded `scanf()`, so very long input can overflow buffers.
- It runs only on Windows.

## Team Trident

| Member | Main contributions |
| --- | --- |
| Iftikhr Zakir | Journal, achievements, personal info |
| Md. Nuh Islam | Login, reminders, schedule |
| Md. Raiyan Ibrahim | Signup, search by date, savings calculator |
