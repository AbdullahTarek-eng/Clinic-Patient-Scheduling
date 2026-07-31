#include<iostream>
using namespace std;
#include"LinkedQueue.h"
int main() {
	LinkedQueue<int> L;
	L.enqueue(1);
	L.enqueue(10);
	L.enqueue(100);
	L.enqueue(1000);
	L.printAll();
}