#include <iostream>
#include <string>
#include <sstream>
#include <limits>
using namespace std;

const int MAX_STUDENTS = 100;
const int MAX_SUBJECTS = 5;

const string ADMIN_USER = "admin";
const string ADMIN_PASS = "admin123";

// ================= INPUT FUNCTIONS =================

int getNumber(string message, int min, int max)
{
string input;
int number;
char extra;

while (true)  
{  
    cout << message;  
    getline(cin, input);  

    stringstream ss(input);  

    if (ss >> number && !(ss >> extra) &&  
        number >= min && number <= max)  
    {  
        return number;  
    }  

    cout << "Invalid input! Try again.\n";  
}

}

string getText(string message)
{
string value;

while (true)  
{  
    cout << message;  
    getline(cin, value);  

    if (value.find_first_not_of(" \t") != string::npos)  
        return value;  

    cout << "Input cannot be empty!\n";  
}

}

// ================= PERSON CLASS =================

class Person
{
private:
string name;
int rollNo;
string semester;

public:

Person()  
{  
    name = "";  
    rollNo = 0;  
    semester = "";  
}  

Person(string n, int r, string s)  
{  
    name = n;  
    rollNo = r;  
    semester = s;  
}  

int getRollNo() const  
{  
    return rollNo;  
}  

void setDetails(string n, string s)  
{  
    name = n;  
    semester = s;  
}  

virtual void displayInfo() const  
{  
    cout << "\nStudent Name : " << name;  
    cout << "\nRoll Number  : " << rollNo;  
    cout << "\nSemester     : " << semester;  
}  

virtual ~Person() {}

};

// ================= STUDENT CLASS =================

class Student : public Person
{
private:
string subjects[MAX_SUBJECTS];
int marks[MAX_SUBJECTS];
string password;

public:

Student() : Person()  
{  
    password = "";  

    for (int i = 0; i < MAX_SUBJECTS; i++)  
    {  
        subjects[i] = "";  
        marks[i] = 0;  
    }  
}  

Student(string n, int r, string s, string p)  
    : Person(n, r, s)  
{  
    password = p;  

    for (int i = 0; i < MAX_SUBJECTS; i++)  
    {  
        subjects[i] = "";  
        marks[i] = 0;  
    }  
}  

void setPassword(string p)  
{  
    password = p;  
}  

bool checkPassword(string p) const  
{  
    return password == p;  
}  

void enterSubjects()  
{  
    for (int i = 0; i < MAX_SUBJECTS; i++)  
    {  
        cout << "\nSubject " << i + 1 << endl;  

        subjects[i] = getText("Enter Subject Name: ");  

        marks[i] = getNumber(  
            "Enter Marks (0-100): ", 0, 100);  
    }  
}  

int calculateTotal() const  
{  
    int total = 0;  

    for (int i = 0; i < MAX_SUBJECTS; i++)  
    {  
        total += marks[i];  
    }  

    return total;  
}  

float calculatePercentage() const  
{  
    return calculateTotal() / 5.0;  
}  

bool isPass() const  
{  
    if (calculatePercentage() < 50)  
        return false;  

    for (int i = 0; i < MAX_SUBJECTS; i++)  
    {  
        if (marks[i] < 33)  
            return false;  
    }  

    return true;  
}  

string calculateGrade() const  
{  
    if (!isPass())  
        return "F";  

    float p = calculatePercentage();  

    if (p >= 90)  
        return "A+";  
    else if (p >= 80)  
        return "A";  
    else if (p >= 70)  
        return "B";  
    else if (p >= 60)  
        return "C";  
    else  
        return "D";  
}  

void displayInfo() const override  
{  
    Person::displayInfo();  

    cout << "\nTotal Marks : "  
         << calculateTotal() << "/500";  

    cout << "\nPercentage  : "  
         << calculatePercentage() << "%";  

    cout << "\nGrade       : "  
         << calculateGrade();  

    cout << "\nResult      : "  
         << (isPass() ? "PASS" : "FAIL");  
}  

void displayReportCard() const  
{  
    cout << "\n========================================";  
    cout << "\n           STUDENT REPORT CARD";  
    cout << "\n========================================";  

    Person::displayInfo();  

    cout << "\n----------------------------------------";  
    cout << "\nSubject Name\t\tMarks";  
    cout << "\n----------------------------------------";  

    for (int i = 0; i < MAX_SUBJECTS; i++)  
    {  
        cout << "\n" << subjects[i]  
             << "\t\t\t" << marks[i];  
    }  

    cout << "\n----------------------------------------";  

    cout << "\nTotal Marks : "  
         << calculateTotal() << "/500";  

    cout << "\nPercentage  : "  
         << calculatePercentage() << "%";  

    cout << "\nGrade       : "  
         << calculateGrade();  

    cout << "\nResult      : "  
         << (isPass() ? "PASS" : "FAIL");  

    cout << "\n========================================\n";  
}  

void updateStudent()  
{  
    string name, semester, newPassword;  

    cout << "\nUpdate Student Details\n";  

    name = getText("Enter Student Name: ");  
    semester = getText("Enter Semester: ");  

    setDetails(name, semester);  

    cout << "\nEnter New Password: ";  
    newPassword = getText("");  

    setPassword(newPassword);  

    cout << "\nUpdate Subject Details:\n";  
    enterSubjects();  

    cout << "\nRecord Updated Successfully!\n";  
}

};

// ================= REPORT CARD SYSTEM =================

class ReportCardSystem
{
private:
Student students[MAX_STUDENTS];
int count;

int findStudent(int roll)  
{  
    for (int i = 0; i < count; i++)  
    {  
        if (students[i].getRollNo() == roll)  
            return i;  
    }  

    return -1;  
}

public:

ReportCardSystem()  
{  
    count = 0;  
}  

// ADMIN LOGIN  

bool adminLogin()  
{  
    string username, password;  

    cout << "\n========== ADMIN LOGIN ==========\n";  

    username = getText("Enter Username: ");  
    password = getText("Enter Password: ");  

    if (username == ADMIN_USER &&  
        password == ADMIN_PASS)  
    {  
        cout << "\nAdmin Login Successful!\n";  
        return true;  
    }  

    cout << "\nInvalid Admin Credentials!\n";  
    return false;  
}  

// STUDENT LOGIN  

int studentLogin()  
{  
    int roll;  
    string password;  

    cout << "\n========== STUDENT LOGIN ==========\n";  

    roll = getNumber("Enter Roll Number: ", 1,  
                     numeric_limits<int>::max());  

    password = getText("Enter Password: ");  

    int index = findStudent(roll);  

    if (index != -1 && students[index].checkPassword(password))  
    {  
        cout << "\nStudent Login Successful!\n";  
        return index;  
    }  

    cout << "\nInvalid Roll Number or Password!\n";  
    return -1;  
}  

// ADD STUDENT  

void addStudent()  
{  
    if (count >= MAX_STUDENTS)  
    {  
        cout << "\nStudent Limit Reached!\n";  
        return;  
    }  

    string name, semester, password;  
    int roll;  

    cout << "\nEnter Student Details\n";  

    name = getText("Enter Name: ");  

    roll = getNumber("Enter Roll Number: ", 1,  
                     numeric_limits<int>::max());  

    if (findStudent(roll) != -1)  
    {  
        cout << "\nRoll Number Already Exists!\n";  
        return;  
    }  

    semester = getText("Enter Semester: ");  
    password = getText("Set Student Password: ");  

    Student temp(name, roll, semester, password);  

    cout << "\nEnter Subject Details:\n";  
    temp.enterSubjects();  

    students[count] = temp;  
    count++;  

    cout << "\nStudent Added Successfully!\n";  
}  

// DISPLAY ALL STUDENTS  

void displayAllStudents()  
{  
    if (count == 0)  
    {  
        cout << "\nNo Student Records Found!\n";  
        return;  
    }  

    for (int i = 0; i < count; i++)  
    {  
        cout << "\n---------- Student "  
             << i + 1 << " ----------";  

        Person *ptr = &students[i];  
        ptr->displayInfo();  

        cout << "\n--------------------------------\n";  
    }  
}  

// SEARCH STUDENT  

void searchStudent()  
{  
    int roll = getNumber("Enter Roll Number: ", 1,  
                         numeric_limits<int>::max());  

    int index = findStudent(roll);  

    if (index == -1)  
        cout << "\nStudent Not Found!\n";  
    else  
        students[index].displayReportCard();  
}  

// UPDATE STUDENT  

void updateStudent()  
{  
    int roll = getNumber("Enter Roll Number to Update: ", 1,  
                         numeric_limits<int>::max());  

    int index = findStudent(roll);  

    if (index == -1)  
        cout << "\nStudent Not Found!\n";  
    else  
        students[index].updateStudent();  
}  

// DELETE STUDENT  

void deleteStudent()  
{  
    int roll = getNumber("Enter Roll Number to Delete: ", 1,  
                         numeric_limits<int>::max());  

    int index = findStudent(roll);  

    if (index == -1)  
    {  
        cout << "\nStudent Not Found!\n";  
        return;  
    }  

    for (int i = index; i < count - 1; i++)  
    {  
        students[i] = students[i + 1];  
    }  

    count--;  

    cout << "\nStudent Deleted Successfully!\n";  
}  

// GENERATE REPORT CARD  

void generateReportCard()  
{  
    int roll = getNumber("Enter Roll Number: ", 1,  
                         numeric_limits<int>::max());  

    int index = findStudent(roll);  

    if (index == -1)  
        cout << "\nStudent Not Found!\n";  
    else  
        students[index].displayReportCard();  
}  

// STUDENT MENU  

void studentMenu(int index)  
{  
    int choice;  

    do  
    {  
        cout << "\n========== STUDENT DASHBOARD ==========";  
        cout << "\n1. View My Details";  
        cout << "\n2. View My Report Card";  
        cout << "\n3. Logout";  
        cout << "\n=======================================\n";  

        choice = getNumber("Enter Your Choice: ", 1, 3);  

        switch (choice)  
        {  
            case 1:  
                students[index].displayInfo();  
                cout << endl;  
                break;  

            case 2:  
                students[index].displayReportCard();  
                break;  

            case 3:  
                cout << "\nStudent Logged Out Successfully!\n";  
                break;  
        }  

    } while (choice != 3);  
}  

// ADMIN MENU  

void adminMenu()  
{  
    int choice;  

    do  
    {  
        cout << "\n========== ADMIN DASHBOARD ==========";  
        cout << "\n1. Add Student";  
        cout << "\n2. Display All Students";  
        cout << "\n3. Search Student";  
        cout << "\n4. Update Student";  
        cout << "\n5. Delete Student";  
        cout << "\n6. Generate Report Card";  
        cout << "\n7. Logout";  
        cout << "\n=====================================\n";  

        choice = getNumber("Enter Your Choice: ", 1, 7);  

        switch (choice)  
        {  
            case 1:  
                addStudent();  
                break;  

            case 2:  
                displayAllStudents();  
                break;  

            case 3:  
                searchStudent();  
                break;  

            case 4:  
                updateStudent();  
                break;  

            case 5:  
                deleteStudent();  
                break;  

            case 6:  
                generateReportCard();  
                break;  

            case 7:  
                cout << "\nAdmin Logged Out Successfully!\n";  
                break;  
        }  

    } while (choice != 7);  
}  

// MAIN LOGIN MENU  

void mainMenu()  
{  
    int choice;  

    do  
    {  
        cout << "\n\n======================================";  
        cout << "\n       STUDENT REPORT CARD SYSTEM";  
        cout << "\n======================================";  

        cout << "\n1. Admin Login";  
        cout << "\n2. Student Login";  
        cout << "\n3. Exit";  

        cout << "\n======================================\n";  

        choice = getNumber("Enter Your Choice: ", 1, 3);  

        switch (choice)  
        {  
            case 1:  
                if (adminLogin())  
                    adminMenu();  
                break;  

            case 2:  
            {  
                int index = studentLogin();  

                if (index != -1)  
                    studentMenu(index);  

                break;  
            }  

            case 3:  
                cout << "\nThank You! Program Closed.\n";  
                break;  
        }  

    } while (choice != 3);  
}

};

// ================= MAIN FUNCTION =================

int main()
{
ReportCardSystem system;

system.mainMenu();  

return 0;
}