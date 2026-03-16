#include <iostream>  //cout cin
#include <windows.h> //gotoxy
#include <conio.h>   //getch
#include <iomanip>   //setw
#include <string>
#include <fstream>
using namespace std;

// predefined functions
void gotoxy(int x, int y);
string setColor(unsigned short color);

// banner prototypes
void printAsciBanner();    // UAMS front banner
void printBanner();        // UAMS header
void printLoginMenu();     // login header
void printAdminMenu();     // admin menu header
void printProfessorMenu(); // professor menu header
void printStudentMenu();   // student menu header

// login interface prototypes
int loginAs();   // ask if admin, professor or student
string login0(); // login interface for registration no
string login1(); // login interface for username
string login2(); // login interface for password

// user menu functions
int adminMenu(int option);     // admin menu
int professorMenu(int option); // professor menu
int studentMenu(int option);   // student menu

// admin functionality functions
int userManagement(int option);                            // funct 1 (add,remove,view users)
bool addUser(string users[100][5], int &userCount);        // 1a add users
bool updateUser(string users[100][5], int &userCount);     // 1b update user
bool removeUser(string users[100][5], int &userCount);     // 1c remove users
string displayUsers(string users[100][5], int &userCount); // 1d display users

int policySetting(int option);                                                                 // funct 2 (attendance policy, threshold, exceptions)
string attendancePolicy(int policyCount, int thresholdForAttendance[100], int maxLeaves[100]); // 2a current attendance policy
string attendanceThreshold(int option, int policyCount, int thresholdForAttendance[100]);      // 2b change attendance threshold
string attendanceExceptions(int option, int policyCount, int maxLeaves[100]);                  // 2c change attendance exceptions

int attendanceReportGeneration(int option);                                                                         // func 3
string displayStudentAttendance(string users[100][5], int &userCount, int studentAttendance[100]);                  // 3a
string displayCourseAttendance(string users[100][5], int &userCount, string courses[5], int courseAttendance[100]); // 3b

int departmentPerformanceMonitoring(int option, string users[100][5], string courses[5], int courseAttendance[100]);                                    // func 4
int sendNotificationAlerts(int option, string users[100][5], int &userCount, string courses[5], int courseAttendance[100], int studentAttendance[100]); // func 5

// professor functionalities functions
int recordAttendance(int option);
bool addAttendance(string users[100][5], string attendanceRecords[100][6], int &recordCount, string course);
bool updateAttendance(string attendanceRecords[100][6], int recordCount);
bool removeAttendance(string attendanceRecords[100][6], int &recordCount);
string displayAttendance(string attendanceRecords[100][6], int &recordCount);

int viewAttendanceSummary(string users[100][5], string attendanceRecords[100][6], int recordCount, string course);
int generateCourseSpecificReports(string users[100][5], string attendanceRecords[100][6], int recordCount, string course);
int sendAttendanceAlerts(string users[100][5], string attendanceRecords[100][6], int recordCount, string course, int threshold);

// student functionalities functions
int viewPersonalAttendanceRecords(string users[100][5], string attendanceRecords[100][6], int recordCount, string regNo);
int attendanceNotifications(string users[100][5], string attendanceRecords[100][6], int recordCount, string regNo, int threshold);
int checkAttendanceTrends(string users[100][5], string attendanceRecords[100][6], int recordCount, string regNo);
int accessAttendancePolicies(int thresholdForAttendance[100], int maxLeaves[100], int policyCount);

// void Logout();
// void goBacktoLoginMenu();

// file handling functions
void storeUsers(string users[100][5], int &userCount);
void loadUsers(string users[100][5], int &userCount);

// controller function
int main()
{
    int option;
    string users[100][5];                               // User details: regNo, name, password, role, course
    int userCount = 16;                                 // Existing users
    string courses[] = {"PF", "AICT", "DM", "C", "AP"}; // Courses

    string attendanceRecords[100][6]; // Attendance details: date, month, regNo, name, course, attendance
    int recordCount = 0;              // Number of attendance records

    int studentAttendance[100] = {80, 55, 70};      // Attendance array for students (0-100%)
    int courseAttendance[100] = {80, 55, 70, 0, 0}; // Attendance array for students (0-100%)

    int policyCount = 0;                    // track policy updates
    int thresholdForAttendance[100] = {70}; // store threshold frequency updates
    int maxLeaves[100] = {5};               // store max leave updates

    // Load existing users from file
    loadUsers(users, userCount);

    // Sample users
    users[0][0] = "CS00";
    users[0][1] = "aatika";
    users[0][2] = "aatika123";
    users[0][3] = "admin";
    users[0][4] = "ADMIN";

    while (true)
    {
        // starting interface
        system("cls");
        printAsciBanner(); // UAMS front banner
        cout << "\n\n\n\n\n\t\t\t\t\t   Press any Key to Continue: ";
        getch();

        // proceed to login interface
        system("cls");
        printBanner();              // uams header
        printLoginMenu();           // login header
        string regisNo = login0();  // login interface for registration no
        string userName = login1(); // login interface for username
        string passWord = login2(); // login interface for password

        while (true)
        {
            system("cls");
            printBanner();

            int userIndex = -1;
            string role;
            for (int i = 0; i < userCount; i++)
            {
                if (regisNo == users[i][0] && userName == users[i][1] && passWord == users[i][2])
                {
                    userIndex = i;
                    role = users[i][3];
                    break;
                }
            }

            if (role == "admin")
            {
                printAdminMenu();

                int adminOption = adminMenu(option); // select functinality of admin

                if (adminOption == 1)
                {
                    while (true)
                    {
                        int userManage = userManagement(option);

                        if (userManage == 1) // add user
                        {
                            bool addedUser = addUser(users, userCount);
                            storeUsers(users, userCount);

                            if (addedUser == true)
                            {
                                cout << "\n\t User added successfully";
                            }

                            if (addedUser == false)
                            {
                                cout << "\t Invalid option...\n";
                            }

                            cout << "\n \t Press any key to try again... \n";
                            getch();
                        }

                        else if (userManage == 2) // update user
                        {
                            bool updatedUser = updateUser(users, userCount);
                            storeUsers(users, userCount);
                            if (updatedUser == true)
                            {
                                cout << "\n\t User updated successfully";
                            }

                            if (updatedUser == false)
                            {
                                cout << "\t User not updated, either user not found or invalid role or course....\n";
                            }

                            cout << "\n \t Press any key to try again... \n";
                            getch();
                        }

                        else if (userManage == 3) // remove user
                        {
                            bool removedUser = removeUser(users, userCount);
                            storeUsers(users, userCount);
                            if (removedUser == true)
                            {
                                cout << "\n\t User deleted successfully";
                            }

                            if (removedUser == false)
                            {
                                cout << "\t User not found....\n";
                            }

                            cout << "\n \t Press any key to try again... \n";
                            getch();
                        }

                        else if (userManage == 4) // display user
                        {
                            displayUsers(users, userCount);
                        }

                        else if (userManage == 5) // go back to admin menu
                        {
                            break;
                        }
                        else
                        {
                            system("cls");
                            printBanner();
                            printAdminMenu();
                            cout << "\t Invalid option...\n"
                                 << endl;
                            cout << "\t Press any key to try again..." << endl;
                            getch();

                            break;
                        }
                    }
                }

                else if (adminOption == 2)
                {
                    while (true)
                    {
                        int policyManage = policySetting(option);

                        if (policyManage == 1) // change attendance threshold
                        {
                            string setAttendanceThreshold = attendanceThreshold(option, policyCount, thresholdForAttendance);

                            cout << setAttendanceThreshold << endl;

                            cout << "\n\t Press any key to continue...";
                            getch();
                        }

                        else if (policyManage == 2) // change attendance exceptions (max leaves)
                        {
                            string setAttendanceExceptions = attendanceExceptions(option, policyCount, maxLeaves);

                            cout << setAttendanceExceptions << endl;

                            cout << "\n\t Press any key to continue...";
                            getch();
                        }

                        else if (policyManage == 3) // view attendance policy
                        {
                            attendancePolicy(policyCount, thresholdForAttendance, maxLeaves);
                        }

                        else if (policyManage == 4) // go back to admin menu
                        {
                            break;
                        }

                        else
                        {
                            system("cls");
                            printBanner();
                            printAdminMenu();
                            cout << "\t Invalid option...\n"
                                 << endl;
                            cout << "\t Press any key to try again..." << endl;
                            getch();

                            break;
                        }
                    }
                }

                else if (adminOption == 3)
                {
                    while (true)
                    {
                        int attendanceOption = attendanceReportGeneration(option);

                        if (attendanceOption == 1) // display student attendance
                        {
                            displayStudentAttendance(users, userCount, studentAttendance);
                        }
                        else if (attendanceOption == 2) // display course attendance
                        {
                            displayCourseAttendance(users, userCount, courses, courseAttendance);
                        }
                        else if (attendanceOption == 3) // return to admin menu
                        {
                            break;
                        }
                        else
                        {
                            cout << "\n\t Invalid option...\n";
                            getch();
                        }
                    }
                }

                else if (adminOption == 4)
                {
                    while (true)
                    {
                        int departmentPerformnace = departmentPerformanceMonitoring(option, users, courses, courseAttendance);

                        break;
                    }
                }

                else if (adminOption == 5)
                {
                    while (true)
                    {
                        int systemNotifications = sendNotificationAlerts(option, users, userCount, courses, courseAttendance, studentAttendance);

                        break;
                    }
                }

                else if (adminOption == 6)
                {
                    break;
                }

                else if (adminOption == 7)
                {
                    system("cls");
                    printBanner();
                    printAdminMenu();

                    cout << "\n\t Logging out...\n";

                    cout << "\n\n\n\n";
                    return 0;
                }
                else
                {
                    system("cls");
                    printBanner();
                    printAdminMenu();

                    cout << "\n\t\t\tInvalid choice.\n";
                    cout << endl;
                    cout << "\n\t\t\tPress any key to try again..." << endl;
                    getch();

                    break;
                }
            }

            else if (role == "professor")
            {
                printProfessorMenu();
                int professorOption = professorMenu(option); // select functinality of professor

                if (professorOption == 1) // Attendance recording
                {
                    while (true)
                    {
                        int attendanceOption = recordAttendance(option); // show menu for Add, Update, Remove, Display

                        if (attendanceOption == 1) // Add Attendance
                        {
                            string course;
                            cout << "\n\t\tEnter the course for which to add attendance (e.g., PF, DM): ";
                            cin >> course;

                            // Call the function to add attendance
                            bool addAttend = addAttendance(users, attendanceRecords, recordCount, course);

                            if (addAttend)
                            {
                                cout << "\n\t\t\tAttendance added successfully.\n";
                            }
                            else
                            {
                                cout << "\n\t\t\tNo students found in the course or invalid input.\n";
                            }
                            // Option to return to the menu or continue adding
                            cout << "\n\t\t\tPress any key to continue...\n";
                            getch();
                        }
                        else if (attendanceOption == 2) // Update Attendance
                        {
                            // Call update function
                            bool updateAttend = updateAttendance(attendanceRecords, recordCount);
                            if (updateAttend)
                            {
                                cout << "\n\t\t\tAttendance updated successfully.\n";
                            }
                            else
                            {
                                cout << "\n\t\t\tAttendance record not found.\n";
                            }
                            cout << "\n\t\t\tPress any key to continue...\n";
                            getch();
                        }
                        else if (attendanceOption == 3) // Remove Attendance
                        {
                            // Call remove function
                            bool removeAttend = removeAttendance(attendanceRecords, recordCount);
                            if (removeAttend)
                            {
                                cout << "\n\t\t\tAttendance removed successfully.\n";
                            }
                            else
                            {
                                cout << "\n\t\t\tAttendance record not found.\n";
                            }
                            cout << "\n\t\t\tPress any key to continue...\n";
                            getch();
                        }
                        else if (attendanceOption == 4) // Display Attendance
                        {
                            // Call display function
                            displayAttendance(attendanceRecords, recordCount);
                            cout << "\n\t\t\tPress any key to continue...\n";
                            getch();
                        }
                        else if (attendanceOption == 5) // Go back to Professor Menu
                        {
                            break;
                        }
                        else
                        {
                            cout << "\n\t\t\tInvalid option. Please try again.\n";
                        }
                    }
                }

                else if (professorOption == 2) // View Attendance Summary
                {
                    string course;
                    cout << "\n\n\t\tEnter the course (e.g., PF, DM): ";
                    cin >> course;
                    viewAttendanceSummary(users, attendanceRecords, recordCount, course);
                }
                else if (professorOption == 3) // Generate Course-Specific Reports
                {
                    string course;
                    cout << "\n\n\t\tEnter the course (e.g., PF, DM): ";
                    cin >> course;
                    generateCourseSpecificReports(users, attendanceRecords, recordCount, course);
                }
                else if (professorOption == 4) // Send Attendance Alerts
                {
                    string course;
                    cout << "\n\n\t\tEnter the course (e.g., PF, DM): ";
                    cin >> course;
                    int threshold = 70; // Set threshold to 70% for attendance alert
                    sendAttendanceAlerts(users, attendanceRecords, recordCount, course, threshold);
                }
                else if (professorOption == 5) // Logout or back to login
                {
                    break;
                }
                else if (professorOption == 6)
                {
                    system("cls");
                    printBanner();
                    printProfessorMenu();

                    cout << "\n\t Logging out...\n";

                    cout << "\n\n\n\n";
                    return 0;
                }
                else
                {
                    system("cls");
                    printBanner();
                    printAdminMenu();
                    cout << "\t Invalid option...\n"
                         << endl;
                    cout << "\t Press any key to try again..." << endl;
                    getch();

                    break;
                }
            }

            else if (role == "student")
            {
                // student menu
                printStudentMenu();
                int studentOption = studentMenu(option); // Student menu options

                if (studentOption == 1) // View Personal Attendance Records
                {
                    string regNo = users[userIndex][0]; // Fetch student's regNo
                    viewPersonalAttendanceRecords(users, attendanceRecords, recordCount, regNo);
                }
                else if (studentOption == 2) // Attendance Notifications
                {
                    string regNo = users[userIndex][0]; // Fetch student's regNo
                    attendanceNotifications(users, attendanceRecords, recordCount, regNo, thresholdForAttendance[policyCount]);
                }
                else if (studentOption == 3) // Check Attendance Trends
                {
                    string regNo = users[userIndex][0]; // Fetch student's regNo
                    checkAttendanceTrends(users, attendanceRecords, recordCount, regNo);
                }
                else if (studentOption == 4) // Access Attendance Policies
                {
                    accessAttendancePolicies(thresholdForAttendance, maxLeaves, policyCount);
                }
                else if (studentOption == 5) // Logout or back to login
                {
                    break;
                }
                else if (studentOption == 6)
                {
                    system("cls");
                    printBanner();
                    printProfessorMenu();

                    cout << "\n\t Logging out...\n";

                    cout << "\n\n\n\n";
                    return 0;
                }
                else
                {
                    system("cls");
                    printBanner();
                    printAdminMenu();
                    cout << "\t Invalid option...\n"
                         << endl;
                    cout << "\t Press any key to try again..." << endl;
                    getch();

                    break;
                }
            }

            else
            {
                printLoginMenu();

                cout << "\t Invalid Credendials..." << endl;
                cout << endl;
                cout << "\t Press any key to try again..." << endl;
                getch();

                break;
            }
        }
    }
}

void printAsciBanner()
{
    setColor(11);
    gotoxy(100, 7);
    cout << R"(
                                        ,--. ,--.,--.  ,--.,--.,--.   ,--.,------.,------.  ,---.  ,--.,--------.,--.   ,--.            
                                        |  | |  ||  ,'.|  ||  | \  `.'  / |  .---'|  .--. ''   .-' |  |'--.  .--' \  `.'  /             
                                        |  | |  ||  |' '  ||  |  \     /  |  `--, |  '--'.'`.  `-. |  |   |  |     '.    /              
                                        '  '-'  '|  | `   ||  |   \   /   |  `---.|  |\  \ .-'    ||  |   |  |       |  |               
                                         `-----' `--'  `--'`--'    `-'    `------'`--' '--'`-----' `--'   `--'       `--'               
                                      ,---. ,--------.,--------.,------.,--.  ,--.,------.    ,---.  ,--.  ,--. ,-----.,------.     
                                     /  O  \'--.  .--''--.  .--'|  .---'|  ,'.|  ||  .-.  \  /  O  \ |  ,'.|  |'  .--./|  .---'     
                                    |  .-.  |  |  |      |  |   |  `--, |  |' '  ||  |  \  :|  .-.  ||  |' '  ||  |    |  `--,      
                                    |  | |  |  |  |      |  |   |  `---.|  | `   ||  '--'  /|  | |  ||  | `   |'  '--'\|  `---.     
                                    `--' `--'  `--'      `--'   `------'`--'  `--'`-------' `--' `--'`--'  `--' `-----'`------'     
                                  ,--.   ,--.  ,---.  ,--.  ,--.  ,---.   ,----.   ,------.,--.   ,--.,------.,--.  ,--.,--------.
                                  |   `.'   | /  O  \ |  ,'.|  | /  O  \ '  .-./   |  .---'|   `.'   ||  .---'|  ,'.|  |'--.  .--'
                                  |  |'.'|  ||  .-.  ||  |' '  ||  .-.  ||  | .---.|  `--, |  |'.'|  ||  `--, |  |' '  |   |  |   
                                  |  |   |  ||  | |  ||  | `   ||  | |  |'  '--'  ||  `---.|  |   |  ||  `---.|  | `   |   |  |   
                                  `--'   `--'`--' `--'`--'  `--'`--' `--' `------' `------'`--'   `--'`------'`--'  `--'   `--'   
                                                         ,---.,--.   ,--.,---. ,--------.,------.,--.   ,--.                                            
                                                        '   .-'\  `.'  /'   .-''--.  .--'|  .---'|   `.'   |                                            
                                                        `.  `-. '.    / `.  `-.   |  |   |  `--, |  |'.'|  |                                            
                                                        .-'    |  |  |  .-'    |  |  |   |  `---.|  |   |  |                                            
                                                        `-----'   `--'  `-----'   `--'   `------'`--'   `--'                                            
    )";
}

void printBanner() // UAMS header
{
    setColor(6);
    gotoxy(100, 7);
    cout << R"(
    
                                                                <UNIVERSITY ATTENDENCE MANAGEMENT SYSTEM> 
    )";
}

void printLoginMenu() // login header
{
    setColor(6);

    cout << R"(
                                                                          --> LOGIN <--
    )";
    cout << endl;
    cout << endl;
}

void printAdminMenu() // admin menu header
{
    setColor(3);

    cout << R"(
                                                                          --> ADMIN MENU <--
    )";
    cout << endl;
    cout << endl;
}

void printProfessorMenu() // professor menu header
{
    setColor(10);

    cout << R"(
                                                                        --> PROFESSOR MENU <--
    )";
    cout << endl;
    cout << endl;
}

void printStudentMenu() // student menu header
{
    setColor(11);

    cout << R"(
                                                                        --> STUDENT MENU <--
    )";
    cout << endl;
    cout << endl;
}

int loginAs() // ask if admin, professor or student
{
    int user;

    cout << "You want to login as: \n         1. Admin \n         2. Professor \n         3. Student\n\n    Enter your option: ";
    cin >> user;
    cout << endl;
    cout << endl;

    if (user == 1)
    {
        cout << " You are logging in as Admin" << endl;
    }
    else if (user == 2)
    {
        cout << " You are logging in as Professor" << user << endl;
    }
    else if (user == 3)
    {
        cout << " You are logging in as Student" << user << endl;
    }

    return user; // pass to main
}

string login0() // login interface for registration no
{
    setColor(6);

    string regNo;

    cout << "\t\t Registration No: ";
    cin >> regNo;

    return regNo;
}

string login1() // login interface for username
{
    setColor(6);

    string username;

    cout << "\n\t\t Username: ";
    cin >> username;

    return username;
}

string login2() // login interface for password
{
    setColor(6);

    string password;

    cout << "\n\t\t Password: ";
    cin >> password;

    return password;
}

int adminMenu(int option)
{
    setColor(3);

    cout << "         Choose what you want to do:\n\n         1. User Management\n         2. Policy Setting\n         3. Attendance Report Generation\n         4. Department Performance Monitoring\n         5. System Notifications\n         6. Go Back to Login Menu\n         7. Logout\n\n           Enter your option: ";
    cin >> option;
    return option;
}

int professorMenu(int option)
{
    cout << "         Choose what you want to do:\n\n         1. Attendance Recording\n         2. View Attendance Summary\n         3. Generate Course-Specific Reports\n         4. Send Attendance Alerts\n         5. Go Back to Login Menu\n         6. Logout\n\n           Enter your option: ";
    cin >> option;
    return option;
}

int studentMenu(int option)
{
    cout << "         Choose what you want to do:\n\n         1. View Personal Attendance Records\n         2. Attendance Notifications\n         3. Check Attendance Trends\n         4. Access Attendance Policies\n         5. Go Back to Login Menu\n         6. Logout\n\n          Enter your option: ";
    cin >> option;
    return option;
}

void gotoxy(int x, int y)
{
    COORD coordinates;
    coordinates.X = x;
    coordinates.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coordinates);
}

string setColor(unsigned short color)
{

    HANDLE hcon = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hcon, color);
    return "";
}

//----------------------------------------< ADMIN FUNCTIONALITIES >------------------------------------------
int userManagement(int option)
{
    system("cls");
    printBanner();
    printAdminMenu();

    cout << "         Choose what you want to do:\n\n         1. Add User\n         2. Update User\n         3. Remove User\n         4. View Users\n         5. Return to Admin Menu\n\n           Enter your option: ";
    cin >> option;

    return option;
}

bool addUser(string users[100][5], int &userCount) // add user
{
    system("cls");
    printBanner();
    printAdminMenu();

    string name, pass, role, course, regNo;
    cout << "\t Enter your Registration No: ";
    cin >> regNo;
    cout << "\n\n \t Enter username, password, and role of the User you want to add:\n";
    cout << endl;
    cout << "\t Enter Username: ";
    cin >> name;

    bool isValidPassword = false;
    while (!isValidPassword)
    {
        cout << "\t Enter Password: ";
        cin >> pass;

        if (pass.length() < 10)
        {                           // Corrected the condition
            isValidPassword = true; // Password is valid
        }
        else
        {
            cout << "\n\t\tThe password should be less than 10 characters.\n"; // Error message remains the same
        }
    }

    cout << "\t Enter Role (admin/professor/student): ";
    cin >> role;
    cout << "\t Enter Course(PF, AICT, DM, C, AP): ";
    cin >> course;

    if ((role == "admin" || role == "professor" || role == "student") && (course == "PF" || course == "AICT" || course == "DM" || course == "C" || course == "AP"))
    {
        users[userCount][0] = regNo;
        users[userCount][1] = name;
        users[userCount][2] = pass;
        users[userCount][3] = role;
        users[userCount][4] = course;

        userCount++;
        // Save data after adding a new user
        return true;
    }

    else
    {
        return false;
    }

    getch();
}

bool updateUser(string users[100][5], int &userCount)
{
    system("cls");
    printBanner();
    printAdminMenu();

    string newName, newPass, newRole, newCourse;
    int idx = -1;

    if (userCount == 0) // Corrected condition
    {
        return false;
    }

    string name;
    cout << "\n\n\t Enter username you want to edit: ";
    cin >> name;

    // Search for the user in the usernames array
    for (int i = 0; i < userCount; i++)
    {
        if (users[i][1] == name)
        {
            idx = i;
            break;
        }
    }

    if (idx == -1) // User not found
    {
        return false;
    }

    // Prompt for new details
    cout << "\t Enter new username: ";
    cin >> newName;
    cout << "\t Enter new password: ";
    cin >> newPass;
    cout << "\t Enter new role (admin/professor/student): ";
    cin >> newRole;
    cout << "\t Enter new course (PF, AICT, DM, C, AP): ";
    cin >> newCourse;

    // Validate role
    if ((newRole != "admin" && newRole != "professor" && newRole != "student") && (newCourse != "PF" || newCourse != "AICT" || newCourse != "DM" || newCourse != "C" || newCourse != "AP"))
    {
        return false;
    }

    // Update user details
    users[idx][1] = newName;
    users[idx][2] = newPass;
    users[idx][3] = newRole;
    users[idx][4] = newCourse;

    return true;
}

bool removeUser(string users[100][5], int &userCount)
{
    system("cls");
    printBanner();
    printAdminMenu();

    int idx = -1;

    string name;
    cout << endl;
    cout << endl;
    cout << "\t Enter username you want to delete: ";
    cin >> name;

    for (int i = 0; i < userCount; i++)
    {
        if (users[i][1] == name)
        {
            idx = i;
            break;
        }
    }
    if (idx == -1)
    {
        return false;
    }

    if (idx != -1)
    {
        for (int i = idx; i < userCount - 1; i++)
        {
            users[i][0] = users[i + 1][0];
            users[i][1] = users[i + 1][1];
            users[i][2] = users[i + 1][2];
            users[i][3] = users[i + 1][3];
            users[i][4] = users[i + 1][4];
        }

        userCount--;

        return true;
    }
}

string displayUsers(string users[100][5], int &userCount)
{
    system("cls");
    printBanner();
    printAdminMenu();

    if (userCount == 0)
    {
        cout << endl;
        cout << "\n\t No users available.\n";
    }
    else
    {
        cout << endl;
        cout << endl;
        cout << "\t" << setw(20) << left << "SrNo." << setw(30) << "Regis.No" << setw(30) << "Name" << setw(30) << "Password" << setw(30) << "Role" << setw(30) << "Course" << endl;

        for (int i = 0; i < userCount; i++)
        {
            setColor(15);
            cout << endl;
            cout << "\t" << setw(20) << left << i + 1 << setw(30) << users[i][0] << setw(30) << users[i][1] << setw(30) << users[i][2] << setw(30) << users[i][3] << setw(30) << users[i][4] << endl;
        }
    }
    cout << "\n\t Press any key to continue...";
    getch();

    return "";
}

int policySetting(int option) // funct 2 (attendance policy, threshold, exceptions)
{
    system("cls");
    printBanner();
    printAdminMenu();

    cout << "         Choose what you want to do:\n\n         1. Set Attendance Threshold (Percentage)\n         2. Set Maximum Number of Leaves\n         3. View Attendance Policy\n         4. Return to Admin Menu\n\n           Enter your option: ";
    cin >> option;

    return option;
}

string attendancePolicy(int policyCount, int thresholdForAttendance[100], int maxLeaves[100]) // 2a current attendance policy
{
    system("cls");
    printBanner();
    printAdminMenu();

    cout << "--< Current Attendance Policy >--" << endl;
    cout << endl;
    cout << "1. Every student must have at least " << thresholdForAttendance[policyCount] << " % attendance." << endl;
    cout << endl;
    cout << "2. Every student can take no more than " << maxLeaves[policyCount] << " without any valid reasons." << endl;
    cout << endl;
    cout << "3. If any student fails to meet any of these requirements he/she would not be allowed to sit for the finals." << endl;

    cout << "\n\t Press any key to continue...";
    getch();

    return "";
}
string attendanceThreshold(int option, int policyCount, int thresholdForAttendance[100]) // 2b change attendance threshold
{
    system("cls");
    printBanner();
    printAdminMenu();

    int minAttendance;

    cout << "\t Set Attendance Threshold (Percentage): ";
    cin >> minAttendance;

    thresholdForAttendance[policyCount] = minAttendance;

    policyCount++;

    string status = "\t Attendance threshold set to " + to_string(thresholdForAttendance[policyCount]) + "%.\n";

    return status;
}

string attendanceExceptions(int option, int policyCount, int maxLeaves[100]) // 2c change attendance exceptions
{
    system("cls");
    printBanner();
    printAdminMenu();

    int mostLeaves;

    cout << "\t Set Maximum Number of Leaves: ";
    cin >> mostLeaves;

    maxLeaves[policyCount] = mostLeaves;

    policyCount++;

    string status = "\t Maximum leaves set to " + to_string(maxLeaves[policyCount]) + ".\n";

    return status;
}

int attendanceReportGeneration(int option) // funct 3 (student attendance display, course attendance displa)
{
    system("cls");
    printBanner();
    printAdminMenu();

    cout << "         Choose what you want to do:\n\n         1. Display Student Attendance\n         2. Display Course Attendance\n         3. Return to Admin Menu\n\n           Enter your option: ";
    cin >> option;

    return option;
}

string displayStudentAttendance(string users[100][5], int &userCount, int studentAttendance[100])
{
    system("cls");
    printBanner();
    printAdminMenu();

    string name;

    if (userCount == 0)
    {
        cout << endl;
        cout << "\n\t No attendance record available.\n";
    }
    else
    {
        cout << endl;
        cout << endl;
        cout << "\t Enter username whose attendance you want to display: ";
        cin >> name;

        for (int i = 0; i < userCount; i++)
        {
            if (users[i][0] == name)
            {
                cout << "\n\t Attendance for " << users[i][0] << ": " << studentAttendance[i] << "%\n"
                     << endl;
            }
        }
    }
    cout << "\n\t Press any key to continue...";
    getch();

    return "";
}

string displayCourseAttendance(string users[100][5], int &userCount, string courses[5], int courseAttendance[100])
{
    system("cls");
    printBanner();
    printAdminMenu();

    if (userCount == 0)
    {
        cout << endl;
        cout << "\n\t No course record available.\n";
    }
    else
    {
        string course;
        cout << endl;
        cout << endl;
        cout << "\t Enter the course whose attendance you want to display: ";
        cin >> course;

        for (int i = 0; i < 5; i++)
        {
            if (courses[i] == course)
            {
                cout << "\n\t Attendance for " << courses[i] << ": " << courseAttendance[i] << "%\n"
                     << endl;
            }
        }
    }
    cout << "\n\t Press any key to continue...";
    getch();

    return "";
}

int departmentPerformanceMonitoring(int option, string users[100][5], string courses[5], int courseAttendance[100]) // funct 3 (overall performance of all the courses in a dept)
{
    system("cls");
    printBanner();
    printAdminMenu();

    // Attendance data for each course
    int totalAttendance[100] = {0}; // Sum of attendance for each course
    int studentCounts[100] = {0};   // Count of students in each course

    // Calculate attendance data
    for (int i = 0; i < 5; i++)
    {
        // Validatation by course name and calculation of attendance
        if (courses[i] == "PF")
        {
            totalAttendance[0] = totalAttendance[0] + courseAttendance[i];
            studentCounts[0]++;
        }
        else if (courses[i] == "AICT")
        {
            totalAttendance[1] = totalAttendance[1] + courseAttendance[i];
            studentCounts[1]++;
        }
        else if (courses[i] == "DM")
        {
            totalAttendance[2] = totalAttendance[2] + courseAttendance[i];
            studentCounts[2]++;
        }
        else if (courses[i] == "C")
        {
            totalAttendance[3] = totalAttendance[3] + courseAttendance[i];
            studentCounts[3]++;
        }
        else if (courses[i] == "AP")
        {
            totalAttendance[4] = totalAttendance[4] + courseAttendance[i];
            studentCounts[4]++;
        }
        else
        {
            cout << "\nInvalid course detected for user " << users[i][3] << "\n\t Press any key to continue...";
            getch();
            break;
        }
    }

    // Display course-wise attendance percentages
    cout << "\n\n\t\tDepartment Performance Monitoring\n\n\n";
    cout << "\t" << setw(40) << left << "Course" << setw(20) << "Attendance (%)\n\n";

    for (int i = 0; i < 5; i++)
    {
        if (studentCounts[i] > 0)
        {
            // Calculate percentage
            int percentage = (totalAttendance[i] * 100) / (studentCounts[i] * 100);
            // display percentage
            cout << "\t" << setw(40) << left << courses[i] << setw(20) << percentage << "%\n";
        }
        else
        {
            cout << "\t" << setw(40) << left << courses[i] << "No data available\n";
        }
    }

    cout << "\n\t Press any key to return to Admin Menu...";
    getch();
}

int sendNotificationAlerts(int option, string users[100][5], int &userCount, string courses[5], int courseAttendance[100], int studentAttendance[100])
{
    system("cls");
    printBanner();
    printAdminMenu();

    // Attendance data for each course
    int totalAttendance[100] = {0}; // Sum of attendance for each course
    int studentCounts[100] = {0};   // Count of students in each course

    // Calculate attendance data
    for (int i = 0; i < 5; i++)
    {
        // Validate course name and distribute attendance
        if (courses[i] == "PF")
        {
            totalAttendance[0] = totalAttendance[0] + courseAttendance[i];
            studentCounts[0]++;
        }
        else if (courses[i] == "AICT")
        {
            totalAttendance[1] = totalAttendance[1] + courseAttendance[i];
            studentCounts[1]++;
        }
        else if (courses[i] == "DM")
        {
            totalAttendance[2] = totalAttendance[2] + courseAttendance[i];
            studentCounts[2]++;
        }
        else if (courses[i] == "C")
        {
            totalAttendance[3] = totalAttendance[3] + courseAttendance[i];
            studentCounts[3]++;
        }
        else if (courses[i] == "AP")
        {
            totalAttendance[4] = totalAttendance[4] + courseAttendance[i];
            studentCounts[4]++;
        }
    }

    // Notify professors and students for low attendance courses
    for (int i = 0; i < 5; i++)
    {
        if (studentCounts[i] > 0)
        {
            // Calculate percentage
            int percentage = (totalAttendance[i] * 100) / (studentCounts[i] * 100);

            // Check if the percentage is below 70%
            if (percentage < 70)
            {
                // Notify professor
                cout << "\nAlert: The attendance for the course '" << courses[i] << "' is below 70%!\n";
                cout << "\tProfessor, Please take necessary action to improve the attendance.\n";

                // Notify students
                for (int j = 0; j < userCount; j++)
                {
                    if (courses[j] == courses[i])
                    {
                        if (studentAttendance[j] < (studentCounts[i] * 70) / 100) // Check if student's attendance is below 70%
                        {
                            cout << "\n\tAlert: Your attendance in the course '" << courses[i] << "' is below 70%. Please improve your attendance.\n";
                        }
                    }
                }
            }
        }
    }

    cout << "\n\t Press any key to return to Admin Menu...";
    getch();
}

//---------------------------------------------< PROFESSOR FUNCTIONALITIES >------------------------------------------------------------------------------------------

int recordAttendance(int option) // Main menu for attendance functionalities
{
    system("cls");
    printBanner();
    printProfessorMenu();

    cout << "         Choose what you want to do:\n\n         1. Add Attendance\n         2. Update Attendance\n         3. Remove Attendance\n         4. View Attendance\n         5. Return to Professor Menu\n\n           Enter your option: ";
    cin >> option;

    return option;
}

// Function to add attendance for a specific course

bool addAttendance(string users[100][5], string attendanceRecords[100][6], int &recordCount, string course)
{
    system("cls");
    printBanner();
    printProfessorMenu();

    int date, month;
    string attendance;

    cout << "\n\t\t\tEnter date (dd): ";
    cin >> date;
    if (date < 1 || date > 31)
    {
        cout << "\n\t\t\tInvalid date. Please try again.\n";
        return false;
    }

    cout << "\n\t\t\tEnter month (mm): ";
    cin >> month;
    if (month < 1 || month > 12)
    {
        cout << "\n\t\t\tInvalid month. Please try again.\n";
        return false;
    }

    for (int i = 0; i < 100; i++)
    {
        // Check if the user is a student in the specified course
        if (users[i][3] == "student" && users[i][4] == course)
        {
            // Ensure no duplicate attendance for this student on this date
            bool duplicate = false;
            for (int j = 0; j < recordCount; j++)
            {
                if (attendanceRecords[j][0] == to_string(date) &&
                    attendanceRecords[j][1] == to_string(month) &&
                    attendanceRecords[j][2] == users[i][0] &&
                    attendanceRecords[j][4] == course)
                {
                    duplicate = true;
                    break;
                }
            }

            if (duplicate)
            {
                cout << "\n\t\t\tAttendance already recorded for " << users[i][1] << " on this date.\n";
                continue;
            }

            // Record attendance
            attendanceRecords[recordCount][0] = to_string(date);
            attendanceRecords[recordCount][1] = to_string(month);
            attendanceRecords[recordCount][2] = users[i][0]; // Registration No
            attendanceRecords[recordCount][3] = users[i][1]; // Name
            attendanceRecords[recordCount][4] = course;      // Course

            cout << "\n\t\t\tEnter attendance for " << users[i][1] << " (" << users[i][0] << ") [P/A]: ";
            cin >> attendance;
            attendanceRecords[recordCount][5] = attendance;

            recordCount++;
        }
    }

    cout << "\n\t\t\tAttendance added successfully!\n";
    return true;
}

// Function to update attendance for a specific student or date
bool updateAttendance(string attendanceRecords[100][6], int recordCount)
{
    system("cls");
    printBanner();
    printProfessorMenu();

    int date, month;
    string regNo, newAttendance;
    bool found = false;

    cout << "\n\t\t\tEnter date (dd) to update attendance: ";
    cin >> date;
    cout << "\n\t\t\tEnter month (mm): ";
    cin >> month;
    cout << "\n\t\t\tEnter registration number to update attendance: ";
    cin >> regNo;

    for (int i = 0; i < recordCount; i++)
    {
        if (attendanceRecords[i][0] == to_string(date) &&
            attendanceRecords[i][1] == to_string(month) &&
            attendanceRecords[i][2] == regNo)
        {
            cout << "\n\t\t\tCurrent attendance for " << attendanceRecords[i][3] << " (" << regNo << "): "
                 << attendanceRecords[i][5] << endl;

            cout << "\n\t\t\tEnter new attendance [P/A]: ";
            cin >> newAttendance;

            // Update attendance
            attendanceRecords[i][5] = newAttendance;
            found = true;
            cout << "\n\t\t\tAttendance updated successfully!\n";
            break;
        }
    }

    if (!found)
    {
        cout << "\n\t\t\tAttendance record not found for the given date and student.\n";
    }
    return found;
}

// Function to remove attendance for a specific student or date
bool removeAttendance(string attendanceRecords[100][6], int &recordCount)
{
    system("cls");
    printBanner();
    printProfessorMenu();

    int date, month;
    string regNo;
    bool found = false;

    cout << "\n\t\t\tEnter date (dd) to remove attendance: ";
    cin >> date;
    cout << "\n\t\t\tEnter month (mm): ";
    cin >> month;
    cout << "\n\t\t\tEnter registration number to remove attendance: ";
    cin >> regNo;

    for (int i = 0; i < recordCount; i++)
    {
        if (attendanceRecords[i][0] == to_string(date) &&
            attendanceRecords[i][1] == to_string(month) &&
            attendanceRecords[i][2] == regNo)
        {
            // Shift records to remove the current one
            for (int j = i; j < recordCount - 1; j++)
            {
                for (int k = 0; k < 6; k++)
                {
                    attendanceRecords[j][k] = attendanceRecords[j + 1][k];
                }
            }
            // Clear the last record
            for (int k = 0; k < 6; k++)
            {
                attendanceRecords[recordCount - 1][k] = "";
            }

            recordCount--;
            found = true;
            cout << "\n\t\t\tAttendance record removed successfully!\n";
            break;
        }
    }

    if (!found)
    {
        cout << "\n\t\t\tAttendance record not found for the given date and student.\n";
    }
    return found;
}

// Function to display attendance records
string displayAttendance(string attendanceRecords[100][6], int &recordCount)
{
    system("cls");
    printBanner();
    printProfessorMenu();

    if (recordCount == 0)
    {
        cout << "\n\t\tNo attendance records available.\n";
        return "";
    }

    cout << "\n\t\tAttendance Records:\n";
    cout << "\n\t\tDate\t\t\tMonth\t\t\tReg No\t\t\tName\t\t\tCourse\t\t\tAttendance\n";

    for (int i = 0; i < recordCount; i++)
    {
        setColor(15);
        cout << "\n\t\t" << attendanceRecords[i][0] << "\t\t\t"
             << attendanceRecords[i][1] << "\t\t\t"
             << attendanceRecords[i][2] << "\t\t\t"
             << attendanceRecords[i][3] << "\t\t\t"
             << attendanceRecords[i][4] << "\t\t\t"
             << attendanceRecords[i][5] << endl;
    }
    cout << "\n\t\tAttendance displayed successfully!";

    cout << "\n\n\t\tPress any key to return...\n";
    getch();

    return "";
}

int viewAttendanceSummary(string users[100][5], string attendanceRecords[100][6], int recordCount, string course)
{
    system("cls");
    printBanner();
    printProfessorMenu();

    cout << "\n\tAttendance Summary for the Course: " << course << endl;

    cout << "\n\tDate\t\t\tMonth\t\t\tReg No\t\t\tName\t\t\tCourse\t\t\tAttendance\n";

    bool found = false;

    for (int i = 0; i < recordCount; i++)
    {
        // Display records only for the specified course
        if (attendanceRecords[i][4] == course)
        {
            cout << "\t" << attendanceRecords[i][0] << "\t\t\t" << attendanceRecords[i][1] << "\t\t\t"
                 << attendanceRecords[i][2] << "\t\t\t" << attendanceRecords[i][3] << "\t\t\t"
                 << attendanceRecords[i][4] << "\t\t\t" << attendanceRecords[i][5] << endl;

            found = true;
        }
    }

    if (!found)
    {
        cout << "\n\tNo attendance records found for the course: " << course << "\n";
    }

    cout << "\n\tPress any key to continue...";
    getch();
    return 0;
}

int generateCourseSpecificReports(string users[100][5], string attendanceRecords[100][6], int recordCount, string course)
{
    system("cls");
    printBanner();
    printProfessorMenu();

    int totalPresent = 0;
    int totalAbsent = 0;
    int totalStudents = 0;

    cout << "\n\t\tGenerating Course-Specific Report for the Course: " << course << endl;
    cout << "\t\t------------------------------------------------\n";

    // Loop through all attendance records to gather data
    for (int i = 0; i < recordCount; i++)
    {
        if (attendanceRecords[i][4] == course) // Check if the record matches the course
        {
            totalStudents++;                    // Increment the number of students
            if (attendanceRecords[i][5] == "P") // Count present students
                totalPresent++;
            else if (attendanceRecords[i][5] == "A") // Count absent students
                totalAbsent++;
        }
    }

    // Display the report
    cout << "\n\t\tCourse: " << course << endl;
    cout << "\t\tTotal Students: " << totalStudents << endl;
    cout << "\t\tTotal Present: " << totalPresent << endl;
    cout << "\t\tTotal Absent: " << totalAbsent << endl;

    // Calculate and display attendance percentage
    if (totalStudents > 0)
    {
        float attendancePercentage = (float(totalPresent) / totalStudents) * 100;
        cout << "\t\tAttendance Percentage: " << attendancePercentage << "%" << endl;
    }
    else
    {
        cout << "\t\tNo attendance records found for this course.\n";
    }

    cout << "\n\t\tPress any key to continue...";
    getch();
    return 0;
}

int sendAttendanceAlerts(string users[100][5], string attendanceRecords[100][6], int recordCount, string course, int threshold)
{
    system("cls");
    printBanner();
    printProfessorMenu();

    cout << "\n\t\tSending Attendance Alerts for the Course: " << course << endl;
    cout << "\t\t-----------------------------------------------\n";

    bool alertSent = false;

    // Loop through all attendance records
    for (int i = 0; i < recordCount; i++)
    {
        if (attendanceRecords[i][4] == course) // Check if the record matches the course
        {
            string regNo = attendanceRecords[i][2];       // Registration No
            string studentName = attendanceRecords[i][3]; // Name
            string attendance = attendanceRecords[i][5];  // Attendance status

            // If the student's attendance is below the threshold
            if (attendance == "A")
            {
                cout << "\n\t\tAlert: " << studentName << " (" << regNo << ") has low attendance in " << course << ".\n";
                cout << "\t\tPlease notify the student to improve attendance.\n";
                alertSent = true;
            }
        }
    }

    if (!alertSent)
    {
        cout << "\n\t\tNo alerts needed for the course: " << course << "\n";
    }

    cout << "\n\t\tPress any key to return to the professor menu...";
    getch();
    return 0;
}

//--------------------------------------< STUDENT FUNCTIONALITIES >-----------------------------------------

int viewPersonalAttendanceRecords(string users[100][5], string attendanceRecords[100][6], int recordCount, string regNo)
{
    system("cls");
    printBanner();
    printStudentMenu();

    cout << "\n\tViewing Personal Attendance Records\n";
    cout << "\t--------------------------------------\n";

    bool found = false;

    // Loop through all attendance records and check for the student's registration number
    for (int i = 0; i < recordCount; i++)
    {
        if (attendanceRecords[i][2] == regNo) // Check if the record matches the student's regNo
        {
            cout << "\tDate: " << attendanceRecords[i][0] << "\tMonth: " << attendanceRecords[i][1] << "\t"
                 << "Course: " << attendanceRecords[i][4] << "\tAttendance: " << attendanceRecords[i][5] << endl;
            found = true;
        }
    }

    if (!found)
    {
        cout << "\n\tNo attendance records found for this student.\n";
    }

    cout << "\n\tPress any key to return to Student Menu...";
    getch();
    return 0;
}

int attendanceNotifications(string users[100][5], string attendanceRecords[100][6], int recordCount, string regNo, int threshold)
{
    system("cls");
    printBanner();
    printStudentMenu();

    cout << "\n\tAttendance Notifications\n";
    cout << "\t------------------------------\n";

    bool alertSent = false;

    // Loop through attendance records to check for the student's attendance
    for (int i = 0; i < recordCount; i++)
    {
        if (attendanceRecords[i][2] == regNo) // Check if the record matches the student's regNo
        {
            string course = attendanceRecords[i][4];     // Course name
            string attendance = attendanceRecords[i][5]; // Attendance status

            if (attendance == "A") // If the student was absent
            {
                alertSent = true;
                cout << "\n\tAlert: Your attendance in the course '" << course << "' is below the required threshold.\n";
                cout << "\tPlease make sure to attend the next classes.\n";
            }
        }
    }

    if (!alertSent)
    {
        cout << "\n\tNo attendance alerts at the moment.\n";
    }

    cout << "\n\tPress any key to return to Student Menu...";
    getch();
    return 0;
}

int checkAttendanceTrends(string users[100][5], string attendanceRecords[100][6], int recordCount, string regNo)
{
    system("cls");
    printBanner();
    printStudentMenu();

    cout << "\n\tChecking Attendance Trends\n";
    cout << "\t-------------------------------\n";

    int totalClasses = 0;
    int classesAttended = 0;

    // Loop through all attendance records for the student
    for (int i = 0; i < recordCount; i++)
    {
        if (attendanceRecords[i][2] == regNo) // Check if the record matches the student's regNo
        {
            totalClasses++;
            if (attendanceRecords[i][5] == "P") // Count the classes attended
                classesAttended++;
        }
    }

    // Calculate and display attendance percentage
    if (totalClasses > 0)
    {
        float attendancePercentage = (float(classesAttended) / totalClasses) * 100;
        cout << "\n\tTotal Classes Attended: " << classesAttended << "/" << totalClasses << endl;
        cout << "\tAttendance Percentage: " << attendancePercentage << "%" << endl;
    }
    else
    {
        cout << "\n\tNo attendance records available for this student.\n";
    }

    cout << "\n\tPress any key to return to Student Menu...";
    getch();
    return 0;
}

int accessAttendancePolicies(int thresholdForAttendance[100], int maxLeaves[100], int policyCount)
{
    system("cls");
    printBanner();
    printStudentMenu();

    cout << "\n\tAccessing Attendance Policies\n";
    cout << "\t----------------------------------\n";

    cout << "\tCurrent Attendance Policy: \n";
    cout << "\t1. Minimum Attendance Required: " << thresholdForAttendance[policyCount] << "%\n";
    cout << "\t2. Maximum Number of Leaves Allowed: " << maxLeaves[policyCount] << " leaves\n";

    cout << "\n\tPress any key to return to Student Menu...";
    getch();
    return 0;
}

//-------------------------------------------< FILE HANDLING >------------------------------------------------------

void storeUsers(string users[100][5], int &userCount)
{
    fstream file;
    file.open("users.txt", ios::out); // Open file for writing (overwrite mode)

    if (file.is_open())
    {
        for (int i = 0; i < userCount; i++)
        {
            if (users[i][0] != "")
            {
                file << users[i][0] << ","   // Registration No
                     << users[i][1] << ","   // Username
                     << users[i][2] << ","   // Password
                     << users[i][3] << ","   // Role
                     << users[i][4] << "\n"; // Course
            }
        }
    }

    file.close(); // Close file after writing
    cout << "\n\t User data successfully saved to file!\n";
}

void loadUsers(string users[100][5], int &userCount)
{
    userCount = 0;
    fstream userfile;

    userfile.open("users.txt", ios::in); // Ensure file name is consistent

    if (userfile.is_open())
    {
        string userline;
        while (getline(userfile, userline))
        {
            if (userline.empty()) // Skip empty lines
                continue;

            int currentField = 0;
            string temp = "";

            for (char ch : userline)
            {
                if (ch == ',' && currentField < 5) // Check for valid fields
                {
                    users[userCount][currentField] = temp;
                    currentField++;
                    temp = "";
                }
                else
                {
                    temp += ch;
                }
            }

            if (currentField < 5) // Assign the last field
            {
                users[userCount][currentField] = temp;
            }

            userCount++;
            if (userCount >= 100) // Prevent array overflow
            {
                cout << "User array is full." << endl;
                break;
            }
        }
        userfile.close();
    }
    else
    {
        cout << "Error: Unable to load data from file." << endl;
    }
}
