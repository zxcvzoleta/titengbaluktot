#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <string>
#include <iomanip>

using namespace std;

struct EmployeeRecord {
    int id;
    string fullname;
    string email;
    string jobTitle;
    string department;
};

enum Menu { ADD = 1, VIEW, SEARCH, DELETE, PAYROLL, EXIT };

class NexPayEngine {
private:
    const string fileName = "payrollRecords.txt";

public:
    void addRecord() {
        EmployeeRecord e;
        ofstream file(fileName, ios::app);
        if (!file) return;
        cout << "Enter ID: "; cin >> e.id; cin.ignore();
        cout << "Enter Name: "; getline(cin, e.fullname);
        cout << "Enter Email: "; getline(cin, e.email);
        cout << "Enter Position: "; getline(cin, e.jobTitle);
        cout << "Enter Dept: "; getline(cin, e.department);
        file << e.id << "|" << e.fullname << "|" << e.email << "|" << e.jobTitle << "|" << e.department << endl;
        file.close();
        cout << "\nSuccess!" << endl;
    }

    void viewRecords() {
        ifstream file(fileName);
        if (!file) { cout << "No records found.\n"; return; }
        string line;
        cout << "\n" << setfill('-') << setw(85) << "-" << setfill(' ') << endl;
        cout << left << setw(10) << "ID" << " | " << setw(20) << "NAME" << " | " << setw(20) << "EMAIL" << " | " << setw(15) << "POSITION" << " | " << "DEPT" << endl;
        cout << setfill('-') << setw(85) << "-" << setfill(' ') << endl;
        while (getline(file, line)) {
            stringstream ss(line);
            string id, name, email, job, dept;
            getline(ss, id, '|'); getline(ss, name, '|'); getline(ss, email, '|'); getline(ss, job, '|'); getline(ss, dept, '|');
            cout << left << setw(10) << id << " | " << setw(20) << name << " | " << setw(20) << email << " | " << setw(15) << job << " | " << dept << endl;
        }
        cout << setfill('-') << setw(85) << "-" << setfill(' ') << endl;
        file.close();
    }

  
    void runPayrollSystem() {
        string name;
        float hours, rate;
        float grossPay, tax, netPay;

        cin.ignore();
        cout << "\nPayroll System for Employees" << endl;
        cout << "Enter employee name: ";
        getline(cin, name);

        cout << "Enter hours worked: ";
        cin >> hours;

        cout << "Enter hourly rate: ";
        cin >> rate;

        grossPay = hours * rate;
        tax = grossPay * 0.10;   // 10% tax
        netPay = grossPay - tax;

        cout << fixed << setprecision(2);
        cout << "\nPayroll Summary" << endl;
        cout << "Employee Name: " << name << endl;
        cout << "Gross Pay: " << grossPay << endl;
        cout << "Tax: " << tax << endl;
        cout << "Net Pay: " << netPay << endl;
    }

    void searchRecord() {
        int targetId;
        cout << "Enter ID to search: "; cin >> targetId;
        ifstream file(fileName);
        string line;
        bool found = false;
        while (getline(file, line)) {
            stringstream ss(line);
            string sid; getline(ss, sid, '|');
            if (stoi(sid) == targetId) { cout << "\nRecord Found: " << line << endl; found = true; break; }
        }
        if (!found) cout << "Record not found.\n";
        file.close();
    }

    void deleteRecord() {
        int id; cout << "Enter ID to Delete: "; cin >> id;
        ifstream file(fileName);
        ofstream temp("temp.txt");
        string line; bool found = false;
        while (getline(file, line)) {
            stringstream ss(line); string sid; getline(ss, sid, '|');
            if (stoi(sid) != id) temp << line << endl;
            else found = true;
        }
        file.close(); temp.close();
        remove(fileName.c_str()); rename("temp.txt", fileName.c_str());
        if (found) cout << "Deleted successfully.\n";
    }
};

int main() {
    NexPayEngine engine;
    int choice;
    do {
        cout << "\n=== NEXPAY BACKEND SYSTEM ===\n";
        cout << "1. Add Employee\n2. View All\n3. Search\n4. Delete\n5. Run Payroll\n6. Exit\nChoice: ";
        cin >> choice;
        switch (choice) {
            case ADD: engine.addRecord(); break;
            case VIEW: engine.viewRecords(); break;
            case SEARCH: engine.searchRecord(); break;
            case DELETE: engine.deleteRecord(); break;
            case PAYROLL: engine.runPayrollSystem(); break;
        }
    } while (choice != EXIT);
    return 0;
}
