#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <string>
#include <ctime>
#include <cstdlib>
#include <cstdio>
using namespace std;

void signup(int);
void login(int);
void stdincrement();
void teacherincrement();
void adminincrement();
void stddashboard(int);
void teacherdashboard(int);
void admindashboard(int);
void uploadmarks(int);
void uploadattendance(int);
void viewmarks(int);
void viewattendance(int);
void enrollclass(int);
void upcomingclasses(int);
void createcourse(int);
int totalstudent = 0;
int totalteacher = 0; // Added missing global variable
int totaladmin = 0;

// 1. Correctly define structural blueprints first
struct SubjectRecord {
    string subjectName;
    float marks;
    int key; // Unique key for the subject
    int attendance;
    bool isEnrolled; // Check flag to see if student has joined this subject
};

struct student {
    int id;
    int password;
    string name;
    SubjectRecord subjects[3]; // Array to hold up to 3 subjects for each student
};

struct teacher {
    int id;
    int password;
    string name;
    string subject; // Subject taught by the teacher
    int key; // Enrollment key for the subject
};

struct admin {
    int id;
    int password;
    string name;
};


// 2. Instantiate global database arrays using those structures
student studentdb[10];
teacher teacherdb[10];
admin admindb[10];

int main() {
    int accounttype;
    do {
        std::cout << "--------- Welcome to the University Management System -----" << endl;
        cout << "1.student" << endl;
        cout << "2.admin" << endl;
        cout << "3.teacher" << endl;
        cout << "4.exit" << endl;
        cout << "Select your account type" << endl;
        cin >> accounttype;
        if (accounttype == 4) {
            cout << "exiting the program" << endl;
            return 0;
        }

        cout << "------------------------------------------" << endl;
        cout << "login or create new account" << endl;
        cout << "1.login" << endl;
        cout << "2.create new account" << endl;

        int logintype;
        cin >> logintype;
        if (logintype == 1) {
            login(accounttype); 
        }
        else if (logintype == 2) {
            signup(accounttype); 
        }
        else {
            cout << "invalid input" << endl;
        }
    } while (accounttype != 4);
    
    return 0;
}

// Function to handle user signup based on account type
void signup(int accounttype) {
    cout << "------join now------" << endl;
    if (accounttype == 1) {
        if (totalstudent >= 10) {
            cout << "maximum student limit reached" << endl;
            return;
        }
        cout << "details for student profile" << endl;
        cout << "enter student name" << endl;
        cin >> studentdb[totalstudent].name;
        cout << "enter student id" << endl;
        int stdid;
        cin >> stdid;
        for (int i = 0; i < totalstudent; i++) {
            if (studentdb[i].id == stdid) {
                cout << "id already exists" << endl;
                cout << "Choose UNIQUE id" << endl;
                return;
            }
        }
        studentdb[totalstudent].id = stdid;
        cout << "enter student password(only digits)" << endl;
        cin >> studentdb[totalstudent].password;
        stdincrement();
        cout << "student account created successfully" << endl;
    } else if (accounttype == 2) {
        if (totaladmin >= 10) {
            cout << "maximum admin limit reached" << endl;
            return;
        }
        cout << "details for admin profile" << endl;
        cout << "enter admin name" << endl;
        cin >> admindb[totaladmin].name;
        cout << "enter admin id" << endl;
        int admid;
        cin >> admid;
        for (int i = 0; i < totaladmin; i++) {
            if (admindb[i].id == admid) {
                cout << "id already exists" << endl;
                cout << "Choose UNIQUE id" << endl;
                return;
            }
        }
        admindb[totaladmin].id = admid;
        cout << "enter admin password(only digits)" << endl;
        cin >> admindb[totaladmin].password;
        adminincrement();
        cout << "admin account created successfully" << endl;
    } else if (accounttype == 3) {
        if (totalteacher >= 10) {
            cout << "maximum teacher limit reached" << endl;
            return;
        }
        cout << "details for teacher profile" << endl;
        cout << "enter teacher name" << endl;
        cin >> teacherdb[totalteacher].name;
        cout << "enter subject name" << endl;
        cin >> teacherdb[totalteacher].subject;
        cout << "enter subject key" << endl;
        cin >> teacherdb[totalteacher].key;
        cout << "enter teacher id" << endl;
        int tid;
        cin >> tid;
        for (int i = 0; i < totalteacher; i++) {
            if (teacherdb[i].id == tid) {
                cout << "id already exists" << endl;
                return;
            }
        }
        teacherdb[totalteacher].id = tid;
        cout << "enter teacher password(only digits)" << endl;
        cin >> teacherdb[totalteacher].password;
        teacherincrement();
        cout << "teacher account created successfully" << endl;
    }
}

void login(int accounttype) {
    if (accounttype == 1) {
        cout << "Enter student credentials" << endl;
        cout << "enter id" << endl;
        int id;
        cin >> id;
        cout << "enter password" << endl;
        int password;
        cin >> password;

        for (int i = 0; i < totalstudent; i++) {
            // Updated condition to pull fields directly from the student structural array
            if (studentdb[i].id == id && studentdb[i].password == password) {
                cout << "student account login successfully" << endl;
                stddashboard(id);
                return; // Break execution after finding a match
            }
        }
        cout << "Invalid student credentials." << endl;
    }
    else if (accounttype == 2) {
        cout << "Enter admin credentials" << endl;
        cout << "enter id" << endl;
        int id;
        cin >> id;
        cout << "enter password" << endl;
        int password;
        cin >> password;

        for (int i = 0; i < totaladmin; i++) {
            if (admindb[i].id == id && admindb[i].password == password) {
                cout << "admin account login successfully" << endl;
                admindashboard(id);
                return;
            }
        }
        cout << "Invalid admin credentials." << endl;
    }
    else if (accounttype == 3) {
        cout << "Enter teacher credentials" << endl;
        cout << "enter id" << endl;
        int id;
        cin >> id;
        cout << "enter password" << endl;
        int password;
        cin >> password;

        for (int i = 0; i < totalteacher; i++) {
            if (teacherdb[i].id == id && teacherdb[i].password == password) {
                cout << "teacher account login successfully" << endl;
                teacherdashboard(id);
                return;
            }
        }
        cout << "Invalid teacher credentials." << endl;
    }
}

void stdincrement() {
    if (totalstudent < 10) {
        totalstudent++; 
    } else {
        cout << "maximum student limit reached" << endl;
    }
}

void teacherincrement() {
    if (totalteacher < 10) {
        totalteacher++; 
    } else {
        cout << "maximum limit reached" << endl;
    }
}

void adminincrement() {
    if (totaladmin < 10) {
        totaladmin++;
    } else {
        cout << "maximum admin limit reached" << endl;
    }
}

void stddashboard(int id) {
    cout << "welcomeback to dashboard " << studentdb[id].name << endl; // Updated to reference structural data array
    int choice;
    do {
        cout <<"1.view profile" << endl;
        cout <<"2.view marks" << endl;
        cout<<"3.view attendance" << endl;
        cout<<"4.enroll in class" << endl;
        cout<<"5.events" << endl;
        cout << "6.logout" << endl;
        cin >> choice;
        if(choice == 1)
        {
            cout << "Student ID: " << studentdb[id].id << endl;
            cout << "Student Name: " << studentdb[id].name << endl;
        }
        else if(choice == 2)
        {
            cout << "Marks view" << endl;
            viewmarks(id);
        }
        else if(choice == 3)
        {
            cout << "Attendance functionality is not implemented yet." << endl;
            viewattendance(id);
        }
        else if(choice == 4)
        {
            enrollclass(id);
        }
        else if(choice == 5)
        {
            cout << "Events functionality is not implemented yet." << endl;
        }
    } while (choice != 6);
}
//teacher dashboard and admin dashboard functions can be implemented similarly, referencing the appropriate structural data arrays for teachers and admins.
void teacherdashboard(int id) {
    cout << "welcomeback to dashboard " << teacherdb[id].name << endl; // Updated to reference structural data array
    int choice;
    do {
        cout << "1.view profile" << endl;
        cout << "2.create course" << endl;
        cout << "3.Upcoming classes" << endl;
        cout << "4.Submit attendance" << endl;
        cout<<"5.upload marks" << endl;
        cout << "6.logout" << endl;
        cin >> choice;
        if(choice == 1)
        {
            cout << "Teacher ID: " << teacherdb[id].id << endl;
            cout << "Teacher Name: " << teacherdb[id].name << endl;
        }
        else if(choice == 2)
        {
            cout << "create a new course" << endl;
            createcourse(id);
        }
        else if(choice == 3)
        {
            cout << "upcoming classes  " << endl;
            upcomingclasses(id);
        }
        else if(choice == 4)
        {
            cout << "submit attendance" << endl;
            uploadattendance(id);
        }
        else if(choice == 5)
        {
            cout << "upload marks" << endl;
            uploadmarks(id);
        }
        else if(choice == 6)
        {
            cout << "logout Successfully" << endl;
        }
    } while (choice != 6);
}

//admin panel function
void admindashboard(int id) {
    cout << "welcomeback to dashboard " << admindb[id].name << endl; // Updated to reference structural data array
    int choice;
    do {
        cout << "1.view profile" << endl;
        cout << "2.view classes" << endl;
        cout << "3.view attendance" << endl;
        cout << "4.logout" << endl;
        cin >> choice;
        if(choice == 1)
        {
            cout << "Admin ID: " << admindb[id].id << endl;
            cout << "Admin Name: " << admindb[id].name << endl;
        }
        else if(choice == 2)
        {
            cout << "View classes functionality is not implemented yet." << endl;
        }
        else if(choice == 3)
        {
            cout << "View attendance functionality is not implemented yet." << endl;
        }
    } while (choice != 4);
}
// Function to upload marks for a specific subject by a teacher
void uploadmarks(int teacherid) {
    cout << "enter subject key to upload marks for:" << endl;
    int key;
    cin >> key;
    // if()
}
void uploadattendance(int teacherid) {
    cout << "Upload attendance functionality is not implemented yet." << endl;
}

void viewmarks(int ) {
    cout << "View marks functionality is not implemented yet." << endl;
}
void viewattendance(int ) {
    cout << "View attendance functionality is not implemented yet." << endl;
}
// Function to enroll a student in a class
void enrollclass(int id) {
    cout << "dear student, you can enroll in a class at any time." << endl;

    // Display available classes with their subjects and keys
    for (int i = 0; i < totalteacher; i++) {
        cout << "Teacher Name: " << teacherdb[i].name
             << ", Subject: " << teacherdb[i].subject << endl;
    }

    if (totalteacher == 0) {
        cout << "No teachers available for enrollment." << endl;
        return;
    }

    cout << "Enter the subject key of the class you want to enroll in: ";
    int key;
    cin >> key;

    for (int i = 0; i < totalteacher; i++) {
        if (teacherdb[i].key == key) {
            cout << "key matched with  " << teacherdb[i].subject
                 << " taught by " << teacherdb[i].name << endl;

            for (int j = 0; j < 3; j++) {
                if (studentdb[id].subjects[j].isEnrolled == false) {
                    studentdb[id].subjects[j].subjectName = teacherdb[i].subject;
                    studentdb[id].subjects[j].key = teacherdb[i].key;
                    studentdb[id].subjects[j].isEnrolled = true;
                    cout << "Enrollment successful in " << teacherdb[i].subject << endl;
                    return;
                }
            }

            cout << "Error: Maximum slots reached" << endl;
            return;
        }
        else {
            cout << "key not matched with " << teacherdb[i].subject << endl;
        }
    }

}
void upcomingclasses(int id) {
    cout << "Upcoming classes functionality is not implemented yet." << endl;
}
void createcourse(int teacherid) {
    cout << "respectful teacher, you can create a new course here." << endl;
}
