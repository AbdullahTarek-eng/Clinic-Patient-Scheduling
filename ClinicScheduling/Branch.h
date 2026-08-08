#pragma once

#include "LinkedList.h"
#include "LinkedQueue.h"
#include "PriorityQueue.h"
#include "Doctor.h"
#include "Patient.h"

class Branch {
private:
    int number;

    LinkedQueue<Patient*> emergencyWaiting;
    PriorityQueue<Patient*> regularWaiting;
    LinkedList<Doctor*> doctors;

public:
    Branch(int n);
    ~Branch();

    void Add_Doctor(Doctor* d);
    void Add_RegularWaiting(Patient* p, int priority);
    void Add_EmergencyWaiting(Patient* p);

    int get_Branchnumber()const;
    int get_NumDoctors()const;
    int get_NumRegularWaiting()const;
    int get_NumEmergencyWaiting()const;

    Doctor* getDoctorAt(int index)const;

    Patient* getEmergencyPatientAt(int index)const;
    Patient* getRegularPatientAt(int index)const;

    bool isEmergencyWaitingEmpty()const;
    bool isRegularWaitingEmpty()const;

    bool removeEmergencyPatientByID(int patientID);

    Patient* peekNextEmergencyPatient();
    Patient* peekNextRegularPatient();

    Patient* removeNextEmergencyPatient();
    Patient* removeNextRegularPatient();
    bool removeRegularPatientByID(int patientID);
    void printDoctors(int currentTime)const;
    void printEmergencyQueue()const;
    void printRegularQueue()const;

};