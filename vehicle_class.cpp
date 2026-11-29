#include <iostream>
#include <fstream>
using namespace std;

class Vehicle
{
public:
    int vehicleID;
    string registrationNo, category, status;
    int seatingCapacity;
    int rentalRate, odometer;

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
    }
    void updateVehicle()
    {
        int searchID;
        cout << "Enter Vehicle ID to update: ";
        cin >> searchID;

        if (vehicleID == searchID)
        {
            cout << "\nEnter New Registration Number: ";
            cin >> registrationNo;

            cout << "Enter New Category: ";
            cin >> category;

            cout << "Enter New Rental Rate: ";
            cin >> rentalRate;

            cout << "Enter New Status: ";
            cin >> status;

            cout << "\nVehicle Updated Successfully!";
        }
        else
        {
            cout << "\nVehicle Not Found!";
        }
    }

    void saveToFile()
    {
        ofstream file("vehicle.txt", ios::app);

        file << vehicleID << " "
             << registrationNo << " "
             << category << " "
             << seatingCapacity << " "
             << rentalRate << " "
             << odometer << " "
             << status << endl;

        file.close();

        cout << "Vehicle details saved successfully!";
    }

    void displayFile()
    {
        ifstream file("vehicle.txt");

        file >> vehicleID >> registrationNo
             >> category >> seatingCapacity
             >> rentalRate >> odometer >> status;

        cout << "\nVehicle ID: " << vehicleID;
        cout << "\nRegistration: " << registrationNo;
        cout << "\nCategory: " << category;
        cout << "\nSeating Capacity: " << seatingCapacity;
        cout << "\nRental Rate: " << rentalRate;
        cout << "\nOdometer: " << odometer;
        cout << "\nStatus: " << status;

        file.close();
    }
    
    
};

int main()
{
    Vehicle v;

    v.addVehicle();
    
    v.updateVehicle();
    
    v.saveToFile();
    v.displayFile();
    

    return 0;
}

