#include<iostream>//Iostream Header File
#include<fstream>// Fstream Header File
#include<iomanip> //Manipulator Header File
#include<cstring> //String Header File
 //C#onsole Input Output Header File
#include<time.h> // Getting Current Date & Time 
#include<stdlib.h>//Standard Library For Various Functionalites
#include<stdio.h>//For Remove() & Rename()
using namespace std; //Using standard Namespace  called std
void newstudent(int);
void newadmin(int );
void newteacher(int);
void login(int);

int main(){
   int totalstudent;
   cout<< "--------- well come to the University mangement system-----"<<endl;
   cout<<"1.student"<<endl;
   cout<<"2.admin"<<endl;
   cout<<"3.teacher"<<endl;
cout<<"selct your account type"<<endl;//account type will select by uder from here
int accounttype;
cin >> accounttype;
//switch statement will execute account type based on uder selection
switch(accounttype){
    case 1:
    cout<<"login or create new account"<<endl;
    cout<<"1.login"<<endl;
    cout<<"2.create new account"<<endl;
    int loginmethod;
    cin>>loginmethod;
if(loginmethod==1){
    login(accounttype);
}
else if(loginmethod==2){
    newstudent(accounttype);
}
else{
    cout<<"invalid input"<<endl;
}

    break;
    case 2:
    cout<<"login or create new account"<<endl;
    cout<<"1.login"<<endl;
    cout<<"2.create new account"<<endl;
    break;
    case 3:
    cout<<"login or create new account"<<endl;
    cout<<"1.login"<<endl;
    cout<<"2.create new account"<<endl;
    break;
    default:
    cout<<"invalid account type"<<endl;
}

}