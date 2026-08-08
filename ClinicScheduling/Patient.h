#pragma once

class Patient {
private:
    int patientID;
    char patientType;
    int checkInTime;
    int branchNumber;
    int numberOfTests;
    int waitingTime;
    int visitTime;
    int finishTime;
    bool automaticallyEscalated;
    bool transferred;

public:
    Patient(int idValue, char typeValue, int checkInValue, int branchValue, int testsValue);

    int getID()const;
    char getType()const;
    int getCheckInTime()const;
    int getBranchNumber()const;
    int getNumberOfTests()const;
    int getWaitingTime()const;
    int getVisitTime()const;
    int getFinishTime()const;
    bool isAutomaticallyEscalated()const;
    bool hasTransferred()const;

    void setType(char typeValue);
    void setBranchNumber(int branchValue);
    void setWaitingTime(int timeValue);
    void setVisitTime(int timeValue);
    void setFinishTime(int timeValue);
    void setAutomaticallyEscalated(bool value);
    void setTransferred(bool value);
};