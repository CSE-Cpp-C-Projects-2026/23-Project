#include <iostream>
#include <fstream>
using namespace std;

class Vehicle
{
public:
    int vehicleID;
    string registrationNo, category, status;
    int seatingCapacity, rentalRate, odometer;

    void addVehicle()
    {
        cout << "Enter Vehicle ID: ";
        cin >> vehicleID;

        cout << "Enter Registration Number: ";
        cin >> registrationNo;

        cout << "Enter Category: ";
        cin >> category;

        cout << "Enter Seating Capacity: ";
        cin >> seatingCapacity;

        cout << "Enter Rental Rate: ";
        cin >> rentalRate;

        cout << "Enter Odometer: ";
        cin >> odometer;

        cout << "Enter Status: ";
        cin >> status;

        saveToFile();
    }

    void saveToFile()
    {
        ofstream file("vehicle.txt", ios::app);

        if (file.is_open())
        {
            file << vehicleID << " "
                 << registrationNo << " "
                 << category << " "
                 << seatingCapacity << " "
                 << rentalRate << " "
                 << odometer << " "
                 << status << endl;

            file.close();
            cout << "\nVehicle Saved Successfully!";
        }
        else
            cout << "File Cannot Be Opened!";
    }

    void displayFile()
    {
        ifstream file("vehicle.txt");

        if (!file.is_open())
        {
            cout << "File Cannot Be Opened!";
            return;
        }

        while (file >> vehicleID >> registrationNo
                    >> category >> seatingCapacity
                    >> rentalRate >> odometer >> status)
        {
            cout << "\n\nVehicle ID: " << vehicleID;
            cout << "\nRegistration: " << registrationNo;
            cout << "\nCategory: " << category;
            cout << "\nSeating Capacity: " << seatingCapacity;
            cout << "\nRental Rate: " << rentalRate;
            cout << "\nOdometer: " << odometer;
            cout << "\nStatus: " << status;
        }

        file.close();
    }

    void updateVehicle()
    {
        Vehicle v;
        int searchID;
        bool found = false;

        ifstream file("vehicle.txt");
        ofstream temp("temp.txt");

        cout << "\nEnter Vehicle ID to update: ";
        cin >> searchID;

        while (file >> v.vehicleID >> v.registrationNo
                    >> v.category >> v.seatingCapacity
                    >> v.rentalRate >> v.odometer >> v.status)
        {
            if (v.vehicleID == searchID)
            {
                found = true;

                cout << "Enter New Registration Number: ";
                cin >> v.registrationNo;

                cout << "Enter New Category: ";
                cin >> v.category;

                cout << "Enter New Rental Rate: ";
                cin >> v.rentalRate;

                cout << "Enter New Status: ";
                cin >> v.status;
            }

            temp << v.vehicleID << " "
                 << v.registrationNo << " "
                 << v.category << " "
                 << v.seatingCapacity << " "
                 << v.rentalRate << " "
                 << v.odometer << " "
                 << v.status << endl;
        }

        file.close();
        temp.close();

        remove("vehicle.txt");
        rename("temp.txt", "vehicle.txt");

        if (found)
            cout << "\nVehicle Updated Successfully!";
        else
            cout << "\nVehicle Not Found!";
    }
};

int main()
{
    Vehicle v;

    v.addVehicle();
    v.updateVehicle();
    v.displayFile();

    return 0;
}