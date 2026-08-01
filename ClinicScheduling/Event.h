#pragma once
class Event {
	int timestamp;
	char type;
	int patientId;
public:
	Event(char t, int time  , int pid):timestamp(time), type(t), patientId(pid) {}
	int getStamp() const { return timestamp; }
	char getType() const { return type; }
	int getPatientId() const { return patientId; }
};
class CheckInEvent :public Event {
	char patientType;
	int branchesId;
	int test;
public:
	CheckInEvent(char t, char pt, int id,int currentTime, int bid, int tests) :Event(t,currentTime,id), patientType(pt), branchesId(bid), test(tests) {
	}
	int getBranchesId() const { return branchesId; }
	char getPatientType() const { return patientType; }
	int getTest() const { return test; }
};
class LeaveEvent :public Event {
public:
	LeaveEvent(char t, int id, int currentTime) :Event(t, currentTime, id){
	}
};
class UrgentEvent :public Event {
public:
	UrgentEvent	(char t, int id, int currentTime) :Event(t, currentTime, id){
	}
};