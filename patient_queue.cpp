#include "patient_queue.h"

#include <algorithm>
#include <cctype>

Patient PatientQueue::addPatient(const std::string &name, int age, const std::string &problem)
{
    Patient patient{name, age, problem, getPriority(problem), nextArrivalOrder++};
    patientQueue.push(patient);
    patientList.push_back(patient);
    return patient;
}

bool PatientQueue::servePatient(Patient &servedPatient)
{
    if (patientQueue.empty())
    {
        return false;
    }

    servedPatient = patientQueue.top();
    patientQueue.pop();
    removeByArrivalOrder(servedPatient.arrivalOrder);
    return true;
}

bool PatientQueue::removeByArrivalOrder(int arrivalOrder)
{
    for (auto it = patientList.begin(); it != patientList.end(); ++it)
    {
        if (it->arrivalOrder == arrivalOrder)
        {
            patientList.erase(it);
            rebuildQueue();
            return true;
        }
    }

    return false;
}

int PatientQueue::removeByName(const std::string &name)
{
    int removedCount = 0;
    std::string searchName = toLower(name);

    auto it = patientList.begin();
    while (it != patientList.end())
    {
        if (toLower(it->name) == searchName)
        {
            it = patientList.erase(it);
            ++removedCount;
        }
        else
        {
            ++it;
        }
    }

    if (removedCount > 0)
    {
        rebuildQueue();
    }

    return removedCount;
}

std::vector<Patient> PatientQueue::searchByName(const std::string &name) const
{
    std::vector<Patient> results;
    std::string searchName = toLower(name);

    for (const Patient &patient : getPatientsInPriorityOrder())
    {
        if (toLower(patient.name).find(searchName) != std::string::npos)
        {
            results.push_back(patient);
        }
    }

    return results;
}

std::vector<Patient> PatientQueue::getPatientsInPriorityOrder() const
{
    std::vector<Patient> patients;
    std::priority_queue<Patient> copyQueue = patientQueue;

    while (!copyQueue.empty())
    {
        patients.push_back(copyQueue.top());
        copyQueue.pop();
    }

    return patients;
}

bool PatientQueue::isEmpty() const
{
    return patientQueue.empty();
}

int PatientQueue::getPriority(const std::string &problem) const
{
    std::string key = toLower(problem);
    auto it = problemPriority.find(key);

    if (it == problemPriority.end())
    {
        return 10;
    }

    return it->second;
}

void PatientQueue::rebuildQueue()
{
    patientQueue = std::priority_queue<Patient>();

    for (const Patient &patient : patientList)
    {
        patientQueue.push(patient);
    }
}

std::string PatientQueue::toLower(std::string text)
{
    std::transform(text.begin(), text.end(), text.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });

    return text;
}
