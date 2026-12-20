# Internship Management System (C++)

A simple console-based Internship Management System developed in C++ for an Object-Oriented Programming course. It manages student internship applications, commission reviews, and final evaluations using `.txt` files for data persistence.

## Features
- **Student Panel:** Create internship applications, track application status, edit returned applications, submit completion files, and view accepted internship days.
- **Commission Panel:** Review pending applications, approve or return them with feedback, inspect completion documents, and grade internships to calculate accepted business days.
- **Business Rules:** Validates semester requirements, minimum/maximum internship durations, working days (excluding Sundays and public holidays), and authorized engineer titles.

## OOP Concepts Used
- **Encapsulation:** Private data members with public getters/setters across data models (`Staj.h`).
- **Inheritance:** `Ogrenci` and `KomisyonUyesi` inherit from the abstract base class `Kullanici`.
- **Polymorphism:** Pure virtual functions (`menuGoster`, `rolGetir`) and a virtual destructor managed through `std::vector<Kullanici*>`.
- **File I/O:** Reads and saves all records via `.txt` files (`DosyaYoneticisi`).

## Build & Run

**Windows (PowerShell):**
```powershell
g++ (ls *.cpp).Name -o staj_sistemi.exe
.\staj_sistemi.exe