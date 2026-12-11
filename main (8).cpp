#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

// 1. Vehicle Class
class Vehicle
{
public:
    int vehicleID, seatingCapacity, odometer;
    string registrationNo, category, status;
    double rentalRate;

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

        if (vehicleID <= 0 || seatingCapacity <= 0 ||
            rentalRate <= 0 || odometer < 0)
            throw "Invalid vehicle details";

        status = "Available";
    }

    void display()
    {
        cout << "\nVehicle ID: " << vehicleID;
        cout << "\nRegistration: " << registrationNo;
        cout << "\nCategory: " << category;
        cout << "\nSeating Capacity: " << seatingCapacity;
        cout << "\nRental Rate: " << rentalRate;
        cout << "\nOdometer: " << odometer;
        cout << "\nStatus: " << status << endl;
    }

    void updateVehicle()
    {
        cout << "Enter new Rental Rate: ";
        cin >> rentalRate;

        if (rentalRate <= 0)
            throw "Invalid rental rate";

        cout << "Vehicle updated successfully!\n";
    }
};

// 2. Customer Class
class Customer
{
public:
    int customerID;
    string name, contact, licenseReference;

    void registerCustomer()
    {
        cout << "Enter Customer ID: ";
        cin >> customerID;
        cout << "Enter Name: ";
        cin >> name;
        cout << "Enter Contact: ";
        cin >> contact;
        cout << "Enter License Reference: ";
        cin >> licenseReference;

        if (customerID <= 0 || name.empty() ||
            contact.empty() || licenseReference.empty())
            throw "Invalid customer details";

        cout << "Customer registered successfully!\n";
    }

    void display()
    {
        cout << "\nCustomer ID: " << customerID;
        cout << "\nName: " << name;
        cout << "\nContact: " << contact;
        cout << "\nLicense: " << licenseReference << endl;
    }

    bool validLicense()
    {
        return !licenseReference.empty();
    }
};

// 3. Maintenance Class
class Maintenance
{
public:
    int maintenanceID;
    int vehicleID;
    string maintenanceDate, maintenanceStatus, description;

    void scheduleMaintenance()
    {
        cout << "Enter Maintenance ID: ";
        cin >> maintenanceID;
        cout << "Enter Vehicle ID: ";
        cin >> vehicleID;
        cout << "Enter Date: ";
        cin >> maintenanceDate;
        cout << "Enter Description: ";
        cin >> description;

        maintenanceStatus = "Pending";
    }
};

// 4. Reservation Class
class Reservation
{
public:
    int reservationID, vehicleID, customerID;
    string pickupDate, returnDate, bookingStatus;

    void createReservation()
    {
        cout << "Enter Reservation ID: ";
        cin >> reservationID;
        cout << "Enter Vehicle ID: ";
        cin >> vehicleID;
        cout << "Enter Customer ID: ";
        cin >> customerID;
        cout << "Enter Pickup Date: ";
        cin >> pickupDate;
        cout << "Enter Return Date: ";
        cin >> returnDate;

        bookingStatus = "Booked";
    }

    void cancelReservation()
    {
        bookingStatus = "Cancelled";
        cout << "Reservation cancelled!\n";
    }
};

// 5. Rental Class
class Rental
{
public:
    int rentalID, vehicleID, days;
    string handoverCondition, returnCondition;

    void vehicleHandover()
    {
        cout << "Enter Rental ID: ";
        cin >> rentalID;
        cout << "Enter Vehicle ID: ";
        cin >> vehicleID;
        cout << "Enter Handover Condition: ";
        cin >> handoverCondition;
        cout << "Enter Rental Days: ";
        cin >> days;

        if (days <= 0)
            throw "Invalid rental days";
    }

    void recordReturn()
    {
        cout << "Enter Return Condition: ";
        cin >> returnCondition;
        cout << "Vehicle returned successfully!\n";
    }

    int calculateDuration()
    {
        return days;
    }
};

// 6. Invoice Class
class Invoice
{
public:
    int invoiceID;
    double baseCharge, lateFee, damageCharge, totalAmount;

    void calculateCharges(double rate, int days)
    {
        invoiceID = 1;
        baseCharge = rate * days;

        cout << "Enter Late Fee: ";
        cin >> lateFee;
        cout << "Enter Damage Charge: ";
        cin >> damageCharge;

        if (lateFee < 0 || damageCharge < 0)
            throw "Invalid charge";

        totalAmount = baseCharge + lateFee + damageCharge;
    }

    void generateInvoice()
    {
        cout << "\n------ INVOICE ------";
        cout << "\nBase Charge: " << baseCharge;
        cout << "\nLate Fee: " << lateFee;
        cout << "\nDamage Charge: " << damageCharge;
        cout << "\nTotal Amount: " << totalAmount << endl;
    }
};

// 7. Report Class
class Report
{
public:
    void generate(int vehicleCount, int customerCount,
                  int bookingCount)
    {
        cout << "\n------ REPORT ------";
        cout << "\nTotal Vehicles: " << vehicleCount;
        cout << "\nTotal Customers: " << customerCount;
        cout << "\nTotal Reservations: " << bookingCount << endl;
    }
};

// 8. File Manager Class
class FileManager
{
public:
    void saveRecords(vector<Vehicle>& vehicles,
                     vector<Customer>& customers)
    {
        ofstream vfile("vehicle.txt");
        ofstream cfile("customer.txt");

        if (!vfile || !cfile)
            throw "File opening error";

        for (int i = 0; i < vehicles.size(); i++)
        {
            vfile << vehicles[i].vehicleID << " "
                  << vehicles[i].registrationNo << " "
                  << vehicles[i].category << " "
                  << vehicles[i].seatingCapacity << " "
                  << vehicles[i].rentalRate << " "
                  << vehicles[i].odometer << " "
                  << vehicles[i].status << endl;
        }

        for (int i = 0; i < customers.size(); i++)
        {
            cfile << customers[i].customerID << " "
                  << customers[i].name << " "
                  << customers[i].contact << " "
                  << customers[i].licenseReference << endl;
        }

        vfile.close();
        cfile.close();

        cout << "Records saved successfully!\n";
    }

    void loadRecords(vector<Vehicle>& vehicles,
                     vector<Customer>& customers)
    {
        ifstream vfile("vehicle.txt");
        ifstream cfile("customer.txt");

        Vehicle v;
        while (vfile >> v.vehicleID >> v.registrationNo
               >> v.category >> v.seatingCapacity
               >> v.rentalRate >> v.odometer >> v.status)
        {
            vehicles.push_back(v);
        }

        Customer c;
        while (cfile >> c.customerID >> c.name
               >> c.contact >> c.licenseReference)
        {
            customers.push_back(c);
        }
    }
};

// Main Function
int main()
{
    vector<Vehicle> vehicles;
    vector<Customer> customers;
    vector<Reservation> reservations;

    FileManager fm;
    Report report;

    fm.loadRecords(vehicles, customers);

    int choice;

    do
    {
        cout << "\n===== VEHICLE RENTAL SYSTEM =====";
        cout << "\n1. Add Vehicle";
        cout << "\n2. Display Vehicles";
        cout << "\n3. Search Vehicle";
        cout << "\n4. Update Vehicle";
        cout << "\n5. Register Customer";
        cout << "\n6. Display Customers";
        cout << "\n7. Create Reservation";
        cout << "\n8. Cancel Reservation";
        cout << "\n9. Start Rental";
        cout << "\n10. Generate Invoice";
        cout << "\n11. Schedule Maintenance";
        cout << "\n12. Generate Report";
        cout << "\n13. Save Records";
        cout << "\n0. Exit";
        cout << "\nEnter Choice: ";
        cin >> choice;

        try
        {
            if (choice == 1)
            {
                Vehicle v;
                v.addVehicle();

                bool found = false;
                for (int i = 0; i < vehicles.size(); i++)
                {
                    if (vehicles[i].vehicleID == v.vehicleID ||
                        vehicles[i].registrationNo == v.registrationNo)
                        found = true;
                }

                if (found)
                    throw "Duplicate vehicle ID or registration number";

                vehicles.push_back(v);
                cout << "Vehicle added successfully!\n";
            }

            else if (choice == 2)
            {
                if (vehicles.empty())
                    cout << "No vehicles found!\n";

                for (int i = 0; i < vehicles.size(); i++)
                    vehicles[i].display();
            }

            else if (choice == 3)
            {
                int id;
                cout << "Enter Vehicle ID: ";
                cin >> id;

                bool found = false;
                for (int i = 0; i < vehicles.size(); i++)
                {
                    if (vehicles[i].vehicleID == id)
                    {
                        vehicles[i].display();
                        found = true;
                    }
                }

                if (!found)
                    cout << "Vehicle not found!\n";
            }

            else if (choice == 4)
            {
                int id;
                cout << "Enter Vehicle ID: ";
                cin >> id;

                bool found = false;
                for (int i = 0; i < vehicles.size(); i++)
                {
                    if (vehicles[i].vehicleID == id)
                    {
                        vehicles[i].updateVehicle();
                        found = true;
                    }
                }

                if (!found)
                    cout << "Vehicle not found!\n";
            }

            else if (choice == 5)
            {
                Customer c;
                c.registerCustomer();

                bool found = false;
                for (int i = 0; i < customers.size(); i++)
                {
                    if (customers[i].customerID == c.customerID)
                        found = true;
                }

                if (found)
                    throw "Duplicate customer ID";

                customers.push_back(c);
            }

            else if (choice == 6)
            {
                if (customers.empty())
                    cout << "No customers found!\n";

                for (int i = 0; i < customers.size(); i++)
                    customers[i].display();
            }

            else if (choice == 7)
            {
                Reservation r;
                r.createReservation();

                bool vehicleFound = false;
                bool customerFound = false;
                bool available = false;
                bool duplicate = false;

                for (int i = 0; i < vehicles.size(); i++)
                {
                    if (vehicles[i].vehicleID == r.vehicleID)
                    {
                        vehicleFound = true;
                        if (vehicles[i].status == "Available")
                            available = true;
                    }
                }

                for (int i = 0; i < customers.size(); i++)
                {
                    if (customers[i].customerID == r.customerID)
                    {
                        customerFound = true;
                        if (!customers[i].validLicense())
                            throw "Invalid license";
                    }
                }

                for (int i = 0; i < reservations.size(); i++)
                {
                    if (reservations[i].reservationID == r.reservationID)
                        duplicate = true;

                    if (reservations[i].vehicleID == r.vehicleID &&
                        reservations[i].bookingStatus == "Booked")
                        duplicate = true;
                }

                if (!vehicleFound)
                    throw "Vehicle ID not found";

                if (!customerFound)
                    throw "Customer ID not found";

                if (!available)
                    throw "Vehicle is not available";

                if (duplicate)
                    throw "Duplicate reservation or vehicle already booked";

                reservations.push_back(r);

                for (int i = 0; i < vehicles.size(); i++)
                    if (vehicles[i].vehicleID == r.vehicleID)
                        vehicles[i].status = "Booked";

                cout << "Reservation created successfully!\n";
            }

            else if (choice == 8)
            {
                int id;
                cout << "Enter Reservation ID: ";
                cin >> id;

                bool found = false;

                for (int i = 0; i < reservations.size(); i++)
                {
                    if (reservations[i].reservationID == id &&
                        reservations[i].bookingStatus == "Booked")
                    {
                        reservations[i].cancelReservation();

                        for (int j = 0; j < vehicles.size(); j++)
                            if (vehicles[j].vehicleID ==
                                reservations[i].vehicleID)
                                vehicles[j].status = "Available";

                        found = true;
                    }
                }

                if (!found)
                    cout << "Reservation not found or already cancelled!\n";
            }

            else if (choice == 9)
            {
                Rental r;
                r.vehicleHandover();

                bool found = false;

                for (int i = 0; i < vehicles.size(); i++)
                {
                    if (vehicles[i].vehicleID == r.vehicleID &&
                        vehicles[i].status == "Booked")
                    {
                        found = true;
                        vehicles[i].status = "Rented";
                    }
                }

                if (!found)
                    throw "Vehicle is not booked";

                r.recordReturn();

                for (int i = 0; i < vehicles.size(); i++)
                    if (vehicles[i].vehicleID == r.vehicleID)
                        vehicles[i].status = "Available";
            }

            else if (choice == 10)
            {
                int id, days;
                double rate;
                bool found = false;

                cout << "Enter Vehicle ID: ";
                cin >> id;

                for (int i = 0; i < vehicles.size(); i++)
                {
                    if (vehicles[i].vehicleID == id)
                    {
                        rate = vehicles[i].rentalRate;
                        found = true;
                    }
                }

                if (!found)
                    throw "Vehicle not found";

                cout << "Enter Rental Days: ";
                cin >> days;

                if (days <= 0)
                    throw "Invalid rental days";

                Invoice invoice;
                invoice.calculateCharges(rate, days);
                invoice.generateInvoice();
            }

            else if (choice == 11)
            {
                Maintenance m;
                m.scheduleMaintenance();

                bool found = false;

                for (int i = 0; i < vehicles.size(); i++)
                {
                    if (vehicles[i].vehicleID == m.vehicleID)
                    {
                        vehicles[i].status = "Maintenance";
                        found = true;
                    }
                }

                if (!found)
                    throw "Vehicle not found";

                cout << "Maintenance scheduled successfully!\n";
            }

            else if (choice == 12)
            {
                report.generate(vehicles.size(),
                                customers.size(),
                                reservations.size());
            }

            else if (choice == 13)
            {
                fm.saveRecords(vehicles, customers);
            }

            else if (choice != 0)
            {
                cout << "Invalid menu choice!\n";
            }
        }

        catch (const char* error)
        {
            cout << "Error: " << error << endl;
        }

    } while (choice != 0);

    try
    {
        fm.saveRecords(vehicles, customers);
    }
    catch (const char* error)
    {
        cout << "Error: " << error << endl;
    }

    cout << "Thank you!\n";
    return 0;
}