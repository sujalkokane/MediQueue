#ifndef PATIENT_QUEUE_H
#define PATIENT_QUEUE_H

#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

struct Patient
{
    std::string name;
    int age;
    std::string problem;
    int priority;
    int arrivalOrder;

    bool operator<(const Patient &other) const
    {
        if (priority == other.priority)
        {
            return arrivalOrder > other.arrivalOrder;
        }
        return priority > other.priority;
    }
};

class PatientQueue
{
public:
    Patient addPatient(const std::string &name, int age, const std::string &problem);
    bool servePatient(Patient &servedPatient);
    bool removeByArrivalOrder(int arrivalOrder);
    int removeByName(const std::string &name);

    std::vector<Patient> searchByName(const std::string &name) const;
    std::vector<Patient> getPatientsInPriorityOrder() const;
    bool isEmpty() const;

private:
    std::priority_queue<Patient> patientQueue;
    std::vector<Patient> patientList;
    int nextArrivalOrder = 1;

    const std::unordered_map<std::string, int> problemPriority = {
        {"heart attack", 1},
        {"stroke", 1},
        {"accident", 1},
        {"fracture", 2},
        {"burn", 2},
        {"infection", 3},
        {"fever", 4},
        {"headache", 5},
        {"cold", 5},
        {"checkup", 6},
    };

    int getPriority(const std::string &problem) const;
    void rebuildQueue();
    static std::string toLower(std::string text);
};

#endif
