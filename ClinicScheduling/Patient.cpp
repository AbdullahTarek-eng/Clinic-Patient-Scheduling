#include "Patient.h"

Patient::Patient(int idValue, char typeValue, int checkInValue, int branchValue, int testsValue) {
	patientID = idValue;
	patientType = typeValue;
	checkInTime = checkInValue;
	branchNumber = branchValue;
	numberOfTests = testsValue;
	waitingTime = 0;
	visitTime = 0;
	finishTime = 0;
	automaticallyEscalated = false;
	transferred = false;
}

int Patient::getID()const {
	return patientID;
}

char Patient::getType()const {
	return patientType;
}

int Patient::getCheckInTime()const {
	return checkInTime;
}

int Patient::getBranchNumber()const {
	return branchNumber;
}

int Patient::getNumberOfTests()const {
	return numberOfTests;
}

int Patient::getWaitingTime()const {
	return waitingTime;
}

int Patient::getVisitTime()const {
	return visitTime;
}

int Patient::getFinishTime()const {
	return finishTime;
}

bool Patient::isAutomaticallyEscalated()const {
	return automaticallyEscalated;
}

bool Patient::hasTransferred()const {
	return transferred;
}

void Patient::setType(char typeValue) {
	patientType = typeValue;
}

void Patient::setBranchNumber(int branchValue) {
	branchNumber = branchValue;
}

void Patient::setWaitingTime(int timeValue) {
	waitingTime = timeValue;
}

void Patient::setVisitTime(int timeValue) {
	visitTime = timeValue;
}

void Patient::setFinishTime(int timeValue) {
	finishTime = timeValue;
}

void Patient::setAutomaticallyEscalated(bool value) {
	automaticallyEscalated = value;
}

void Patient::setTransferred(bool value) {
	transferred = value;
}