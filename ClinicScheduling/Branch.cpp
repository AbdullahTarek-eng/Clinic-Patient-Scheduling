#include "Branch.h"


Branch::Branch(int n)
{
    number = n;
}


Branch::~Branch()
{
    Doctor* doctor = nullptr;

    while (doctors.removeFirst(doctor))
    {
        delete doctor;
    }
}


void Branch::Add_Doctor(Doctor* d)
{
    if (d != nullptr)
        doctors.addLast(d);
}


void Branch::Add_EmergencyWaiting(Patient* p)
{
    if (p != nullptr)
        emergencyWaiting.enqueue(p);
}


void Branch::Add_RegularWaiting(Patient* p, int priority)
{
    if (p != nullptr)
        regularWaiting.enqueue(p, priority);
}


int Branch::get_Branchnumber() const
{
    return number;
}


int Branch::get_NumDoctors() const
{
    return doctors.getSize();
}


int Branch::get_NumEmergencyWaiting() const
{
    return emergencyWaiting.getSize();
}


int Branch::get_NumRegularWaiting() const
{
    return regularWaiting.getSize();
}


Doctor* Branch::getDoctorAt(int index) const
{
    Doctor* doctor = nullptr;

    if (doctors.getEntry(index, doctor))
        return doctor;

    return nullptr;
}


bool Branch::isEmergencyWaitingEmpty() const
{
    return emergencyWaiting.isEmpty();
}


bool Branch::isRegularWaitingEmpty() const
{
    return regularWaiting.isEmpty();
}


Patient* Branch::removeNextEmergencyPatient()
{
    Patient* patient = nullptr;

    if (emergencyWaiting.dequeue(patient))
        return patient;

    return nullptr;
}


Patient* Branch::peekNextEmergencyPatient()
{
    Patient* patient = nullptr;

    if (emergencyWaiting.peek(patient))
        return patient;

    return nullptr;
}


Patient* Branch::removeNextRegularPatient()
{
    Patient* patient = nullptr;

    if (regularWaiting.dequeue(patient))
        return patient;

    return nullptr;
}


Patient* Branch::peekNextRegularPatient()
{
    Patient* patient = nullptr;

    if (regularWaiting.peek(patient))
        return patient;

    return nullptr;
}


bool Branch::removeEmergencyPatientByID(int patientID)
{
    LinkedQueue<Patient*> tempQueue;

    Patient* patient = nullptr;
    bool removed = false;

    while (!emergencyWaiting.isEmpty())
    {
        emergencyWaiting.dequeue(patient);

        if (!removed && patient != nullptr && patient->getID() == patientID)
        {
            removed = true;
            continue;
        }

        tempQueue.enqueue(patient);
    }

    while (!tempQueue.isEmpty())
    {
        tempQueue.dequeue(patient);
        emergencyWaiting.enqueue(patient);
    }

    return removed;
}