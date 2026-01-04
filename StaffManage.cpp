#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <fstream>
#include <algorithm>

// Disath Damviru Nammuniarachchi - 10663934

using namespace std;

class StaffMember {
private:
    int employeeID;
    string fullName;
    string jobTitle;
    double salary;

public:
    // constructors
    StaffMember(int id, string name, string role, double sal) 
        : employeeID(id), fullName(name), jobTitle(role), salary(sal) {}

    // Getters
    int getID() const { return employeeID; }
    string getName() const { return fullName; }
    string getRole() const { return jobTitle; }
    double getSalary() const { return salary; }

    // Display method
    void displayInfo() const {
        cout << "ID: " << employeeID 
             << " | Name: " << fullName 
             << " | Role: " << jobTitle 
             << " | Salary: $" << salary << endl;
    }

    string toFileString() const {
        return to_string(employeeID) + "," + fullName + "," + jobTitle + "," + to_string(salary);
    }
};

class DirectoryManager {
private:
    // demonstation of goof feature (RAII and smart pointer)
    // using unique_ptr = removes all memory automatically once a item is been deleted
    vector<unique_ptr<StaffMember>> staffList; 

public:
    // Adds new employees
    void addEmployee(int id, string name, string role, double salary) {
        staffList.push_back(make_unique<StaffMember>(id, name, role, salary));
        cout << ">> Success: Employee added.\n";
    }

    // Displays all the employees
    void displayAll() const {
        if (staffList.empty()) {
            cout << ">> Directory is empty.\n";
            return;
        }
        cout << "\n  Staff Directory  \n";
        for (const auto& staff : staffList) {
            staff->displayInfo();
        }
        cout << "-----------------------\n";
    }

    void removeEmployee(int id) {
        auto it = remove_if(staffList.begin(), staffList.end(), 
            [id](const unique_ptr<StaffMember>& staff) {
                return staff->getID() == id;
            });

        if (it != staffList.end()) {
            staffList.erase(it, staffList.end());
            cout << ">> Success: Employee ID " << id << " removed.\n";
        } else {
            cout << ">> Error: Employee ID not found.\n";
        }
    }

    // Saves data to file
    void saveDirectory(const string& filename) {
        ofstream outFile(filename);
        if (outFile.is_open()) {
            for (const auto& staff : staffList) {
                outFile << staff->getID() << "\n" 
                        << staff->getName() << "\n"
                        << staff->getRole() << "\n"
                        << staff->getSalary() << "\n";
            }
            outFile.close();
            cout << ">> Data saved to " << filename << endl;
        } else {
            cout << ">> Error: Could not save to file.\n";
        }
    }

    // preloads data from the file
    void loadDirectory(const string& filename) {
        ifstream inFile(filename);
        if (inFile.is_open()) {
            staffList.clear(); // Clears the current list before loading
            int id;
            string name, role;
            double salary;

            while (inFile >> id) {
                inFile.ignore();
                getline(inFile, name);
                getline(inFile, role);
                inFile >> salary;
                addEmployee(id, name, role, salary);
            }
            inFile.close();
            cout << ">> Data loaded from " << filename << endl;
        } else {
            cout << ">> Warning: No save file found (starting fresh).\n";
        }
    }
};

int main() {
    DirectoryManager dm;
    int choice;
    
    //loads existing data on startup
    dm.loadDirectory("staff_data.txt");

    do {
        cout << "\n StaffManage System \n";
        cout << "1. Add Employee\n";
        cout << "2. View Directory\n";
        cout << "3. Remove Employee\n";
        cout << "4. Save & Exit\n";
        cout << "Enter choice: ";
        
        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (choice) {
            case 1: {
                int id;
                string name, role;
                double salary;
                
                cout << "Enter ID: ";
                cin >> id;
                cin.ignore(); // clears buffer
                cout << "Enter Name: ";
                getline(cin, name);
                cout << "Enter Role: ";
                getline(cin, role);
                cout << "Enter Salary: ";
                cin >> salary;
                
                dm.addEmployee(id, name, role, salary);
                break;
            }
            case 2:
                dm.displayAll();
                break;
            case 3: {
                int id;
                cout << "Enter ID to remove: ";
                cin >> id;
                dm.removeEmployee(id);
                break;
            }
            case 4:
                dm.saveDirectory("staff_data.txt");
                cout << "Exiting...\n";
                break;
            default:
                cout << "Invalid option. Try again.\n";
        }
    } while (choice != 4);

    return 0;
}
