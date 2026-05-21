#include<stdlib.h>
#include<stdio.h>
#include<string.h>
#include<dirent.h>

struct Student
{
    int roll;
    char name[50];
    char batch[20];
    char branch[20];
    int marks;
};

void showClasses();
void addClass();
void addStudent();
void displayAllStudents();
void displayByClass();
void searchStudent();
void deleteStudent();
void deleteClass();
void displayTopper();
int countStudents(char classname[]);

int main()
{
    int choice;

    while(1)
    {
        printf("\n======= STUDENT MANAGEMENT SYSTEM =======\n");
        printf("1. Show Classes\n");
        printf("2. Add Class\n");
        printf("3. Add Student\n");
        printf("4. Display All Students\n");
        printf("5. Display By Class\n");
        printf("6. Search Student\n");
        printf("7. Delete Student\n");
        printf("8. Delete Class\n");
        printf("9. Display Topper\n");
        printf("10. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                showClasses();
                break;

            case 2:
                addClass();
                break;

            case 3:
                addStudent();
                break;

            case 4:
                displayAllStudents();
                break;

            case 5:
                displayByClass();
                break;

            case 6:
                searchStudent();
                break;

            case 7:
                deleteStudent();
                break;

            case 8:
                deleteClass();
                break;

            case 9:
                displayTopper();
                break;

            case 10:
                exit(0);

            default:
                printf("Invalid Choice\n");
        }
    }

    return 0;
}

void showClasses()
{
    DIR *dir;
    struct dirent *entry;

    dir = opendir("../student_data");

    if(dir == NULL)
    {
        printf("student_data folder not found\n");
        return;
    }

    printf("\n===== AVAILABLE CLASSES =====\n");

    while((entry = readdir(dir)) != NULL)
    {
        if(entry->d_name[0] != '.')
        {
            printf("%s\n", entry->d_name);
        }
    }

    closedir(dir);
}


void addClass()
{
    char classname[20];
    char filepath[100];

    printf("Enter Class Name : ");
    scanf("%s", classname);

    sprintf(filepath, "../student_data/%s.txt", classname);

    FILE *fp = fopen(filepath, "w");

    if(fp == NULL)
    {
        printf("Unable To Create Class\n");
        return;
    }

    fclose(fp);

    printf("Class Created Successfully\n");
}

void addStudent()
{
    FILE *fp;

    struct Student s;

    char classname[20];
    char filepath[100];

    printf("Enter Class Name : ");
    scanf("%s", classname);

    sprintf(filepath, "../student_data/%s.txt", classname);

    fp = fopen(filepath, "a");

    if(fp == NULL)
    {
        printf("Class Not Found\n");
        return;
    }

    printf("Enter Roll Number : ");
    scanf("%d", &s.roll);

    printf("Enter Name : ");
    scanf(" %[^\n]", s.name);

    printf("Enter Batch : ");
    scanf("%s", s.batch);

    printf("Enter Branch : ");
    scanf("%s", s.branch);

    printf("Enter Marks : ");
    scanf("%d", &s.marks);

    fprintf(fp,
            "%d,%s,%s,%s,%d\n",
            s.roll,
            s.name,
            s.batch,
            s.branch,
            s.marks);

    fclose(fp);

    printf("Student Added Successfully\n");
}


void displayAllStudents()
{
    DIR *dir;
    struct dirent *entry;

    char filepath[100];
    char line[200];

    dir = opendir("../student_data");

    if(dir == NULL)
    {
        printf("student_data Folder Not Found\n");
        return;
    }

    while((entry = readdir(dir)) != NULL)
    {
        if(entry->d_name[0] != '.')
        {
            sprintf(filepath,
                    "../student_data/%s",
                    entry->d_name);

            FILE *fp = fopen(filepath, "r");

            if(fp == NULL)
            {
                continue;
            }

            printf("\n===== %s =====\n",
                    entry->d_name);

            while(fgets(line, sizeof(line), fp))
            {
                printf("%s", line);
            }

            fclose(fp);
        }
    }

    closedir(dir);
}


void displayByClass()
{
    char classname[20];
    char filepath[100];
    char line[200];

    printf("Enter Class Name : ");
    scanf("%s", classname);

    sprintf(filepath,
            "../student_data/%s.txt",
            classname);

    FILE *fp = fopen(filepath, "r");

    if(fp == NULL)
    {
        printf("Class Not Found\n");
        return;
    }

    printf("\n===== STUDENTS OF %s =====\n",
            classname);

    while(fgets(line, sizeof(line), fp))
    {
        printf("%s", line);
    }

    fclose(fp);

    printf("\nTotal Students : %d\n",
            countStudents(classname));
}


void searchStudent()
{
    FILE *fp;

    struct Student s;

    int roll;
    int found = 0;

    char classname[20];
    char filepath[100];

    printf("Enter Class Name : ");
    scanf("%s", classname);

    sprintf(filepath,
            "../student_data/%s.txt",
            classname);

    fp = fopen(filepath, "r");

    if(fp == NULL)
    {
        printf("Class Not Found\n");
        return;
    }

    printf("Enter Roll Number : ");
    scanf("%d", &roll);

    while(fscanf(fp,
                "%d,%49[^,],%19[^,],%19[^,],%d\n",
                &s.roll,
                s.name,
                s.batch,
                s.branch,
                &s.marks) == 5)
    {
        if(s.roll == roll)
        {
            found = 1;

            printf("\n===== STUDENT FOUND =====\n");

            printf("Roll Number : %d\n", s.roll);
            printf("Name        : %s\n", s.name);
            printf("Batch       : %s\n", s.batch);
            printf("Branch      : %s\n", s.branch);
            printf("Marks       : %d\n", s.marks);

            break;
        }
    }

    if(!found)
    {
        printf("Student Not Found\n");
    }

    fclose(fp);
}

void deleteStudent()
{
    FILE *fp;
    FILE *temp;

    struct Student s;

    int roll;
    int found = 0;

    char classname[20];
    char filepath[100];

    printf("Enter Class Name : ");
    scanf("%s", classname);

    sprintf(filepath,
            "../student_data/%s.txt",
            classname);

    fp = fopen(filepath, "r");

    if(fp == NULL)
    {
        printf("Class Not Found\n");
        return;
    }

    temp = fopen("temp.txt", "w");

    printf("Enter Roll Number To Delete : ");
    scanf("%d", &roll);

    while(fscanf(fp,
                "%d,%49[^,],%19[^,],%19[^,],%d\n",
                &s.roll,
                s.name,
                s.batch,
                s.branch,
                &s.marks) == 5)
    {
        if(s.roll == roll)
        {
            found = 1;
            continue;
        }

        fprintf(temp,
                "%d,%s,%s,%s,%d\n",
                s.roll,
                s.name,
                s.batch,
                s.branch,
                s.marks);
    }

    fclose(fp);
    fclose(temp);

    remove(filepath);

    rename("temp.txt", filepath);

    if(found)
    {
        printf("Student Deleted Successfully\n");
    }
    else
    {
        printf("Student Not Found\n");
    }
}


void deleteClass()
{
    char classname[20];
    char filepath[100];

    printf("Enter Class Name : ");
    scanf("%s", classname);

    sprintf(filepath,
            "../student_data/%s.txt",
            classname);

    if(remove(filepath) == 0)
    {
        printf("Class Deleted Successfully\n");
    }
    else
    {
        printf("Unable To Delete Class\n");
    }
}


void displayTopper()
{
    FILE *fp;

    struct Student s;
    struct Student topper;

    int found = 0;

    char classname[20];
    char filepath[100];

    printf("Enter Class Name : ");
    scanf("%s", classname);

    sprintf(filepath,
            "../student_data/%s.txt",
            classname);

    fp = fopen(filepath, "r");

    if(fp == NULL)
    {
        printf("Class Not Found\n");
        return;
    }

    while(fscanf(fp,
                "%d,%49[^,],%19[^,],%19[^,],%d\n",
                &s.roll,
                s.name,
                s.batch,
                s.branch,
                &s.marks) == 5)
    {
        if(!found || s.marks > topper.marks)
        {
            topper = s;
            found = 1;
        }
    }

    if(found)
    {
        printf("\n===== TOPPER =====\n");

        printf("Roll Number : %d\n",
                topper.roll);

        printf("Name        : %s\n",
                topper.name);

        printf("Marks       : %d\n",
                topper.marks);
    }
    else
    {
        printf("No Students Found\n");
    }

    fclose(fp);
}

int countStudents(char classname[])
{
    FILE *fp;

    char filepath[100];
    char line[200];

    int count = 0;

    sprintf(filepath,
            "../student_data/%s.txt",
            classname);

    fp = fopen(filepath, "r");

    if(fp == NULL)
    {
        return 0;
    }

    while(fgets(line, sizeof(line), fp))
    {
        count++;
    }

    fclose(fp);

    return count;
}


