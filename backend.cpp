#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

enum Role { USER = 1, ADMIN = 2, SUPER_ADMIN = 3 };
enum Menu { ADD = 1, VIEW, SEARCH, DELETE, PAYROLL, EXIT };

struct EmployeeRecord {
    int id;
    string fullname;
    string email;
    string jobTitle;
    string department;
    int role; 
};

class NexPayEngine {
private:
    const string fileName = "payrollRecords.txt";
    int currentUserRole = USER; 

public:
    bool login() {
        string pass;
        cout << "\n=== NEXPAY SECURITY GATE ===\n";
        cout << "Enter Password (Press Enter for Guest/User access): ";
        
        cin.ignore();
        getline(cin, pass);

        if (pass == "master") {
            currentUserRole = SUPER_ADMIN;
            cout << "Access Granted: [SUPER ADMIN]\n";
            return true;
        } else if (pass == "admin") {
            currentUserRole = ADMIN;
            cout << "Access Granted: [ADMIN]\n";
            return true;
        } else if (pass == "" || pass == " ") {
            currentUserRole = USER;
            cout << "Access Granted: [USER]\n";
            return true;
        }
        
        currentUserRole = USER;
        cout << "Access Granted: [USER]\n";
        return true;
    }

    void addRecord() {
        if (currentUserRole < ADMIN) {
            cout << "\n[!] Access Denied: Requires Admin role.\n";
            return;
        }
        EmployeeRecord e;
        ofstream file(fileName, ios::app);
        if (!file) return;

        cout << "\n--- ADD NEW EMPLOYEE ---\n";
        
        cout << "Enter ID (Numbers only): ";
        while (!(cin >> e.id)) {
            cout << "[!] Error: Enter a valid number for ID: ";
            cin.clear();
            cin.ignore(100, '\n');
        }
        
        cin.ignore(); 
        cout << "Enter Name: "; getline(cin, e.fullname);
        cout << "Enter Email: "; getline(cin, e.email);
        cout << "Enter Position: "; getline(cin, e.jobTitle);
        cout << "Enter Dept: "; getline(cin, e.department);
        
        cout << "Assign Role (1:User, 2:Admin, 3:Super): ";
        while (!(cin >> e.role) || e.role < 1 || e.role > 3) {
            cout << "[!] Invalid Role. Enter 1, 2, or 3: ";
            cin.clear();
            cin.ignore(100, '\n');
        }

        file << e.id << "|" << e.fullname << "|" << e.email << "|" 
             << e.jobTitle << "|" << e.department << "|" << e.role << endl;
        file.close();
        cout << "\nRecord Saved Successfully!\n";
    }

    void viewRecords() {
        ifstream file(fileName);
        if (!file || file.peek() == ifstream::traits_type::eof()) {
            cout << "\n[!] No records found.\n";
            return;
        }
        
        string line;
        cout << "\n" << string(80, '=') << endl;
        cout << left << setw(6) << "ID" << " | " 
             << setw(15) << "NAME" << " | " 
             << setw(20) << "EMAIL" << " | " 
             << setw(12) << "ROLE" << " | " 
             << "DEPT" << endl;
        cout << string(80, '-') << endl;

        while (getline(file, line)) {
            if (line.empty()) continue;

            stringstream ss(line);
            string id, name, email, job, dept, role;
            
            if(getline(ss, id, '|') && getline(ss, name, '|') && 
               getline(ss, email, '|') && getline(ss, job, '|') && 
               getline(ss, dept, '|') && getline(ss, role, '|')) {
                
                string rName = (role == "3") ? "S.Admin" : (role == "2" ? "Admin" : "User");

                cout << left << setw(6) << id << " | " 
                     << setw(15) << name << " | " 
                     << setw(20) << email << " | " 
                     << setw(12) << rName << " | " 
                     << dept << endl;
            }
        }
        cout << string(80, '=') << endl;
        file.close();
    }

    void runPayroll() {
        if (currentUserRole < ADMIN) {
            cout << "\n[!] Access Denied: Admin level required.\n";
            return;
        }
        string name;
        float hours, rate, gross, tax, net;

        cin.ignore();
        cout << "\n--- PAYROLL CALCULATOR ---\n";
        cout << "Employee Name: "; getline(cin, name);
        cout << "Hours Worked: "; cin >> hours;
        cout << "Hourly Rate: "; cin >> rate;

        gross = hours * rate;
        tax = gross * 0.10; 
        net = gross - tax;

        cout << fixed << setprecision(2);
        cout << "\nPAYROLL SUMMARY\n" << string(20, '-') << endl;
        cout << "Employee: " << name << endl;
        cout << "Net Pay:  P" << net << " (Tax: P" << tax << ")\n";
    }

    void deleteRecord() {
        if (currentUserRole < SUPER_ADMIN) {
            cout << "\n[!] Critical Error: Super Admin privileges required.\n";
            return;
        }
        int targetId;
        cout << "Enter ID to Delete: "; 
        if(!(cin >> targetId)) { cin.clear(); cin.ignore(100, '\n'); return; }

        ifstream file(fileName);
        ofstream temp("temp.txt");
        string line; bool found = false;
        
        while (getline(file, line)) {
            if (line.empty()) continue;
            stringstream ss(line); 
            string sid; getline(ss, sid, '|');
            
            if (!sid.empty() && stoi(sid) != targetId) {
                temp << line << endl;
            } else {
                found = true;
            }
        }
        file.close(); temp.close();
        remove(fileName.c_str()); rename("temp.txt", fileName.c_str());
        
        if (found) cout << "\nRecord deleted successfully.\n";
        else cout << "\nID not found.\n";
    }
};

int main() {
    NexPayEngine engine;
    if (!engine.login()) return 0; 

    int choice;
    do {
        cout << "\n=== NEXPAY BACKEND SYSTEM ===\n";
        cout << "1. Add Employee\n2. View List\n3. Search\n4. Delete (S.Admin)\n5. Payroll (Admin)\n6. Exit\n";
        cout << "Choice: ";
        
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(100, '\n');
            continue;
        }

        switch (choice) {
            case ADD: engine.addRecord(); break;
            case VIEW: engine.viewRecords(); break;
            case DELETE: engine.deleteRecord(); break;
            case PAYROLL: engine.runPayroll(); break;
        }
    } while (choice != 6);

    return 0;
}

