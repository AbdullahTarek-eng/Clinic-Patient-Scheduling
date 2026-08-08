#pragma once

class Patient;

enum DoctorType {
	SENIOR,
	JUNIOR
};

class Doctor {
private:
	int doctorID;
	int branchNumber;
	DoctorType specialization;
	int shiftStartTime;
	int breakAfter;
	int breakDuration;
	bool busy;
	bool onBreak;
	bool reserved;
	int patientsServed;
	Patient* currentPatient;
	Patient* reservedPatient;
	int reservationArrivalTime;

public:
	Doctor(int id, int branch, DoctorType type, int shiftStart, int breakAfter, int breakDuration);

	int getDoctorID()const;
	int getBranchNumber()const;
	DoctorType getSpecialization()const;
	int getShiftStartTime()const;
	int getBreakAfter()const;
	int getBreakDuration()const;
	int getPatientsServed()const;
	Patient* getCurrentPatient()const;
	Patient* getReservedPatient()const;
	int getReservationArrivalTime()const;
	bool isBusy()const;
	bool isOnBreak()const;
	bool isReserved()const;

	void setBusy(bool state);
	void setOnBreak(bool state);
	void setCurrentPatient(Patient* patient);
	void incrementPatientsServed();

	void reserveForTransfer(Patient* patient, int arrivalTime);
	void clearReservation();
};