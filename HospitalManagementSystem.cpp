#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

class Person {
protected:
    string name;
    int age;
    string address;
    string phoneNumber;

public:
    Person() : name("N/A"), age(0), address("N/A"), phoneNumber("000") {}
    Person(string n, int a, string addr, string p) : name(n), age(a), address(addr), phoneNumber(p) {}

    virtual void displayInfo() = 0; // pure virtual
    virtual ~Person() {}

    string getName() { return name; }
};
class Employee : public Person {
protected:
    int employeeID;
    double salary;

public:
    Employee() : Person(), employeeID(0), salary(0.0) {}
    Employee(string n, int a, string addr, string p, int id, double s) : Person(n, a, addr, p), employeeID(id), salary(s) {}

    virtual void calculateSalary() { cout << "Base salary: " << salary << endl; }
};

class Doctor : public Employee {
private:
    string specialization;
    string licenseNumber;

public:
    Doctor() : Employee(), specialization("General"), licenseNumber("N/A") {}
    Doctor(string n, int a, string addr, string p, int id, double s, string spec, string lic)
        : Employee(n, a, addr, p, id, s), specialization(spec), licenseNumber(lic) {}

    void displayInfo() override {
        cout << "[Doctor] ID: " << employeeID << " | Name: " << name
             << " | Specialization: " << specialization << endl;
    }

    void calculateSalary() override {
        cout << "Doctor Salary (Base + Bonus): " << salary + 5000 << endl;
    }

    void saveToFile() {
        ofstream fout("doctors.txt", ios::app);
        fout << employeeID << " " << name << " " << age << " " << specialization << " " << licenseNumber << endl;
        fout.close();
    }
};
class Patient : public Person {
private:
    int patientID;
    string bloodGroup;

public:
    Patient() : Person(), patientID(0), bloodGroup("N/A") {}
    Patient(string n, int a, string addr, string p, int id, string bg) : Person(n, a, addr, p), patientID(id), bloodGroup(bg) {}

    void displayInfo() override {
        cout << "[Patient] ID: " << patientID << " | Name: " << name
             << " | Blood Group: " << bloodGroup << endl;
    }

    void saveToFile() {
        ofstream fout("patients.txt", ios::app);
        fout << patientID << " " << name << " " << age << " " << bloodGroup << endl;
        fout.close();
    }
};
class Room {
public:
    int roomNum;
    bool isOccupied;

    Room() : roomNum(101), isOccupied(false) {}
    Room(int r) : roomNum(r), isOccupied(false) {}

    void checkStatus() {
        cout << "Room " << roomNum << (isOccupied ? ": Occupied" : ": Available") << endl;
    }
};
class Appointment {
private:
    int apptID;
    Patient* patient;
    Doctor* doctor;   
    string time;

public:
    Appointment(int id, Patient* p, Doctor* d, string t) : apptID(id), patient(p), doctor(d), time(t) {}

    void saveToFile() {
        ofstream fout("appointments.txt", ios::app);
        fout << apptID << " " << patient->getName() << " " << doctor->getName() << " " << time << endl;
        fout.close();
    }

    static void viewAll() {
        ifstream fin("appointments.txt");
        int id; string p, d, t;
        cout << "\n--- Appointment Schedule ---" << endl;
        while (fin >> id >> p >> d >> t) {
            cout << "ID: " << id << " | Patient: " << p << " | Doctor: " << d << " | Time: " << t << endl;
        }
        fin.close();
    }
};
class MedicalRecord {
public:
    void addEntry(string pName, string diag, string meds) {
        ofstream fout("history.txt", ios::app);
        fout << pName << " " << diag << " " << meds << endl;
        fout.close();
    }
};
class Bill {
public:
    void generate(string pName, double fee) {
        cout << "Invoice: " << pName << " | Consultation Fee: " << fee << endl;
    }
    void generate(string pName, double fee, double roomCharge) {
        cout << "Invoice: " << pName << " | Total (Fee + Room): " << fee + roomCharge << endl;
    }
};

// ==================== HOSPITAL CLASS ====================
class Hospital {
private:
    Room rooms[5]; // Composition: Hospital owns 5 rooms

public:
    void assignRoom(int index) {
        if(index >= 0 && index < 5) {
            if(!rooms[index].isOccupied) {
                rooms[index].isOccupied = true;
                cout << "Room " << rooms[index].roomNum << " assigned to next patient." << endl;
            } else {
                cout << "Room " << rooms[index].roomNum << " is already occupied!" << endl;
            }
        }
    }

    void showRooms() {
        for(int i = 0; i < 5; i++) rooms[i].checkStatus();
    }
    void adminPortal() {
        int choice;
        do {
            cout << "\n====== ADMIN DASHBOARD ======" << endl;
            cout << "1. Register New Doctor" << endl;
            cout << "2. Register New Patient" << endl;
            cout << "3. View All Registered Doctors" << endl;
            cout << "4. View All Registered Patients" << endl;
            cout << "5. Generate Consultation Bill" << endl;
            cout << "6. Assign Hospital Room" << endl;
            cout << "0. Logout" << endl;

            cout << "Choice: ";
            while (!(cin >> choice)) {
                cin.clear();
                cin.ignore(1000, '\n');
                cout << "Invalid input! Enter number 0-6: ";
            }

            switch(choice) {
                case 1: {
                    string n, addr, p, spec, lic; int a, id; double s;
                    cout << "Name: "; cin >> n;
                    cout << "Age: "; while (!(cin >> a)) { cin.clear(); cin.ignore(1000,'\n'); cout << "Invalid! Enter number: "; }
                    cout << "ID: "; while (!(cin >> id)) { cin.clear(); cin.ignore(1000,'\n'); cout << "Invalid! Enter number: "; }
                    cout << "Salary: "; while (!(cin >> s)) { cin.clear(); cin.ignore(1000,'\n'); cout << "Invalid! Enter number: "; }
                    cout << "Spec: "; cin >> spec; cout << "Lic: "; cin >> lic;
                    Doctor* d = new Doctor(n, a, "UET KSK", "0300", id, s, spec, lic);
                    d->saveToFile();
                    delete d;
                    cout << "Doctor saved successfully!" << endl;
                    break;
                }
                case 2: {
                    string n, bg; int a, id;
                    cout << "Patient Name: "; cin >> n;
                    cout << "Age: "; while (!(cin >> a)) { cin.clear(); cin.ignore(1000,'\n'); cout << "Invalid! Enter number: "; }
                    cout << "ID: "; while (!(cin >> id)) { cin.clear(); cin.ignore(1000,'\n'); cout << "Invalid! Enter number: "; }
                    cout << "Blood Group: "; cin >> bg;
                    Patient p(n, a, "UET KSK", "0311", id, bg);
                    p.saveToFile();
                    cout << "Patient saved successfully!" << endl;
                    break;
                }
                case 3: {
                    ifstream fin("doctors.txt");
                    string n, spec, lic; int a, id;
                    cout << "\n--- DOCTOR LIST ---" << endl;
                    while(fin >> id >> n >> a >> spec >> lic) 
                        cout << "ID: " << id << " | Name: " << n << " | Spec: " << spec << endl;
                    fin.close();
                    break;
                }
                case 4: {
                    ifstream fin("patients.txt");
                    string n, bg; int a, id;
                    cout << "\n--- PATIENT LIST ---" << endl;
                    while(fin >> id >> n >> a >> bg) 
                        cout << "ID: " << id << " | Name: " << n << " | Blood: " << bg << endl;
                    fin.close();
                    break;
                }
                case 5: {
                    Bill b; string pn; double fee;
                    cout << "Patient Name: "; cin >> pn;
                    cout << "Fee: "; while (!(cin >> fee)) { cin.clear(); cin.ignore(1000,'\n'); cout << "Invalid! Enter number: "; }
                    b.generate(pn, fee);
                    break;
                }
                case 6:
                    showRooms();
                    int rIndex;
                    cout << "Enter Room Index to Assign (0-4): "; 
                    while (!(cin >> rIndex)) { cin.clear(); cin.ignore(1000,'\n'); cout << "Invalid! Enter number: "; }
                    assignRoom(rIndex);
                    break;
                case 0: break;
                default: cout << "Please enter valid option 0-6." << endl;
            }
        } while(choice != 0);
    }
    void doctorPortal() {
        int choice;
        do {
            cout << "\n====== DOCTOR DASHBOARD ======" << endl;
            cout << "1. Book Appointment" << endl;
            cout << "2. View Scheduled Appointments" << endl;
            cout << "3. Add Patient Medical Record" << endl;
            cout << "4. View All Medical Histories" << endl;
            cout << "5. Check My Salary (Calculate)" << endl;
            cout << "6. View My Profile Info" << endl;
            cout << "0. Logout" << endl;

            cout << "Choice: ";
            while (!(cin >> choice)) { cin.clear(); cin.ignore(1000,'\n'); cout << "Invalid! Enter number: "; }

            switch(choice) {
                case 1: {
                    int id; string t, pName, dName;
                    cout << "Appt ID: "; while (!(cin >> id)) { cin.clear(); cin.ignore(1000,'\n'); cout << "Invalid! Enter number: "; }
                    cout << "Patient Name: "; cin >> pName;
                    cout << "Doctor Name: "; cin >> dName;
                    cout << "Time: "; cin >> t;

                    Patient p(pName, 30, "UET", "0311", id, "O+");
                    Doctor d(dName, 40, "UET", "0322", 101, 80000, "Heart", "LIC-99");
                    Appointment a(id, &p, &d, t);
                    a.saveToFile();
                    break;
                }
                case 2:
                    Appointment::viewAll();
                    break;
                case 3: {
                    MedicalRecord mr; string p, dg, med;
                    cout << "Patient Name: "; cin >> p;
                    cout << "Diagnosis: "; cin >> dg;
                    cout << "Meds: "; cin >> med;
                    mr.addEntry(p, dg, med);
                    break;
                }
                case 4: {
                    ifstream fin("history.txt");
                    string p, dg, med;
                    cout << "\n--- HISTORIES ---" << endl;
                    while(fin >> p >> dg >> med) cout << p << " | Diag: " << dg << " | Meds: " << med << endl;
                    fin.close();
                    break;
                }
                case 5: {
                    Doctor d; d.calculateSalary();
                    break;
                }
                case 6: {
                    Doctor d("Dr. Umair", 19, "UET", "0322", 101, 80000, "Heart", "LIC-99");
                    d.displayInfo();
                    break;
                }
                case 0: break;
                default: cout << "Enter valid option 0-6." << endl;
            }
        } while(choice != 0);
    }
};
int main() {
    Hospital uetHospital;
    int mode;

    while(true) {
        cout << "\n==========================================" << endl;
        cout << "   WELCOME TO UET HOSPITAL SYSTEM (HMS)" << endl;
        cout << "==========================================" << endl;
        cout << "1. Login as Admin" << endl;
        cout << "2. Login as Doctor" << endl;
        cout << "3. Exit System" << endl;

        cout << "Choice: ";
        while (!(cin >> mode)) {
            cin.clear(); cin.ignore(1000,'\n'); 
            cout << "Invalid input! Enter 1, 2, or 3: ";
        }

        if(mode == 1) {
            string u, p;
            cout << "User: "; cin >> u; cout << "Pass: "; cin >> p;
            if(u == "admin" && p == "123") uetHospital.adminPortal();
            else cout << "Error: Wrong Credentials!" << endl;
        } 
        else if(mode == 2) {
            string lic;
            cout << "Enter License ID: "; cin >> lic;
            if(lic == "DOC123") uetHospital.doctorPortal();
            else cout << "Error: Unregistered Doctor!" << endl;
        } 
        else if(mode == 3) {
            cout << "Saving records and closing..." << endl;
            break;
        } 
        else {
            cout << "Please select 1, 2, or 3." << endl;
        }
    }

    return 0;
}
