#include <iostream>
#include <string>
using namespace std;


// ساختار داده‌ی دانشجو (گره لیست پیوندی)

struct Student 
{
    string name;
    int studentID;
    int units;
    float gpa;
    string securityCode; 
    Student* next;
};

// تابع افزودن پرونده جدید

void addStudent(Student*& head, const string& name, int studentID, int units, float gpa, const string& securityCode) 
{
    Student* newStudent = new Student;
    newStudent->name = name;
    newStudent->studentID = studentID;
    newStudent->units = units;
    newStudent->gpa = gpa;
    newStudent->securityCode = securityCode;
    newStudent->next = nullptr;

    if (head == nullptr)        // بررسی خالی بودن یا نبودن لیست برای اینکه بفهمیم اولین پرونده است یا نه
    {
        head = newStudent;
    }
    else 
    {
        Student* temp = head;
        while (temp->next != nullptr)
            temp = temp->next;
        temp->next = newStudent;
    }

   cout << "Student file added successfully *-* \n";
}


//تابع حذف پرونده بر اساس شماره دانشجویی

bool deleteStudent(Student*& head, int studentID) 
{
    if (head == nullptr)
        return false;

    Student* temp = head;
    Student* prev = nullptr;

    //اگر پرونده اولین گره باشد
    if (head->studentID == studentID) 
    {
        head = head->next;
        delete temp;
        return true;
    }

    // پیمایش کردن تا زمانی که گره مورد نظر ما  پیدا شود
    while (temp != nullptr && temp->studentID != studentID) 
    {
        prev = temp;
        temp = temp->next;
    }

    if (temp == nullptr)
        return false;

    // اتصال مجدد زنجیره
    prev->next = temp->next;
    delete temp;
    return true;
}


// تابع جستجوی دانشجو بر اساس شماره دانشجویی

Student* searchStudent(Student* head, int studentID) 
{
    Student* temp = head;
    while (temp != nullptr) 
    {
        if (temp->studentID == studentID)
            return temp;
        temp = temp->next;
    }
    return nullptr;
}


// تابع بروزرسانی اطلاعات دانشجو

bool updateStudent(Student*& head, int studentID, int newUnits, float newGPA) 
{
    Student* target = searchStudent(head, studentID);
    if (target == nullptr)
        return false;

    target->units = newUnits;
    target->gpa = newGPA;
    return true;
}


// تابع نمایش همه پرونده‌ها

void displayAllRecords(Student*& head) 
{
    if (head == nullptr) 
    {
        cout << "The file list is empty...\n";
        return;
    }

    Student* temp = head;
    cout << "\nList of students' files:\n";
    cout << "---------------------------------------------\n";
    while (temp != nullptr) 
    {
        cout << "name : " << temp->name << " | "
             << "StudentID : " << temp->studentID << " | "
             << "Units : " << temp->units << " | "
             << "GPA : " << temp->gpa << " | "
             << "SecurityCode : " << temp->securityCode << endl;
        temp = temp->next;
    }
    cout << "---------------------------------------------\n";
}


//تابع اصلی 

int main() 
{
    Student* head = nullptr;
    int choice;

    do 
    {
        cout << "\n******** Student file management system  ********\n";
        cout << "1.Add new file\n";
        cout << "2.Delete file based on studentID\n";
        cout << "3.Search for a file by studentID\n";
        cout << "4.Updating student grades\n";
        cout << "5.Show all files\n";
        cout << "0.Exit...\n";
        cout << "Your choise ?\n";
        cin >> choice;

        if (choice == 1) 
        {
            string name, code;
            int id, units;
            float gpa;
            cout << "Student name?";
            cin.ignore();
            getline(cin, name);
            cout << "studentID?";
            cin >> id;
            cout << "Units? ";
            cin >> units;
            cout << "GPA? ";
            cin >> gpa;
            cout << "Security code ideal?";
            cin >> code;
            addStudent(head, name, id, units, gpa, code);
        }
        else if (choice == 2) 
        {
            int id;
            cout << "StudentID to delete file?";
            cin >> id;
            if (deleteStudent(head, id))
                cout << "File successfully deleted *-* \n";
            else
                cout << "File not found...\n";
        }
        else if (choice == 3) 
        {
            int id;
            cout << "StudentID to search?";
            cin >> id;
            Student* s = searchStudent(head, id);
            if (s)
                cout << " name : " << s->name << " Units: " << s->units
                     << " GPA: " << s->gpa << " Security code : " << s->securityCode << endl;
            else
                cout << "Student nou found...\n";
        }
        else if (choice == 4) 
        {
            int id, units;
            float gpa;
            cout << " Desired student number :";
            cin >> id;
            cout << " new units : ";
            cin >> units;
            cout << " new GPA : ";
            cin >> gpa;
            if (updateStudent(head, id, units, gpa))
                cout << "Information has been updated.\n";
            else
                cout << "Student nou found...\n";
        }
        else if (choice == 5) 
        {
            displayAllRecords(head);
        }

    } while (choice != 0);

    // آزادسازی حافظه پیش از خروج
    Student* temp;
    while (head != nullptr) 
    {
        temp = head;
        head = head->next;
        delete temp;
    }

    cout << "End of program......./n" ;
    return 0;
}
