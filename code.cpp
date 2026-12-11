#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cstring>
#include <limits>
#include <iomanip>
using namespace std;

struct Application
{
    int appID, regNo, scholarshipID;
    char name[50], course[30], date[15], status[20];
    double income, marks, requested, approved, paid;
};

vector<Application> apps;

const string FILE_NAME = "scholarship.dat";

int nextID = 1001;

struct Scholarship
{
    int id;
    string name;
    double fund;
};

Scholarship scholarships[] = {
    {101, "Merit Based", 1000000},
    {102, "Need Based", 800000},
    {103, "Government", 1200000}
};

const int SCHOLARSHIP_COUNT = 3;

// INPUT FUNCTIONS

int getInt(string message)
{
    int x;
    while(true)
    {
        cout << message;
        if(cin >> x)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }

        cout << "Invalid numeric input!\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double getDouble(string message)
{
    double x;
    while(true)
    {
        cout << message;
        if(cin >> x && x >= 0)
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return x;
        }

        cout << "Invalid value! Enter a non-negative number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string getText(string message)
{
    string s;
    cout << message;
    getline(cin, s);
    return s;
}

void copyText(char destination[], string source, int size)
{
    strncpy(destination, source.c_str(), size - 1);
    destination[size - 1] = '\0';
}

// SCHOLARSHIP VALIDATION

bool validScholarship(int id)
{
    for(int i = 0; i < SCHOLARSHIP_COUNT; i++)
    {
        if(scholarships[i].id == id)
            return true;
    }
    return false;
}

double getAvailableFund(int id)
{
    double total = 0;

    for(int i = 0; i < SCHOLARSHIP_COUNT; i++)
    {
        if(scholarships[i].id == id)
            total = scholarships[i].fund;
    }

    for(auto &a : apps)
    {
        if(a.scholarshipID == id &&
           strcmp(a.status, "Cancelled") != 0 &&
           strcmp(a.status, "Rejected") != 0)
        {
            total -= a.requested;
        }
    }

    return total;
}

bool eligibleStudent(double income, double marks, int id)
{
    if(id == 101)
        return marks >= 80;

    if(id == 102)
        return income <= 250000;

    if(id == 103)
        return income <= 250000 && marks >= 50;

    return false;
}

// FILE HANDLING - BINARY PERSISTENCE

void saveData()
{
    ofstream file(FILE_NAME, ios::binary);

    if(!file)
    {
        cout << "Unable to save data!\n";
        return;
    }

    int count = apps.size();

    file.write((char*)&count, sizeof(count));

    for(auto &a : apps)
        file.write((char*)&a, sizeof(a));

    file.write((char*)&nextID, sizeof(nextID));

    file.close();
}

void loadData()
{
    ifstream file(FILE_NAME, ios::binary);

    if(!file)
    {
        cout << "No previous data file found. Starting fresh.\n";
        return;
    }

    int count;

    if(!file.read((char*)&count, sizeof(count)) ||
       count < 0 || count > 100000)
    {
        cout << "Invalid data file. Starting fresh.\n";
        file.close();
        return;
    }

    vector<Application> temp(count);

    for(int i = 0; i < count; i++)
    {
        if(!file.read((char*)&temp[i], sizeof(Application)))
        {
            cout << "Data file is damaged!\n";
            file.close();
            return;
        }
    }

    int savedID;

    if(!file.read((char*)&savedID, sizeof(savedID)))
    {
        cout << "Incomplete data file!\n";
        file.close();
        return;
    }

    apps = temp;
    nextID = savedID;

    file.close();

    cout << "Saved records restored successfully!\n";
}

// FIND RECORD

int findRecord(int regNo)
{
    for(int i = 0; i < (int)apps.size(); i++)
    {
        if(apps[i].regNo == regNo)
            return i;
    }

    return -1;
}

// DISPLAY RECORD

void displayRecord(Application a)
{
    cout << "\n--------------------------------";
    cout << "\nApplication ID: " << a.appID;
    cout << "\nRegister Number: " << a.regNo;
    cout << "\nStudent Name: " << a.name;
    cout << "\nCourse: " << a.course;
    cout << "\nDate: " << a.date;
    cout << "\nScholarship ID: " << a.scholarshipID;
    cout << "\nFamily Income: " << a.income;
    cout << "\nMarks: " << a.marks;
    cout << "\nRequested Amount: " << a.requested;
    cout << "\nApproved Amount: " << a.approved;
    cout << "\nPaid Amount: " << a.paid;
    cout << "\nOutstanding Amount: "
         << a.approved - a.paid;
    cout << "\nEligibility: "
         << (eligibleStudent(a.income, a.marks,
                            a.scholarshipID) ? "Eligible" :
                                                "Not Eligible");
    cout << "\nStatus: " << a.status;
    cout << "\n--------------------------------\n";
}

// TC01 - REGISTRATION

void registerStudent()
{
    Application a{};

    a.regNo = getInt("\nEnter Register Number: ");

    if(a.regNo <= 0)
    {
        cout << "Invalid Register Number!\n";
        return;
    }

    if(findRecord(a.regNo) != -1)
    {
        cout << "Duplicate Register Number rejected!\n";
        return;
    }

    string name = getText("Enter Student Name: ");
    string course = getText("Enter Course: ");

    if(name.empty() || course.empty())
    {
        cout << "Mandatory fields cannot be blank!\n";
        return;
    }

    a.income = getDouble("Enter Annual Family Income: ");
    a.marks = getDouble("Enter Percentage of Marks: ");

    if(a.marks > 100)
    {
        cout << "Marks must be between 0 and 100!\n";
        return;
    }

    cout << "\nAvailable Scholarships\n";

    for(int i = 0; i < SCHOLARSHIP_COUNT; i++)
    {
        cout << scholarships[i].id << " - "
             << scholarships[i].name << "\n";
    }

    a.scholarshipID = getInt("Enter Scholarship ID: ");

    // TC04
    if(!validScholarship(a.scholarshipID))
    {
        cout << "Unknown Scholarship ID! Application rejected.\n";
        return;
    }

    a.requested = getDouble("Enter Requested Amount: ");

    if(a.requested <= 0)
    {
        cout << "Amount must be greater than zero!\n";
        return;
    }

    // TC08
    if(a.income < 0 || a.marks < 0 || a.marks > 100)
    {
        cout << "Invalid numeric value!\n";
        return;
    }

    // TC11 and TC12
    if(a.requested > getAvailableFund(a.scholarshipID))
    {
        cout << "Insufficient scholarship fund!\n";
        return;
    }

    string date = getText("Enter Date (DD-MM-YYYY): ");

    if(date.empty())
    {
        cout << "Date cannot be blank!\n";
        return;
    }

    a.appID = nextID++;

    copyText(a.name, name, sizeof(a.name));
    copyText(a.course, course, sizeof(a.course));
    copyText(a.date, date, sizeof(a.date));
    copyText(a.status, "Submitted", sizeof(a.status));

    a.approved = 0;
    a.paid = 0;

    apps.push_back(a);

    saveData();

    cout << "\nApplication Created Successfully!";
    cout << "\nUnique Application ID: " << a.appID;
    cout << "\nEligibility: "
         << (eligibleStudent(a.income, a.marks,
                            a.scholarshipID) ?
             "Eligible" : "Not Eligible");
}

// TC05 AND TC06 - SEARCH

void searchStudent()
{
    int reg = getInt("\nEnter Register Number: ");

    int index = findRecord(reg);

    if(index == -1)
        cout << "Record Not Found!\n";
    else
        displayRecord(apps[index]);
}

// TC07 - MODIFY RECORD

void modifyRecord()
{
    int reg = getInt("\nEnter Register Number: ");
    int i = findRecord(reg);

    if(i == -1)
    {
        cout << "Record Not Found!\n";
        return;
    }

    string name = getText("Enter New Name: ");
    string course = getText("Enter New Course: ");

    if(name.empty() || course.empty())
    {
        cout << "Mandatory fields cannot be blank!\n";
        return;
    }

    double income = getDouble("Enter New Income: ");
    double marks = getDouble("Enter New Marks: ");

    if(marks > 100)
    {
        cout << "Invalid Marks!\n";
        return;
    }

    apps[i].income = income;
    apps[i].marks = marks;

    copyText(apps[i].name, name, sizeof(apps[i].name));
    copyText(apps[i].course, course, sizeof(apps[i].course));

    saveData();

    cout << "Record Updated Successfully!\n";
}

// TC09 AND TC10 - WORKFLOW

void updateStatus()
{
    int reg = getInt("\nEnter Register Number: ");
    int i = findRecord(reg);

    if(i == -1)
    {
        cout << "Record Not Found!\n";
        return;
    }

    cout << "\n1. Under Review";
    cout << "\n2. Approve";
    cout << "\n3. Reject";
    cout << "\n4. Cancel";
    
    int ch = getInt("\nEnter Choice: ");

    string current = apps[i].status;
    string next;

    if(ch == 1 && current == "Submitted")
        next = "Under Review";

    else if(ch == 2 &&
            (current == "Submitted" ||
             current == "Under Review"))
    {
        if(!eligibleStudent(apps[i].income,
                            apps[i].marks,
                            apps[i].scholarshipID))
        {
            cout << "Student is not eligible!\n";
            return;
        }

        double amount = getDouble("Enter Approved Amount: ");

        if(amount <= 0 || amount > apps[i].requested)
        {
            cout << "Invalid approved amount!\n";
            return;
        }

        apps[i].approved = amount;
        next = "Approved";
    }

    else if(ch == 3 &&
            (current == "Submitted" ||
             current == "Under Review"))
        next = "Rejected";

    else if(ch == 4 &&
            (current == "Submitted" ||
             current == "Under Review"))
        next = "Cancelled";

    else
    {
        cout << "Invalid workflow transition!\n";
        return;
    }

    copyText(apps[i].status, next, sizeof(apps[i].status));

    saveData();

    cout << "Status Updated Successfully!\n";
}

// TC13, TC14 AND TC16 - PAYMENT

void payment()
{
    int reg = getInt("\nEnter Register Number: ");
    int i = findRecord(reg);

    if(i == -1)
    {
        cout << "Record Not Found!\n";
        return;
    }

    if(strcmp(apps[i].status, "Approved") != 0 &&
       strcmp(apps[i].status, "Partially Paid") != 0)
    {
        cout << "Payment is not allowed for this status!\n";
        return;
    }

    double balance = apps[i].approved - apps[i].paid;

    if(balance <= 0)
    {
        cout << "Duplicate transaction prevented!\n";
        return;
    }

    cout << "Outstanding Amount: " << balance << "\n";

    double amount = getDouble("Enter Payment Amount: ");

    if(amount <= 0 || amount > balance)
    {
        cout << "Invalid Payment Amount!\n";
        return;
    }

    apps[i].paid += amount;

    if(apps[i].paid == apps[i].approved)
        copyText(apps[i].status, "Completed",
                 sizeof(apps[i].status));
    else
        copyText(apps[i].status, "Partially Paid",
                 sizeof(apps[i].status));

    saveData();

    cout << "Payment Recorded Successfully!\n";
    cout << "Remaining Balance: "
         << apps[i].approved - apps[i].paid;
}

// TC18 - FILTER

void filterRecords()
{
    cout << "\n1. Filter by Scholarship ID";
    cout << "\n2. Filter by Status";

    int ch = getInt("\nEnter Choice: ");

    if(ch == 1)
    {
        int id = getInt("Enter Scholarship ID: ");

        for(auto &a : apps)
            if(a.scholarshipID == id)
                displayRecord(a);
    }
    else if(ch == 2)
    {
        string status = getText("Enter Status: ");

        for(auto &a : apps)
            if(status == a.status)
                displayRecord(a);
    }
    else
        cout << "Invalid Filter!\n";
}

// TC19 - SORTING

void sortRecords()
{
    cout << "\n1. Sort by Marks";
    cout << "\n2. Sort by Requested Amount";

    int ch = getInt("\nEnter Choice: ");

    if(ch == 1)
        sort(apps.begin(), apps.end(),
             [](Application a, Application b)
             {
                 return a.marks > b.marks;
             });

    else if(ch == 2)
        sort(apps.begin(), apps.end(),
             [](Application a, Application b)
             {
                 return a.requested > b.requested;
             });

    else
    {
        cout << "Invalid Choice!\n";
        return;
    }

    cout << "Records Sorted Successfully!\n";

    for(auto &a : apps)
        displayRecord(a);

    saveData();
}

// TC15 AND TC20 - CALCULATION AND SUMMARY

void summaryReport()
{
    int total = apps.size();
    int eligible = 0;
    int approved = 0;
    int completed = 0;

    double requested = 0;
    double paid = 0;

    for(auto &a : apps)
    {
        if(eligibleStudent(a.income, a.marks,
                           a.scholarshipID))
            eligible++;

        if(strcmp(a.status, "Approved") == 0 ||
           strcmp(a.status, "Partially Paid") == 0 ||
           strcmp(a.status, "Completed") == 0)
            approved++;

        if(strcmp(a.status, "Completed") == 0)
            completed++;

        requested += a.requested;
        paid += a.paid;
    }

    cout << "\n===== SUMMARY REPORT =====";
    cout << "\nTotal Applications: " << total;
    cout << "\nEligible Students: " << eligible;
    cout << "\nApproved Applications: " << approved;
    cout << "\nCompleted Applications: " << completed;
    cout << "\nTotal Requested Amount: " << requested;
    cout << "\nTotal Paid Amount: " << paid;
    cout << "\nOutstanding Approved Balance: ";

    double balance = 0;

    for(auto &a : apps)
        balance += a.approved - a.paid;

    cout << balance << "\n";
}

// TC21 AND TC22 - EXCEPTION REPORT

void exceptionReport()
{
    int count = 0;

    cout << "\n===== EXCEPTION REPORT =====";

    for(auto &a : apps)
    {
        if(strcmp(a.status, "Submitted") == 0 ||
           strcmp(a.status, "Under Review") == 0 ||
           strcmp(a.status, "Partially Paid") == 0)
        {
            displayRecord(a);
            count++;
        }
    }

    for(int i = 0; i < SCHOLARSHIP_COUNT; i++)
    {
        double available = getAvailableFund(scholarships[i].id);

        if(available < scholarships[i].fund * 0.20)
        {
            cout << "\nLow Availability: "
                 << scholarships[i].name
                 << " Remaining: " << available << "\n";
            count++;
        }
    }

    if(count == 0)
        cout << "\nNo matching exception records found.\n";
}

// TC17 - QUEUE HANDLING

void queueRecords()
{
    cout << "\n===== APPLICATION QUEUE =====\n";

    for(auto &a : apps)
    {
        if(strcmp(a.status, "Submitted") == 0 ||
           strcmp(a.status, "Under Review") == 0)
        {
            cout << "Application ID: " << a.appID
                 << " | Name: " << a.name
                 << " | Status: " << a.status << "\n";
        }
    }
}

// TC25 - BINARY PERSISTENCE TEST

void persistenceTest()
{
    saveData();

    vector<Application> original = apps;

    apps.clear();
    nextID = 1001;

    loadData();

    bool correct = (apps.size() == original.size());

    if(correct)
    {
        for(int i = 0; i < (int)apps.size(); i++)
        {
            if(apps[i].regNo != original[i].regNo ||
               apps[i].appID != original[i].appID)
            {
                correct = false;
                break;
            }
        }
    }

    cout << (correct ?
             "Binary persistence test passed!\n" :
             "Binary persistence test failed!\n");
}

// MAIN MENU

int main()
{
    loadData();

    int choice;

    do
    {
        cout << "\n\n====================================";
        cout << "\n SCHOLARSHIP APPLICATION SYSTEM";
        cout << "\n====================================";

        cout << "\n1. Register Student";
        cout << "\n2. View All Applications";
        cout << "\n3. Search Application";
        cout << "\n4. Modify Application";
        cout << "\n5. Update Application Status";
        cout << "\n6. Record Payment";
        cout << "\n7. Filter Applications";
        cout << "\n8. Sort Applications";
        cout << "\n9. Summary Report";
        cout << "\n10. Exception Report";
        cout << "\n11. Application Queue";
        cout << "\n12. Save Data";
        cout << "\n13. Binary Persistence Test";
        cout << "\n14. Exit";

        choice = getInt("\nEnter Your Choice: ");

        switch(choice)
        {
            case 1:
                registerStudent();
                break;

            case 2:
                if(apps.empty())
                    cout << "No Applications Found!\n";
                else
                    for(auto &a : apps)
                        displayRecord(a);
                break;

            case 3:
                searchStudent();
                break;

            case 4:
                modifyRecord();
                break;

            case 5:
                updateStatus();
                break;

            case 6:
                payment();
                break;

            case 7:
                filterRecords();
                break;

            case 8:
                sortRecords();
                break;

            case 9:
                summaryReport();
                break;

            case 10:
                exceptionReport();
                break;

            case 11:
                queueRecords();
                break;

            case 12:
                saveData();
                cout << "Data Saved Successfully!\n";
                break;

            case 13:
                persistenceTest();
                break;

            case 14:
                saveData();
                cout << "Thank You! Data Saved.\n";
                break;

            default:
                cout << "Invalid Menu Selection!\n";
        }

    } while(choice != 14);

    return 0;
}
