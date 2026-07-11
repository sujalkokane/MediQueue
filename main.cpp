#include "patient_queue.h"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

PatientQueue hospitalQueue;

void addPatient()
{
    string name, problem;
    int age;

    cout << "Enter patient's name: ";
    getline(cin, name);
    cout << "Enter age: ";
    cin >> age;
    cin.ignore();
    cout << "Enter problem: ";
    getline(cin, problem);

    Patient patient = hospitalQueue.addPatient(name, age, problem);
    cout << "Patient added with priority: " << patient.priority << "\n";
}

void servePatient()
{
    Patient patient;
    if (!hospitalQueue.servePatient(patient))
    {
        cout << "No patients to serve.\n";
        return;
    }

    cout << "Serving patient:\n";
    cout << "- Name: " << patient.name << "\n";
    cout << "- Age: " << patient.age << "\n";
    cout << "- Problem: " << patient.problem << "\n";
}

void searchPatient()
{
    string name;
    cout << "Enter patient's name to search: ";
    getline(cin, name);

    vector<Patient> results = hospitalQueue.searchByName(name);
    if (results.empty())
    {
        cout << "No patient found with the name \"" << name << "\".\n";
        return;
    }

    cout << "\nSearch Results:\n";
    for (const Patient &patient : results)
    {
        cout << "- Name: " << patient.name
             << ", Age: " << patient.age
             << ", Problem: " << patient.problem
             << ", Priority: " << patient.priority << "\n";
    }
}

void displayQueue()
{
    vector<Patient> patients = hospitalQueue.getPatientsInPriorityOrder();
    if (patients.empty())
    {
        cout << "No patients are waiting.\n";
        return;
    }

    cout << "\nPatients in the queue (from highest to lowest priority):\n";
    for (const Patient &patient : patients)
    {
        cout << "- Name: " << patient.name
             << ", Age: " << patient.age
             << ", Problem: " << patient.problem
             << ", Priority: " << patient.priority << "\n";
    }
}

void removePatient()
{
    string name;
    cout << "Enter patient's name to remove: ";
    getline(cin, name);

    int removedCount = hospitalQueue.removeByName(name);
    if (removedCount == 0)
    {
        cout << "No patient found with the name \"" << name << "\" to remove.\n";
        return;
    }

    cout << removedCount << " patient record(s) removed for \"" << name << "\".\n";
}

int main()
{
    int choice;

    do
    {
        cout << "\n=== Hospital Priority Queue System ===\n";
        cout << "1. Add Patient\n";
        cout << "2. Serve Patient\n";
        cout << "3. Show Queue\n";
        cout << "4. Exit\n";
        cout << "5. Search Patient\n";
        cout << "6. Remove Patient\n";
        cout << "Choose an option: ";
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
        case 1:
            addPatient();
            break;
        case 2:
            servePatient();
            break;
        case 3:
            displayQueue();
            break;
        case 4:
            cout << "Exiting program. Thank you!\n";
            break;
        case 5:
            searchPatient();
            break;
        case 6:
            removePatient();
            break;
        default:
            cout << "Invalid option. Please try again.\n";
        }

    } while (choice != 4);

    return 0;
}
