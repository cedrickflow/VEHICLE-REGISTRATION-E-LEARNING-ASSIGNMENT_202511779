#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <regex>

using namespace std;

// BASE CLASS

class User
{
private:
    string name;
    string email;
    string phone;

public:
    User() {}

    User(string n, string e, string p)
    {
        name = n;
        email = e;
        phone = p;
    }

    void setName(string n)
    {
        name = n;
    }

    void setEmail(string e)
    {
        email = e;
    }

    void setPhone(string p)
    {
        phone = p;
    }

    string getName() const
    {
        return name;
    }

    string getEmail() const
    {
        return email;
    }

    string getPhone() const
    {
        return phone;
    }
};

// DERIVED CLASS

class VehicleOwner : public User
{
public:
    VehicleOwner() {}

    VehicleOwner(string n, string e, string p)
        : User(n, e, p)
    {
    }
};
// VEHICLE CLASS

class Vehicle
{
private:
    string plateNumber;
    string vehicleType;
    int year;
    VehicleOwner owner;

public:
    Vehicle() {}

    Vehicle(string plate,
            string type,
            int y,
            VehicleOwner o)
    {
        plateNumber = plate;
        vehicleType = type;
        year = y;
        owner = o;
    }

    string getPlateNumber() const
    {
        return plateNumber;
    }

    string getVehicleType() const
    {
        return vehicleType;
    }

    int getYear() const
    {
        return year;
    }

    VehicleOwner getOwner() const
    {
        return owner;
    }
};

// VALIDATION FUNCTIONS

bool validateEmail(string email)
{
    if(email.find('@') == string::npos)
        return false;

    if(email.find('.') == string::npos)
        return false;

    if(email[0] == '@' || email[0] == '.')
        return false;

    if(email[email.length()-1] == '@' ||
       email[email.length()-1] == '.')
        return false;

    return true;
}

bool validatePhone(string phone)
{
    if(phone.length() != 13)
        return false;

    if(phone.substr(0,4) != "+250")
        return false;

    for(int i=4;i<13;i++)
    {
        if(!isdigit(phone[i]))
            return false;
    }

    return true;
}

bool validatePlate(string plate)
{
    regex pattern("[A-Z]{3}[0-9]{3}[A-Z]");

    return regex_match(plate, pattern);
}
// SAVE RECORD

void addRecord()
{
    string plate;
    string type;
    int year;

    string name;
    string email;
    string phone;

    cout << "\nEnter Plate Number: ";
    cin >> plate;

    while(!validatePlate(plate))
    {
        cout << "Invalid plate number.\n";
        cout << "Example: RAA123A\n";
        cout << "Enter again: ";
        cin >> plate;
    }

    cout << "Enter Vehicle Type: ";
    cin.ignore();
    getline(cin, type);

    cout << "Enter Year: ";
    cin >> year;

    cout << "Enter Owner Name: ";
    cin.ignore();
    getline(cin, name);

    cout << "Enter Email: ";
    getline(cin, email);

    while(!validateEmail(email))
    {
        cout << "Invalid Email.\n";
        cout << "Enter again: ";
        getline(cin, email);
    }

    cout << "Enter Phone (+250xxxxxxxxx): ";
    getline(cin, phone);

    while(!validatePhone(phone))
    {
        cout << "Invalid Phone.\n";
        cout << "Enter again: ";
        getline(cin, phone);
    }

    VehicleOwner owner(name,email,phone);

    Vehicle vehicle(
        plate,
        type,
        year,
        owner
    );

    ofstream file("records.txt", ios::app);

    file
    << vehicle.getPlateNumber() << ","
    << vehicle.getVehicleType() << ","
    << vehicle.getYear() << ","
    << vehicle.getOwner().getName() << ","
    << vehicle.getOwner().getEmail() << ","
    << vehicle.getOwner().getPhone()
    << endl;

    file.close();

    cout << "\nRecord Saved Successfully!\n";
}

// DISPLAY RECORDS

void displayRecords()
{
    ifstream file("records.txt");

    string line;

    cout << "\n=========================================================================================\n";

    cout
    << left
    << setw(12) << "Plate"
    << setw(15) << "Type"
    << setw(8)  << "Year"
    << setw(20) << "Owner"
    << setw(25) << "Email"
    << setw(15) << "Phone"
    << endl;

    cout << "=========================================================================================\n";

    while(getline(file,line))
    {
        stringstream ss(line);

        string plate;
        string type;
        string year;
        string owner;
        string email;
        string phone;

        getline(ss,plate,',');
        getline(ss,type,',');
        getline(ss,year,',');
        getline(ss,owner,',');
        getline(ss,email,',');
        getline(ss,phone,',');

        cout
        << left
        << setw(12) << plate
        << setw(15) << type
        << setw(8)  << year
        << setw(20) << owner
        << setw(25) << email
        << setw(15) << phone
        << endl;
    }

    file.close();
}

// SEARCH VEHICLE

void searchVehicle()
{
    string targetPlate;

    cout << "\nEnter Plate Number to Search: ";
    cin >> targetPlate;

    ifstream file("records.txt");

    string line;
    bool found = false;

    while(getline(file,line))
    {
        stringstream ss(line);

        string plate;
        string type;
        string year;
        string owner;
        string email;
        string phone;

        getline(ss,plate,',');
        getline(ss,type,',');
        getline(ss,year,',');
        getline(ss,owner,',');
        getline(ss,email,',');
        getline(ss,phone,',');

        if(plate == targetPlate)
        {
            found = true;

            cout << "\nVehicle Found\n";

            cout << "Plate Number : " << plate << endl;
            cout << "Vehicle Type : " << type << endl;
            cout << "Year         : " << year << endl;
            cout << "Owner Name   : " << owner << endl;
            cout << "Email        : " << email << endl;
            cout << "Phone        : " << phone << endl;

            break;
        }
    }

    file.close();

    if(!found)
    {
        cout << "\nVehicle does not exist in the system.\n";
    }
}


// MAIN MENU

int main()
{
    int choice;

    do
    {
        cout << "\n";
        cout << "====================================\n";
        cout << " VEHICLE MANAGEMENT SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Add Record\n";
        cout << "2. Display Records\n";
        cout << "3. Search Vehicle\n";
        cout << "4. Exit\n";
        cout << "Choose Option: ";

        cin >> choice;

        switch(choice)
        {
        case 1:
            addRecord();
            break;

        case 2:
            displayRecords();
            break;

        case 3:
            searchVehicle();
            break;

        case 4:
            cout << "\nThank You!\n";
            break;

        default:
            cout << "\nInvalid Choice!\n";
        }

    } while(choice != 4);

    return 0;
}