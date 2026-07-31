#include "Doctor.h"



Doctor::Doctor(int id,
    int branch,
    DoctorType type,
    int shiftStart,
    int breakAfterValue,
    int breakDurationValue)
{
    doctorID = id;
    branchNumber = branch;
    specialization = type;
    shiftStartTime = shiftStart;
    breakAfter = breakAfterValue;
    breakDuration = breakDurationValue;

    busy = false;
    onBreak = false;
    patientsServed = 0;
    currentPatient = nullptr;
}


int Doctor::getDoctorID() const
{
    return doctorID;
}

int Doctor::getBranchNumber() const
{
    return branchNumber;
}

DoctorType Doctor::getSpecialization() const
{
    return specialization;
}

int Doctor::getShiftStartTime() const
{
    return shiftStartTime;
}

int Doctor::getBreakAfter() const
{
    return breakAfter;
}

int Doctor::getBreakDuration() const
{
    return breakDuration;
}

int Doctor::getPatientsServed() const
{
    return patientsServed;
}

Patient* Doctor::getCurrentPatient() const
{
    return currentPatient;
}

bool Doctor::isBusy() const
{
    return busy;
}

bool Doctor::isOnBreak() const
{
    return onBreak;
}


void Doctor::setBusy(bool state)
{
    busy = state;
}

void Doctor::setOnBreak(bool state)
{
    onBreak = state;
}

void Doctor::setCurrentPatient(Patient* patient)
{
    currentPatient = patient;
}

void Doctor::incrementPatientsServed()
{
    patientsServed++;
}