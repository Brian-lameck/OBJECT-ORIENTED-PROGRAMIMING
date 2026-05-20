/*
====================================================
        CAR HIRING MANAGEMENT SYSTEM
=================================================
*/

#include <iostream>
#include <vector>
#include <iomanip>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

/* =========================================
            FRONTEND FUNCTIONS
========================================= */

void color(int c)
{
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
#endif
}

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void line()
{
    cout << "====================================================\n";
}

void title(string text)
{
    line();
    cout << "\t" << text << endl;
    line();
}

void loading()
{
    cout << "\nLoading System";

    for(int i=0; i<5; i++)
    {
        cout << ".";
#ifdef _WIN32
        Sleep(300);
#endif
    }

    cout << "\n";
}

/* =========================================
                BASE CLASS
========================================= */

class Person
{
protected:
    string name;
    string phone;

public:
    void setPerson(string n, string p)
    {
        name = n;
        phone = p;
    }

    void displayPerson()
    {
        cout << left << setw(20) << name
             << setw(15) << phone;
    }
};

/* =========================================
                CUSTOMER CLASS
========================================= */

class Customer : public Person
{
private:
    int customerID;

public:
    Customer(int id = 0, string n = "", string p = "")
    {
        customerID = id;
        name = n;
        phone = p;
    }

    int getID()
    {
        return customerID;
    }

    void display()
    {
        cout << left
             << setw(10) << customerID;

        displayPerson();

        cout << endl;
    }
};

/* =========================================
                CAR CLASS
========================================= */

class Car
{
private:
    int carID;
    string brand;
    string model;
    double rentPerDay;
    bool rented;

public:
    Car(int id = 0, string b = "", string m = "", double r = 0)
    {
        carID = id;
        brand = b;
        model = m;
        rentPerDay = r;
        rented = false;
    }

    int getID()
    {
        return carID;
    }

    bool isRented()
    {
        return rented;
    }

    void rentCar()
    {
        rented = true;
    }

    void returnCar()
    {
        rented = false;
    }

    double getRent()
    {
        return rentPerDay;
    }

    string getBrand()
    {
        return brand;
    }

    string getModel()
    {
        return model;
    }

    void display()
    {
        cout << left
             << setw(8) << carID
             << setw(15) << brand
             << setw(15) << model
             << setw(12) << rentPerDay
             << setw(12) << (rented ? "Rented" : "Available")
             << endl;
    }
};

/* =========================================
            RENTAL CLASS
========================================= */

class Rental
{
private:
    int customerID;
    int carID;
    int days;
    double total;

public:
    Rental(int cID, int car, int d, double t)
    {
        customerID = cID;
        carID = car;
        days = d;
        total = t;
    }

    void display()
    {
        cout << left
             << setw(15) << customerID
             << setw(15) << carID
             << setw(10) << days
             << setw(10) << total
             << endl;
    }

    int getCarID()
    {
        return carID;
    }
};

/* =========================================
            MAIN SYSTEM CLASS
========================================= */

class CarHiringSystem
{
private:
    vector<Car> cars;
    vector<Customer> customers;
    vector<Rental> rentals;

public:

    // Constructor
    CarHiringSystem()
    {
        // Sample Cars
        cars.push_back(Car(1, "Toyota", "Corolla", 50));
        cars.push_back(Car(2, "Honda", "Civic", 60));
        cars.push_back(Car(3, "BMW", "X5", 120));

        // Sample Customers
        customers.push_back(Customer(1, "Ali", "03001234567"));
        customers.push_back(Customer(2, "Ahmed", "03111234567"));
    }

    /* =========================================
                ADD CAR
    ========================================= */

    void addCar()
    {
        clearScreen();
        title("ADD NEW CAR");

        int id;
        string brand, model;
        double rent;

        cout << "Enter Car ID: ";
        cin >> id;

        cin.ignore();

        cout << "Enter Brand: ";
        getline(cin, brand);

        cout << "Enter Model: ";
        getline(cin, model);

        cout << "Enter Rent Per Day: ";
        cin >> rent;

        cars.push_back(Car(id, brand, model, rent));

        color(10);
        cout << "\nCar Added Successfully!\n";
        color(7);
    }

    /* =========================================
                SHOW CARS
    ========================================= */

    void showCars()
    {
        clearScreen();
        title("AVAILABLE CARS");

        cout << left
             << setw(8) << "ID"
             << setw(15) << "Brand"
             << setw(15) << "Model"
             << setw(12) << "Rent/Day"
             << setw(12) << "Status"
             << endl;

        line();

        for(Car &c : cars)
        {
            c.display();
        }
    }

    /* =========================================
                REGISTER CUSTOMER
    ========================================= */

    void registerCustomer()
    {
        clearScreen();
        title("REGISTER CUSTOMER");

        int id;
        string name, phone;

        cout << "Enter Customer ID: ";
        cin >> id;

        cin.ignore();

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Phone: ";
        getline(cin, phone);

        customers.push_back(Customer(id, name, phone));

        color(10);
        cout << "\nCustomer Registered Successfully!\n";
        color(7);
    }

    /* =========================================
                RENT CAR
    ========================================= */

    void rentCar()
    {
        clearScreen();
        title("RENT A CAR");

        int carID, customerID, days;

        cout << "Enter Car ID: ";
        cin >> carID;

        cout << "Enter Customer ID: ";
        cin >> customerID;

        cout << "Enter Number of Days: ";
        cin >> days;

        for(Car &c : cars)
        {
            if(c.getID() == carID)
            {
                if(c.isRented())
                {
                    color(12);
                    cout << "\nCar Already Rented!\n";
                    color(7);
                    return;
                }

                c.rentCar();

                double total = days * c.getRent();

                rentals.push_back(
                    Rental(customerID, carID, days, total)
                );

                color(10);
                cout << "\nCar Rented Successfully!\n";
                cout << "Total Cost: $" << total << endl;
                color(7);

                return;
            }
        }

        color(12);
        cout << "\nCar Not Found!\n";
        color(7);
    }

    /* =========================================
                RETURN CAR
    ========================================= */

    void returnCar()
    {
        clearScreen();
        title("RETURN CAR");

        int carID;

        cout << "Enter Car ID: ";
        cin >> carID;

        for(Car &c : cars)
        {
            if(c.getID() == carID)
            {
                c.returnCar();

                color(10);
                cout << "\nCar Returned Successfully!\n";
                color(7);

                return;
            }
        }

        color(12);
        cout << "\nCar Not Found!\n";
        color(7);
    }

    /* =========================================
                SHOW RENTALS
    ========================================= */

    void showRentals()
    {
        clearScreen();
        title("RENTED CARS");

        cout << left
             << setw(15) << "Customer ID"
             << setw(15) << "Car ID"
             << setw(10) << "Days"
             << setw(10) << "Total"
             << endl;

        line();

        for(Rental &r : rentals)
        {
            r.display();
        }
    }

    /* =========================================
                    MENU
    ========================================= */

    void menu()
    {
        int choice;

        do
        {
            clearScreen();

            color(11);

            title("CAR HIRING MANAGEMENT SYSTEM");

            color(14);

            cout << "1. Add New Car\n";
            cout << "2. Display Cars\n";
            cout << "3. Register Customer\n";
            cout << "4. Rent A Car\n";
            cout << "5. Return Car\n";
            cout << "6. Show Rented Cars\n";
            cout << "7. Exit\n";

            line();

            color(7);

            cout << "Enter Choice: ";
            cin >> choice;

            switch(choice)
            {
                case 1:
                    addCar();
                    break;

                case 2:
                    showCars();
                    break;

                case 3:
                    registerCustomer();
                    break;

                case 4:
                    rentCar();
                    break;

                case 5:
                    returnCar();
                    break;

                case 6:
                    showRentals();
                    break;

                case 7:
                    color(10);
                    cout << "\nThank You For Using The System!\n";
                    color(7);
                    break;

                default:
                    color(12);
                    cout << "\nInvalid Choice!\n";
                    color(7);
            }

            if(choice != 7)
            {
                cout << "\nPress Enter To Continue...";
                cin.ignore();
                cin.get();
            }

        } while(choice != 7);
    }
};

/* =========================================
                    MAIN
========================================= */

int main()
{
    loading();

    CarHiringSystem system;

    system.menu();

    return 0;
}