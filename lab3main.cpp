#include "Classes.h"
using namespace std;
int main(){
    Queue waitingQueue;
    Stack missedStack;
    ifstream file("call.txt");
    if (!file){
        cout << "Failed to open call.txt\n";
        return 1;
    }
    string name, status;
    int calls;
    int time = 0;
    int caller = 1;
    while (file >> name >> status >> calls) { //Add number of calls to either Stack or Queue
        if (status == "waiting") {
            waitingQueue.enqueue(calls);
        } else if (status == "missed") {
            missedStack.push(calls);
        }
        caller++;
    }
    while (!waitingQueue.isEmpty() || !missedStack.isEmpty()) { //While both lists not empty
        for (int i = 0; i < 3 && !waitingQueue.isEmpty(); i++) {
            int callAmount = waitingQueue.dequeue();
            cout << "Answering waiting call (calls: " << callAmount << ")\n";
            time += callAmount;
        }
        if (!missedStack.isEmpty()) {
            int callAmount = missedStack.pop();
            cout << "Calling back missed call (calls: " << callAmount << ")\n";
            time += callAmount;
        }
        cout << "Time elapsed: " << time << " seconds\n";
    }
    cout << "\nTotal time: " << time << " seconds\n";
    return 0;
}
