#pragma once

class Event {
private:
    int timestamp;
    char type;
    int patientId;

public:
    Event(char t, int time, int pid);
    virtual ~Event();

    int getStamp()const;
    char getType()const;
    int getPatientId()const;
};

class CheckInEvent :public ::Event {
private:
    char patientType;
    int branchesId;
    int test;

public:
    CheckInEvent(char t, char pt, int id, int currentTime, int bid, int tests);

    int getBranchesId()const;
    char getPatientType()const;
    int getTest()const;
};

class LeaveEvent :public ::Event {
public:
    LeaveEvent(char t, int id, int currentTime);
};

class UrgentEvent :public ::Event {
public:
    UrgentEvent(char t, int id, int currentTime);
};