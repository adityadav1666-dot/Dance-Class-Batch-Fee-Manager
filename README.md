
# 💃 Dance Class Batch Fee Manager

## 📌 Project Overview

Dance Class Batch Fee Manager is a menu-driven C++ application developed to manage dance school operations efficiently. It helps manage dance batches, student enrollment, batch capacity, monthly fee payments, and payment reports.

The project demonstrates Object-Oriented Programming (OOP) concepts along with file handling and exception handling in C++.

## 🎯 Objectives

- Manage multiple dance batches.
- Register students in available batches.
- Prevent enrollment when a batch is full.
- Maintain student fee payment records.
- Generate fee payment reports.
- Track total student enrollments.

## ✨ Key Features

1. **View Dance Batches:** Display available dance styles, monthly fees, and seats.
2. **Student Enrollment:** Register students in different dance batches.
3. **Batch Capacity Management:** Prevent enrollment when the selected batch is full.
4. **Fee Payment Management:** Record monthly fee payments.
5. **File Handling:** Store payment records in `fees.txt`.
6. **Payment Report:** Read and display saved fee payment records.
7. **Pending Fee Report:** Display students whose fees are pending.
8. **Total Enrollment Counter:** Track total enrollments using a static data member.

## 🛠️ Technologies Used

- Programming Language: C++
- Compiler: Dev-C++ / GCC
- Concepts: Object-Oriented Programming
- File Handling: `fstream`
- Exception Handling: `stdexcept`
- Libraries: `iostream`, `fstream`, `cstring`, `iomanip`, `stdexcept`

## 📚 OOP Concepts Implemented

| Concept | Implementation |
|---|---|
| Class and Object | Student, Batch, DanceSchool |
| Encapsulation | Private data members |
| Constructors | Default and parameterized constructors |
| Inheritance | BatchFullException inherits runtime_error |
| Exception Handling | try, catch, throw |
| Static Data Member | totalEnrolments |
| File Handling | ifstream and ofstream |

## 📂 Project Structure

```text
Dance-Class-Batch-Fee-Manager/
│
├── main.cpp
├── README.md
└── fees.txt
```

Note: `fees.txt` is created automatically when a fee payment is successfully recorded.

## ⚙️ How to Run the Project

1. Clone or download this repository.
2. Open the project folder.
3. Open `main.cpp` in Dev-C++ or VS Code.
4. Compile the program using a C++ compiler.
5. Run the executable file.
6. Select the required option from the menu.

### Compile Using GCC

```bash
g++ main.cpp -o DanceManager
```

### Run on Windows

```bash
DanceManager.exe
```

## 📋 Application Menu

```text
DANCE CLASS BATCH FEE MANAGER

1. View Dance Batches
2. Enrol Student in Batch
3. Record Fee Payment
4. View Paid Fee Report
5. Print Students with Pending Fees
6. Show Total Enrolments
7. Exit
```

## 🔮 Future Enhancements

- Add student search functionality.
- Add student deletion and modification.
- Store student information permanently.
- Generate detailed monthly reports.
- Add a graphical user interface (GUI).
- Add administrator login functionality.

## 👨‍💻 Author

**Avinash Puri Goswami**

Computer Science and Engineering  
B.Tech – 3rd Semester

## 📄 License

This project is developed for educational and academic purposes.
