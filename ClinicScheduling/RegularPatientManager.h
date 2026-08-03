#pragma once
#pragma once

class Branch;
class Patient;

class RegularPatientManager
{
private:
    int calculatePriority(const Patient* patient) const;

public:
    RegularPatientManager() = default;
    bool addRegularPatient(Branch* branch, Patient* patient);
    Patient* peekNextRegularPatient(Branch* branch) const;
    Patient* removeNextRegularPatient(Branch* branch);
    Patient* removeRegularPatientByID(
        Branch* branch,
        int patientID
    );
    Patient* escalateRegularPatient(
        Branch* branch,
        int patientID,
        bool automatic
    );
    int automaticallyEscalate(
        Branch* branch,
        int currentTime,
        int autoEscalationLimit
    );
    void updatePatientTimes(
        Patient* patient,
        int assignmentTime,
        int visitDuration
    ) const;
};