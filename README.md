# University Attendance Management System 
> A console-based C++ business application for streamlining academic attendance tracking and role-based data management.

## Project Overview
The University Attendance Management System is a CLI-based application built to digitize and organize classroom attendance. It transitions away from disorganized manual tracking by providing a structured, role-based platform for Admins, Professors, and Students. 

This project represents my first full business-oriented application, focusing heavily on continuous state management (core loop logic) and persistent data storage using flat files, entirely without relying on external database frameworks.

## Core Computer Science Concepts
* **State Management & Core Loop Logic:** Engineered a continuous CLI environment that maintains application state. The program handles multiple consecutive actions and only terminates upon explicit user logout or exit, avoiding the standard "run-and-done" script behavior.
* **Role-Based Access Control (RBAC):** Implemented distinct functional boundaries and authentication paths for three specific user types.
* **Persistent File-Based Storage:** Designed a custom flat-file database using `.txt` files to ensure data persistence, requiring careful parsing and I/O error handling.
* **CRUD Operations:** Programmed underlying logic to Create, Read, Update, and Delete user and attendance records purely through C++ file stream manipulation.

## Features
### 🛡️ Admin
* **User Management:** Full CRUD capabilities to add, modify, or remove system users.
* **Report Generation:** View and compile comprehensive attendance reports.
* **Policy Management:** Dynamically edit and update institutional attendance policies.
* **Performance Monitoring:** Track and monitor department-wide attendance metrics.
* **System Notifications:** Broadcast global alerts and updates.

### 👨‍🏫 Professor
* **Attendance Recording:** Streamlined workflow to mark and update daily student attendance.
* **Automated Alerts:** Send targeted warnings to students falling below attendance thresholds.
* **View Reports & Policies:** Access course-specific attendance metrics and university guidelines.

### 👨‍🎓 Student
* **Attendance Tracking:** View personal attendance records across all enrolled courses.
* **Alert Monitoring:** Check system notifications and low-attendance warnings.
* **Policy Viewing:** Read current institutional attendance policies.

## Tech Stack
* **Language:** C++
* **Storage:** Text Files (`.txt`) for persistent data
* **Environment/IDE:** Visual Studio Code
* **Version Control:** Git & GitHub
