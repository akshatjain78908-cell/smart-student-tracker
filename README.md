# Student Management System in C

A beginner-friendly, menu-driven C mini project for first-semester BTech CSE students.

## Features
- Add a student record
- Display all student records
- Search by roll number
- Update a student's name and marks
- Delete a student record
- Calculate a grade from marks
- Save records in a file (`students.dat`)

## C concepts used
- Variables and data types
- `if-else` and `switch`
- `for` and `do-while` loops
- Functions
- Structures (`struct`)
- Arrays
- Strings
- File handling (`fopen`, `fread`, `fwrite`, `fclose`)

## Files
- `main.c` - complete source code
- `README.md` - project documentation
- `.gitignore` - excludes the compiled program and saved data file

## How to run

### Windows (GCC / MinGW)
Open a terminal in this folder and run:

```bash
gcc main.c -o student
student.exe
```

### Linux / macOS
```bash
gcc main.c -o student
./student
```

The program creates `students.dat` in the same folder when records are saved. Keep this file in the same folder when running the program again so saved records can be loaded.

## Grade scale
| Marks | Grade |
|---|---|
| 90-100 | A |
| 80-89 | B |
| 70-79 | C |
| 60-69 | D |
| 40-59 | E |
| 0-39 | F |

## Notes
- Roll numbers must be unique.
- Marks must be between 0 and 100.
- This is an educational console-based project, not a production student database.
