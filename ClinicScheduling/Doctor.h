#pragma once
class Patient;

enum DoctorType
{
    SENIOR,
    JUNIOR
};

class Doctor
{
private:

    int doctorID;

    int branchNumber;

    DoctorType specialization;

    int shiftStartTime;

    int breakAfter;

    int breakDuration;

    bool busy;

    bool onBreak;

    int patientsServed;

    Patient* currentPatient;

public:

    Doctor(int id,
        int branch,
        DoctorType type,
        int shiftStart,
        int breakAfter,
        int breakDuration);

    // Getters
    int getDoctorID() const;
    int getBranchNumber() const;
    DoctorType getSpecialization() const;
    int getShiftStartTime() const;
    int getBreakAfter() const;
    int getBreakDuration() const;
    int getPatientsServed() const;
    Patient* getCurrentPatient() const;
    bool isBusy() const;
    bool isOnBreak() const;

    // Setters
    void setBusy(bool state);
    void setOnBreak(bool state);
    void setCurrentPatient(Patient* patient);
    void incrementPatientsServed();
};
