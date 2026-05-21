# Student Management System in C

A console-based Student Management System built using the C programming language.

This project demonstrates:
- File Handling
- Structures
- Directory Handling
- CRUD Operations
- Modular Programming

---

## Features

### Class Management
- Show Available Classes
- Add New Class
- Delete Class

### Student Management
- Add Student
- Display All Students
- Display Students By Class
- Search Student By Roll Number
- Delete Student
- Display Class Topper
- Count Total Students

---

## Concepts Used

### Structures

```c
struct Student
{
    int roll;
    char name[50];
    char batch[20];
    char branch[20];
    int marks;
};
```

### File Handling

Functions Used:
- fopen()
- fprintf()
- fscanf()
- fgets()
- fclose()
- remove()
- rename()

### Directory Handling

Library Used:

```c
#include <dirent.h>
```

Functions Used:
- opendir()
- readdir()
- closedir()

### Dynamic File Path Handling

```c
sprintf(filepath,
        "../student_data/%s.txt",
        classname);
```

### Temporary File Technique

Used temporary files for safe deletion of student records.

---

## Functions Used

```c
showClasses()
addClass()
addStudent()
displayAllStudents()
displayByClass()
searchStudent()
deleteStudent()
deleteClass()
displayTopper()
countStudents()
```

---

## Project Structure

```text
Desktop/
│
├── project/
│     ├── main.c
│     └── test.exe
│
└── student_data/
      ├── CSE.txt
      ├── ECE.txt
      └── MECH.txt
```

---

## Student Record Format

```text
roll,name,batch,branch,marks
```

Example:

```text
101,Ibrahim,2025,CSE,95
102,Ali,2025,CSE,88
```

---

## Compile

```bash
gcc main.c -o test
```

---

## Run

```bash
.\test
```

---

## Time Complexity

| Operation | Complexity |
|------------|------------|
| Add Student | O(1) |
| Search Student | O(n) |
| Delete Student | O(n) |
| Display Students | O(n) |
| Find Topper | O(n) |

---

## Learning Outcomes

- Structures in C
- File Management
- Directory Traversal
- CRUD Operations
- Modular Programming
- Dynamic File Handling

---

## Author

Mohammed Ibrahim