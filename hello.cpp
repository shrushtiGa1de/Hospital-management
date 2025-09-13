#include <iostream>
#include <vector>
#include <string>
#include <queue>
using namespace std;

// Structure to represent a patient
struct Patient {
    string name;
    int id;
    string doctor;
    string appointmentTime;
    bool isSerious;

    // Constructor
    Patient(string _name, string _doctor, string _appointmentTime, bool _isSerious)
        : name(_name), doctor(_doctor), appointmentTime(_appointmentTime), isSerious(_isSerious), id(0) {}
};

// Comparator for priority queue
struct SeriousPatientComparator {
    bool operator()(const Patient& p1, const Patient& p2) const {
        // Serious patients have higher priority
        if (p1.isSerious != p2.isSerious)
            return !p1.isSerious; // true means lower priority
        // For non-serious patients, FCFS order
        return p1.id > p2.id;
    }
};

// Hospital Management System class
class HospitalManagementSystem {
private:
    vector<Patient> appointments; // To store all appointments
    priority_queue<Patient, vector<Patient>, SeriousPatientComparator> appointmentQueue;

public:
    // Add appointment to the system
    void addAppointment(string name, string doctor, string time, bool isSerious) {
        static int idCounter = 1;
        Patient patient(name, doctor, time, isSerious);
        patient.id = idCounter++; // assign unique ID
        appointments.push_back(patient);
        if (isSerious)
            appointmentQueue.push(patient);
    }

    // Display all appointments
    void displaySchedule() {
        cout << "\nAppointment Schedule:\n";
        cout << "---------------------\n";
        cout << "Patient Name\tDoctor\t\tAppointment Time\n";
        for (const auto& patient : appointments) {
            cout << patient.name << "\t\t" << patient.doctor << "\t\t" << patient.appointmentTime << endl;
        }
    }

    // Process appointments
    void processAppointments() {
        cout << "\nProcessing appointments:\n";
        cout << "-------------------------\n";
        // Process serious patients first
        while (!appointmentQueue.empty()) {
            const auto& patient = appointmentQueue.top();
            cout << "Processing appointment for " << patient.name << " (Serious)" << endl;
            appointmentQueue.pop();
        }
        // Then process non-serious patients in order of arrival
        for (const auto& patient : appointments) {
            if (!patient.isSerious) {
                cout << "Processing appointment for " << patient.name << " (Non-Serious)" << endl;
            }
        }
    }
};

int main() {
    HospitalManagementSystem hospital;
    cout << "Welcome to the Hospital Management System!" << endl;

    char choice;
    do {
        string name, doctor, time;
        bool isSerious;

        cin.ignore(); // Clear input buffer
        cout << "\nEnter patient name: ";
        getline(cin, name);

        cout << "Enter doctor's name: ";
        getline(cin, doctor);

        cout << "Enter appointment time: ";
        getline(cin, time);

        cout << "Is the patient serious? (1 for Yes, 0 for No): ";
        cin >> isSerious;

        hospital.addAppointment(name, doctor, time, isSerious);

        cout << "Do you want to add another appointment? (y/n): ";
        cin >> choice;

    } while (choice == 'y' || choice == 'Y');

    hospital.displaySchedule();
    hospital.processAppointments();

    return 0;
}
