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
int totaladmin = 2 ;

// 1. Correctly define structural blueprints first
struct SubjectRecord {
    string subjectName;
    float marks;
    int key; // Unique key for the subject
    char attendance; // 'P' for present, 'A' for absent
    bool isEnrolled; // Check flag to see if student has joined this subject
};

struct student {
    int id;
    int password;
    string name;
    SubjectRecord attendance[3]; // Attendance record for the student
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
admin admindb[2]={
    {101,54321,"admin1"},
    {202,12345,"admin"}
};

int main() {
    int accounttype;
    do {
        cout << "--------- Welcome to the University Management System -----" << endl;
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
    if(accounttype <=4){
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
          cin >> studentdb[totalstudent].name;
          cout << "enter student id" << endl;
          int stdid;
          cin >> stdid;
          // checking the uniqueness of id
            for (int i = 0; i <= totalstudent; i++) {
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
                 //check for teacher limit reached or nottt
                 if (totalteacher >= 10) {
                     cout << "maximum teacher limit reached" << endl;
                     return;
                    }
              cout << "enter teacher name" << endl;
              cin>> teacherdb[totalteacher].name; // Use getline to read the full name
              cout << "enter subject name" << endl;
              cin>> teacherdb[totalteacher].subject; 
              cout << "enter teacher id" << endl;
              int tid;
              cin >> tid;
              cout << "enter subject key" << endl;
              // cin >> teacherdb[totalteacher].key;
              int tempkey;
              cin >> tempkey;
              for (int i = 0; i < totalteacher; i++) {
                     if (teacherdb[i].key == tempkey) {
                          cout << "key already exists" << endl;
                          cout << "Choose UNIQUE key" << endl;
                        return;}
                      // else {
                       //teacherdb[totalteacher].key = tempkey;
                       // }
                     if (teacherdb[i].id == tid) {
                         cout << "id already exists" << endl;
                         return;
                        }
                      //else {
                       //   teacherdb[totalteacher].key = tid;
                       //  }
                 }
    
          teacherdb[totalteacher].id = tid;
          teacherdb[totalteacher].key = tempkey;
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
            cout << "Enrolled Subjects: " << endl;
            for (int i = 0; i < 3; i++) {
                if (studentdb[id].subjects[i].isEnrolled) {
                    cout << "Subject: " << studentdb[id].subjects[i].subjectName ;
                        //<< ", Marks: " << studentdb[id].subjects[i].marks
                         //<< ", Attendance: " << studentdb[id].subjects[i].attendance << endl;
                }
            }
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
            cout << "Subject: " << teacherdb[id].subject << endl;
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
            student* ptr1=studentdb;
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
           // if(totalteacher==0)
        }
        else if(choice == 3)
        {
            cout << "View attendance functionality is not implemented yet." << endl;
        }
    } while (choice != 4);
}

// Function to upload marks for a specific subject by a teacher
void uploadmarks(int id) {
    cout << "enter subject key to upload marks for:" << endl;
    int key;
    cin >> key;
    if(key==teacherdb[id].key){
    cout << "credentials verified: you can now upload marks" << endl;
     //check trough each student 
       for(int i=0;i<totalstudent;i++){
               for(int j=0;j<3;j++){
                      if(studentdb[i].subjects[j].key==key){
                          cout<<"enter marks for student "<<studentdb[i].name<<endl;
                          cin>>studentdb[i].subjects[j].marks;
                          cout<<"marks uploaded successfully"<<endl;
                        }
                      }   
         }
      }
}
// Function to upload attendance for a specific subject by a teacher
void uploadattendance(int id) {
    cout << "enter subject key to upload attendance for:" << endl;
    int key;
    cin >> key;
    for(int i=0;i<totalteacher;i++){
       if(id==teacherdb[i].id){
        if(key==teacherdb[i].key){
         cout << "credentials verified: you can now upload attendance" << endl;
           //check trough each student 
           for(int k=0;k<totalstudent;k++){
               for(int j=0;j<3;j++){
                  if(studentdb[k].subjects[j].key==key){
                          cout<<"enter attendance for student "<<studentdb[k].name<<endl;
                          cout<<"P for present and A for absent"<<endl;
                          char attendance;
                          cin >> attendance;
                          if(attendance == 'P' || attendance == 'A') {
                              studentdb[k].subjects[j].attendance = attendance;
                              cout << "attendance uploaded successfully" << endl;
                             } else {
                                 cout << "Invalid input. Please enter 'P' for present or 'A' for absent." << endl;
                               }
                        }
               }
           }
         } else {
             cout << "invalid subject key" << endl;
            }
        }
    }
}

// Function to view marks for a specific subject by a student
void viewmarks(int ) {
    cout << "View marks functionality is not implemented yet." << endl;
}

//function to view attendance for a specific subject by a student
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

//to add upcoming class

void upcomingclasses(int id) {
    cout << "Upcoming classes functionality is not implemented yet." << endl;
}
//function to create new coursess
void createcourse(int teacherid) {
    cout << "respectful teacher, you can create a new course here." << endl;
}
