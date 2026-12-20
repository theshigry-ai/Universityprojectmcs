# Universityproject
Universityproject

important instruction and Notes:

imp:
..Admin accoount details:
..name:admin1
..passwowrd:54321
>> admins ka change any details of student and teacher in case of any mistake..

..>>>>login aur create new account add kar dia ha
hum na techer student aur admi ka lia alag alag sturcte lia ha taki different type ka user ka data alag alag rakha ja saka.

>>hum na enroll course ka option create kia ha , techer course create kr sakta ha max 1 course , aur student max threee availble coure ma enroll ho sakta ha...... techer course bnate waqt us ka name set karega jo student dashboeard pr show hoga aur student ko us ma enroll ho na ka lia us key ko use karna hoga .... isko hum relketional datbase ka zariya student ka db ma aur subject record db ma donon ma store kareng ga.

>>>>>>-----teacher record not updating bug fixed -----
bug found as on teacher dashbord subject he creatd not showing-----
finally that bug also removed-------



.>>>>>using piontere a modification in name and password of tudetn added in admin dashboard(18-december---12pm)

.>>>attendace uploade function added-

>>>Marks view and upload for Both teacher and student is added 





























cout << "enter subject name" << endl;
              cin>> teacherdb[totalteacher].subject; 

              cout << "Enter Subject Key" << endl;
              //cin >> teacherdb[totalteacher].key;
              int tempkey;
              cin >> tempkey;
              for (int i = 0; i < totalteacher; i++) {
                     if (teacherdb[i].key == tempkey) {
                          cout << "key already exists" << endl;
                          cout << "Choose UNIQUE key" << endl;
                        return;}



