
# CodeAlpha C++ Programming Internship Tasks

This repository contains my C++ programming tasks completed as part of the CodeAlpha Internship.

## Tasks Completed

### Task 1: CGPA Calculator
- Takes the number of courses.
- Accepts grades and credit hours.
- Calculates total credits and grade points.
- Calculates semester GPA and overall CGPA.
- Displays individual course grades and final CGPA.

### Task 2: Login and Registration System
- User registration with username and password.
- Input validation and duplicate username checking.
- Secure password storage using PBKDF2-SHA256.
- Login authentication and password verification.
- Success and error messages.

### Task 4: Banking System
- Customer, Account and Transaction classes.
- Customer and account creation.
- Deposit and withdrawal operations.
- Fund transfers between accounts.
- Transaction history and account information.

## Technologies Used
- C++
- Object-Oriented Programming
- File Handling
- OpenSSL (Task 2)

## Compilation

Tasks 1 and 4 can be compiled using:

g++ CGPA_Calculator.cpp -o CGPA_Calculator

g++ Banking_System.cpp -o Banking_System

Task 2 requires OpenSSL:

g++ Login_Registration.cpp -o Login_Registration -lcrypto

## Author
C++ programming intern at CodeAlpha
