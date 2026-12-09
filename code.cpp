
#include <iostream>
#include <string>
using namespace std;

struct Student
{
    int id, age, marks;
    float income;
    string name, qualification, nationality;
    string marital, category, gender;
    string family, disability, status;
};

int main()
{
    Student s[50];
    int n = 0, choice, id, found;

    do
    {
        cout << "\n\n===== SCHOLARSHIP MANAGEMENT SYSTEM =====";
        cout << "\n1. Apply Scholarship";
        cout << "\n2. View Applications";
        cout << "\n3. Check Eligibility";
        cout << "\n4. Update Status";
        cout << "\n5. Track Application";
        cout << "\n6. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                if(n >= 50)
                {
                    cout << "Application limit reached!";
                    break;
                }

                cout << "\nEnter Student ID: ";
                cin >> s[n].id;

                cout << "Enter Name: ";
                cin >> s[n].name;

                cout << "Enter Marks: ";
                cin >> s[n].marks;

                cout << "Enter Qualification (12th/UG): ";
                cin >> s[n].qualification;

                cout << "Enter Annual Income: ";
                cin >> s[n].income;

                cout << "Enter Nationality: ";
                cin >> s[n].nationality;

                cout << "Enter Age: ";
                cin >> s[n].age;

                cout << "Marital Status: ";
                cin >> s[n].marital;

                cout << "Reservation (General/OBC/SC/ST/EWS): ";
                cin >> s[n].category;

                cout << "Gender: ";
                cin >> s[n].gender;

                cout << "Family Status (Normal/Orphan/SingleParent): ";
                cin >> s[n].family;

                cout << "Disability (Yes/No): ";
                cin >> s[n].disability;

                s[n].status = "Pending";
                n++;

                cout << "\nApplication Submitted Successfully!";
                break;

            case 2:
                for(int i = 0; i < n; i++)
                {
                    cout << "\nID: " << s[i].id;
                    cout << "\nName: " << s[i].name;
                    cout << "\nCategory: " << s[i].category;
                    cout << "\nStatus: " << s[i].status;
                }
                break;

            case 3:
                for(int i = 0; i < n; i++)
                {
                    cout << "\n\nStudent: " << s[i].name;

                    cout << "\nAcademic: ";
                    cout << (s[i].marks >= 60 &&
                    (s[i].qualification == "12th" ||
                    s[i].qualification == "UG") ?
                    "Eligible" : "Not Eligible");

                    cout << "\nFamily Income: ";
                    cout << (s[i].income <= 250000 ?
                    "Eligible" : "Not Eligible");

                    cout << "\nNationality: ";
                    cout << (s[i].nationality == "Indian" ?
                    "Eligible" : "Not Eligible");

                    cout << "\nAge: ";
                    cout << (s[i].age >= 17 && s[i].age <= 30 ?
                    "Eligible" : "Not Eligible");

                    cout << "\nMarital Status: " << s[i].marital;
                    cout << "\nReservation: " << s[i].category;
                    cout << "\nGender: " << s[i].gender;
                    cout << "\nFamily Status: " << s[i].family;
                    cout << "\nDisability: " << s[i].disability;

                    cout << "\nOverall Eligibility: ";

                    if(s[i].marks >= 60 &&
                       (s[i].qualification == "12th" ||
                        s[i].qualification == "UG") &&
                       s[i].income <= 250000 &&
                       s[i].nationality == "Indian" &&
                       s[i].age >= 17 && s[i].age <= 30)
                        cout << "Eligible";
                    else
                        cout << "Not Eligible";
                }
                break;

            case 4:
                cout << "Enter Student ID: ";
                cin >> id;
                found = 0;

                for(int i = 0; i < n; i++)
                {
                    if(s[i].id == id)
                    {
                        found = 1;
                        int ch;
                        cout << "1.Approved 2.Rejected: ";
                        cin >> ch;

                        if(ch == 1)
                            s[i].status = "Approved";
                        else if(ch == 2)
                            s[i].status = "Rejected";
                        else
                            cout << "Invalid Choice!";

                        if(ch == 1 || ch == 2)
                            cout << "Status Updated!";
                    }
                }

                if(found == 0)
                    cout << "Student Not Found!";
                break;

            case 5:
                cout << "Enter Student ID: ";
                cin >> id;
                found = 0;

                for(int i = 0; i < n; i++)
                {
                    if(s[i].id == id)
                    {
                        found = 1;
                        cout << "\nName: " << s[i].name;
                        cout << "\nApplication Status: " << s[i].status;
                        cout << "\nReservation: " << s[i].category;
                        cout << "\nDisability: " << s[i].disability;
                    }
                }

                if(found == 0)
                    cout << "Student Not Found!";
                break;

            case 6:
                cout << "Thank You!";
                break;

            default:
                cout << "Invalid Choice!";
        }

    } while(choice != 6);

    return 0;
}