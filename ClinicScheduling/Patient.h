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
public:
	Patient(int idValue, char typeValue, int checkInValue, int branchValue, int testsValue) {
		patientID = idValue;
		patientType = typeValue;
		checkInTime = checkInValue;
		branchNumber = branchValue;
		numberOfTests = testsValue;
		waitingTime = 0;
		visitTime = 0;
		finishTime = 0;
		automaticallyEscalated = false;
	}
	int getID() const {
		return patientID;
	}
	char getType() const {
		return patientType;
	}
	int getCheckInTime() const {
		return checkInTime;
	}
	int getBranchNumber() const {
		return branchNumber;
	}
	int getNumberOfTests() const {
		return numberOfTests;
	}
	int getWaitingTime() const {
		return waitingTime;
	}
	int getVisitTime() const {
		return visitTime;
	}
	int getFinishTime() const {
		return finishTime;
	}
	bool isAutomaticallyEscalated() const {
		return automaticallyEscalated;
	}
	void setType(char typeValue) {
		patientType = typeValue;
	}
	void setWaitingTime(int timeValue) {
		waitingTime = timeValue;
	}
	void setVisitTime(int timeValue) {
		visitTime = timeValue;
	}
	void setFinishTime(int timeValue) {
		finishTime = timeValue;
	}
	void setAutomaticallyEscalated(bool value) {
		automaticallyEscalated = value;
	}
};