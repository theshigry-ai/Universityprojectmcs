#include <iostream>
//#include <fstream>
#include <iomanip>
//#include <cstring>
#include <string>
#include <ctime>
//#include <cstdlib>
//#include <cstdio>
using std::cin;
using std::cout;
using std::endl;
using std::string;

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
int findStdtIndex(int);
int findteacherIndex(int);

int totalstudent = 0;
int totalteacher = 0; // Added missing global variable
int totaladmin = 2 ;

// 1. Correctly define structural blueprints first
struct SubjectRecord {
    string subjectName;
    float marks;
    int key; // Unique key for the subject
    char attendance[30]; // 'P' for present, 'A' for absent
    bool isEnrolled; // Check flag to see if student has joined this subject
    bool hasmarked;
};

struct student {
    int id;
    int password;
    string name;
    //SubjectRecord attendance[3]; // Attendance record for the student
    SubjectRecord subjects[3]; // Array to hold up to 3 subjects for each student
};

struct teacher {
    int id;
    int password;
    string name;
    string subject; // Subject taught by the teacher
    int key; // Enrollment key for the subject
    bool verify;
    int day=0;
};

struct admin {
    int id;
    int password;
    string name;
};


// 2. Instantiate global database arrays using those structures
student stddb[10];
teacher teacherdb[10];
admin admindb[2]={
    {101,54321,"admin1"},
    {202,12345,"admin"}
}; 
student* ptrstd=stddb;
teacher* ptrteach=teacherdb;

int main() {
    int accounttype;
    do {
        cout<< "--------- Welcome to the University Management System -----" << endl;
        cout<< "1.student" << endl;
        cout<< "2.admin" << endl;
        cout<< "3.teacher" << endl;
        cout<< "4.exit" << endl;
        cout<< "Select your account type" << endl;
        cin>> accounttype;
        if (accounttype == 4) {
            cout << "exiting the program" << endl;
            return 0;
        }
    if(accounttype >= 1 && accounttype <= 3){
        cout << "----------------------------------------------------------------------------" << endl;
        cout<<"--------------------------------------------------------------------------" <<endl;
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
       }
    else {
        cout << "invalid input" << endl;}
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
          cin.ignore();
          getline(cin,stddb[totalstudent].name);
          cout << "enter student id" << endl;
          int stdid;
          cin >> stdid;
          cin.ignore();
          // checking the (uniqueness) of id
            for (int i = 0; i <= totalstudent; i++) {
                 if (stddb[i].id == stdid) {
                  cout << "id already exists" << endl;
                  cout << "Choose UNIQUE id" << endl;
                  return;
                  }
              }
            stddb[totalstudent].id = stdid;
            cout << "enter student password(only digits)" << endl;
            cin >> stddb[totalstudent].password;
            stdincrement();
            cout << "student account created successfully" << endl;
    } 
    else if (accounttype == 2) {
        cout<< "admin account creation is restricted to authorized personnel only." << endl;
        cout<< "please contact the system administrator for assistance." << endl;
        cout<<"-----------------------------------------------------------------------------";
        cout<<"-----------------------------------------------------------------------------";

     //   if (totaladmin >= 1) {
    //         cout << "maximum admin limit reached" << endl;
    //         return;
    //         }
    //     cout << "details for admin profile" << endl;
    //     cout << "enter admin name" << endl;
    //     cin    >> admindb[totaladmin].name;
    //     cout << "enter admin id" << endl;
    //     int admid;
    //     cin >> admid;
    //     for (int i = 0; i < totaladmin; i++) {
    //         if (admindb[i].id == admid) {
    //             cout << "id already exists" << endl;
    //             cout << "Choose UNIQUE id" << endl;
    //             return;
    //         }
    //     }
    //     admindb[totaladmin].id = admid;
    //     cout << "enter admin password(only digits)" << endl;
    //     cin >> admindb[totaladmin].password;
    //     adminincrement();
    //     cout << "admin account created successfully" << endl;
    } 
    else if (accounttype == 3) {
        if (totalteacher >= 10) {
            cout << "maximum teacher limit reached" << endl;
            return;
        }
        cout << "enter teacher name" << endl;
        cin.ignore();
        getline(cin, teacherdb[totalteacher].name);

        cout << "Enter Teacher Id" << endl;
        int tid;
        cin >> tid;

        for (int ib=0; ib < totalteacher; ib++) {
            if (teacherdb[ib].id == tid) {
                cout << "id already exists" << endl;
                return;
            }
        }

        teacherdb[totalteacher].id = tid;
        cout << "enter teacher password (only digits)" << endl;
        cin >> teacherdb[totalteacher].password;
        cin.ignore();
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
            if (stddb[i].id == id && stddb[i].password == password) {
                cout << "student account login successfully" << endl;
                stddashboard(i); // Pass the index of the student in the array
                return; // Break execution after finding a match
            }
        }
        cout << "Invalid student credentials." << endl;
        cout<<"contact admin "<<endl;
    }
    else if (accounttype == 2) {
        cout << "Enter admin credentials" << endl;
        cout << "enter id :" << endl;
        int id;
        cin >> id;
        cout << "enter password:" << endl;
        int password;
        cin >> password;

        for (int i = 0; i < totaladmin; i++) {
            if (admindb[i].id == id && admindb[i].password == password) {
                cout << "admin account login successfully" << endl;
                admindashboard(i); // Pass the index of the admin in the array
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
                     teacherdashboard(i);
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
//the admin increment function is commented out to restrict admin account creation to authorized personnel only.
// void adminincrement() {
//     if (totaladmin < 10) {
//         totaladmin++;
//     } else {
//         cout << "maximum admin limit reached" << endl;
//     }
// }

void stddashboard(int id) {
    int stdindex;
   stdindex = findStdtIndex(id);
    cout << "welcomeback to dashboard " << stddb[id].name << endl; // Updated to reference structural data array
    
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
            cout << "Student ID: " << stddb[stdindex].id << endl;
            cout << "Student Name: " << stddb[stdindex].name << endl;
            cout << "Enrolled Subjects: " << endl;
            for (int i = 0; i < 3; i++) {
                if (stddb[stdindex].subjects[i].isEnrolled) {
                    cout << "Subject: " << stddb[stdindex].subjects[i].subjectName ;
                        //<< ", Marks: " << stddb[id].subjects[i].marks
                         //<< ", Attendance: " << stddb[id].subjects[i].attendance << endl;
                }
            }
        }
        else if(choice == 2)
        {
            cout << "Marks view" << endl;
            viewmarks(stdindex);
        }
        else if(choice == 3)
        {
            cout << "Attendance functionality is not implemented yet." << endl;
            viewattendance(stdindex);
        }
        else if(choice == 4)
        {
            enrollclass(stdindex);
        }
        else if(choice == 5)
        {
            cout << "Events functionality is not implemented yet." << endl;
        }
    } while (choice != 6);
}
//teacher dashboard and admin dashboard functions can be implemented similarly, referencing the appropriate structural data arrays for teachers and admins.
void teacherdashboard(int tindex) {
    //int tindex;
    //tindex //= findteacherIndex(id);
    cout << "welcomeback to dashboard " << teacherdb[tindex].name << endl; // Updated to reference structural data array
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
            cout << "Teacher ID : " << teacherdb[tindex].id << endl;
            cout << "Teacher Name : " << teacherdb[tindex].name << endl;
            cout << "Course/Subject: " << teacherdb[tindex].subject << endl;
        }
        else if(choice == 2)
        {
            cout << "create a new course" << endl;
            createcourse(tindex);
        }
        else if(choice == 3)
        {
            cout << "upcoming classes  " << endl;
            upcomingclasses(tindex);
        }
        else if(choice == 4)
        {
            cout << "submit attendance" << endl;
            uploadattendance(tindex);
        }
        else if(choice == 5)
        {
            cout << "upload marks" << endl;
            uploadmarks(tindex);
        }
        else if(choice == 6)
        {
            cout << "logout Successfully" << endl;
        }
    } while (choice != 6);
}

//admin panel function
void admindashboard(int id) {
    cout << "welcomeback to Admindashboard " << admindb[id].name << endl; // Updated to reference structural data array
    int choice;
    do {
       cout << "1.load student data" << endl;
       cout << "2.load teacher data" << endl;
       cout << "3.No functionality available" << endl;
       cout << "4.logout" << endl;
       cin >> choice;
       if(choice == 1)
       {
         cout << "View student data "<< endl;
         if (totalstudent == 0) {
             cout << "No student data available." << endl;
         } 
         else {
            student* ptr1=stddb;
                cout <<"S.NO" <<"\t" << "Student ID " <<"\t"  << " Name " <<"\t" <<"password" << endl;
                for (int i = 0; i < totalstudent; i++) {
                    student* currentstd=ptr1+i;
                    cout << i + 1 << "\t" 
                    << currentstd->id << "\t" << currentstd->name << "\t" << currentstd->password << endl;
                     //more details can be added here as needed
                     }
                cout << "Total students: " << totalstudent << endl;
                cout << "------------------------------------------" << endl;
                cout<<"enter student serial number to edit details or 0 to go back"<<endl;
                int stdno;
                cin >> stdno;
                if(stdno > 0 && stdno <= totalstudent) {
                    student* targetstd=ptr1 + (stdno-1);
                     cout<< "1.modify student name" << endl;
                     cout << "2.reset student password" << endl;
                     int option;
                     cin >> option;
                    if(option == 1) {
                         cout << "Enter new name for student " << targetstd->name << ": ";
                         cin >> targetstd->name;
                         cout << "Student name updated successfully." << endl;
                         }
                     else if(option == 2) {
                         cout << "Enter new password for student " << targetstd->password << ": ";
                         cin >> targetstd->password;
                         cout << "Student password reset successfully." << endl;
                    } 
                    else {
                        cout << "Invalid choice." << endl;
                    }
                }
            }
        }//choice 1 ends here 
            
     else if(choice == 2)
        {
            cout << "View teacher data functionality is not implemented yet." << endl;
         // if(totalteacher==)
        }
        else if(choice == 3)
        {
            cout << "View attendance functionality is not implemented yet." << endl;
        }
    } while (choice != 4);
}

// Function to upload marks for a specific subject by a teacher
void uploadmarks(int c) {
    if (!teacherdb[c].verify) {
        cout << "Please create a course first." << endl;
        return;
    }

    cout << "Upload student marks" << endl;
    cout << "Enter key for your subject: ";
    int key;
    cin >> key;

    if (key == teacherdb[c].key) {
        cout << "Credentials verified: you can now upload marks" << endl;

        if (totalstudent == 0) {
            cout << "No students registered in the system yet." << endl;
            return;
        }

        bool found = false;
        for (int i = 0; i < totalstudent; i++) {
            for (int j = 0; j < 3; j++) {
                if ((ptrstd + i)->subjects[j].isEnrolled && (ptrstd + i)->subjects[j].key == key) {
                    cout << "Enter marks for student " << (ptrstd + i)->name << ": ";
                    cin >> (ptrstd + i)->subjects[j].marks;
                    (ptrstd + i)->subjects[j].hasmarked = true;
                    cout << "Marks uploaded successfully." << endl;
                    found = true;
                }
            }
        }

        if (!found) {
            cout << "None of the students have enrolled in this course yet." << endl;
        }
    } else {
        cout << "Wrong subject key, or trying to edit another teacher's subject marks." << endl;
    }
}
// Function to upload attendance for a specific subject by a teacher
void uploadattendance(int ind) { // Note: 'id' here is the teacher's array index
    cout << "Please Verify that this Course is Created By You\nEnter key you created for your subject:" << endl;
    int key;
    cin >> key;

    // Directly check the logged-in teacher at index 'id' (no outer loop needed)
    if (key == (ptrteach + ind)->key) {
        cout << "Credentials verified: you can now upload attendance" << endl;

        int day = (ptrteach + ind)->day;
        if (day >= 30) {
            cout << "Attendance limit reached (maximum 30 days)." << endl;
            return;
        }

        // Check through each student
        for (int k = 0; k < totalstudent; k++) {
            for (int j = 0; j < 3; j++) {
                if (stddb[k].subjects[j].key == key) {
                    char attend;
                    do {
                        cout << "Enter attendance for student " << stddb[k].name << " (Day " << (day + 1) << "):" << endl;
                        cout << "P for present and A for absent: ";
                        cin >> attend;

                        if (attend == 'P' || attend == 'A') {
                            (ptrstd + k)->subjects[j].attendance[day] = attend;
                            cout << "Attendance uploaded successfully" << endl;
                        } else {
                            cout << "Invalid input. Please enter 'P' for present or 'A' for absent." << endl;
                        }
                    } while (attend != 'P' && attend != 'A'); // Must be && (AND), not || (OR)
                }
            }
        }

        // Move to the next day after all enrolled students are marked
        (ptrteach + ind)->day++;
    } else {
        cout << "Invalid subject key" << endl;
    }
}

// Function to view marks for a specific subject by a student
void viewmarks(int index ) {
    cout << "---------MARK Function----------" << endl;
    cout<<"Enrolled sub \t MArks"<<endl;
      for (int j = 0; j < 3; j++) {
                if (stddb[index].subjects[j].isEnrolled == true) {
                    cout<<(ptrstd+index)->subjects[j].subjectName <<" \t\t ";
                   if(stddb[index].subjects[j].hasmarked==true){
                    cout<<(ptrstd+index)->subjects[j].marks;
                }else{
                    cout<<"none";
                }
                cout<<endl;
                       //stddb[index].subjects[j].subjectName = teacherdb[i].subject;
                      //stddb[index].subjects[j].key = teacherdb[i].key;
                       //stddb[index].subjects[j].isEnrolled = true;
                       //cout << "Enrollment successful in " << teacherdb[i].subject << endl;
                       //return;
                    }
            }


}

//function to view attendance for a specific subject by a student
void viewattendance(int ) {
    cout << "View attendance functionality is not implemented yet." << endl;
}
// Function to enroll a student in a class
void enrollclass(int idx) {
    cout << "dear "<<(ptrstd+idx)->name << ", you can enroll in a class at any time." << endl;

    // Display available classes with their subjects and keys
    for (int i = 0; i < totalteacher; i++) {
        cout<<(i+1) << " Teacher Name: " << teacherdb[i].name
             << ", Subject: " << teacherdb[i].subject << endl;
    }
    if (totalteacher == 0) {
        cout << "No courses available for enrollment Right NOw." << endl;
        cout<<"Please check back later."<<endl;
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
              if (stddb[idx].subjects[j].isEnrolled && stddb[idx].subjects[j].key == key) {
               cout << "You are already enrolled in this subject!" << endl;
                     return;
                   }  
                }

            for (int j = 0; j < 3; j++) {
                if (stddb[idx].subjects[j].isEnrolled == false) {
                    stddb[idx].subjects[j].subjectName = teacherdb[i].subject; 
                       stddb[idx].subjects[j].key = teacherdb[i].key;
                       stddb[idx].subjects[j].isEnrolled = true;
                       cout << "Enrollment successful in " << teacherdb[i].subject << endl;
                       return;
                    }
            }

            cout << "Error: Maximum slots reached" << endl;
            return;
        }
        else{
            cout<<"key not match with "<<(ptrteach+i)->subject<<endl;
            cout<<"matching under processing"<<endl;
        }
    }


}

//to add upcoming class

void upcomingclasses(int id) {
    cout << "Upcoming classes functionality is not implemented yet." << endl;
}
//function to create new coursess
void createcourse(int indax) {
    cout << "respectful teacher, you can create a new course here." << endl;
    cout<<"one teacher can only create one course:"<<endl;
    if(((ptrteach+indax)->verify)){
        cout<<"you already created a course "<<endl;
        return;
        }
        else{
    cout<<"Enter Subject name:"<<endl;
    cin.ignore();
    getline(cin,(ptrteach+indax)->subject);

    cout<<"Create Course Enroll Key:"<<endl;
    cin>>(ptrteach+indax)->key;
    cin.ignore();
    cout<<"Course Create Successfully;"<<endl;
    (ptrteach+indax)->verify=true ;
    return;
}
}
int findStdtIndex(int targetId) {
    for (int i = 0; i < totalstudent; i++) {
        if ((ptrstd + i)->id == targetId) {
            return i; // Found! Sends back the exact array index (0, 1, 2...)
        }
    }
    return -1; // Not found (always check for -1 before using the index)
}

int findteacherIndex(int a){
    for (int i = 0; i < totalteacher; i++) {
        if ((ptrteach + i)->id == a) {
            return i; // Found! Sends back the exact array index (0, 1, 2...)
        }
    }
    return -1; // Not found (always check for -1 before using the index)
}
