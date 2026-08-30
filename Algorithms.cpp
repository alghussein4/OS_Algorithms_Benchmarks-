#include <iostream>
#include <vector>
#include <queue>
#include <fstream>
#include <sstream>
#include <algorithm>

using namespace std;

struct Process {
    int id;
    int arrivalTime;
    int burstTime;
    int waitingTime;
    int turnaroundTime;
    int responseTime;
    int remainingTime;  // Only used for Round Robin
};

// Function to read data from CSV file
void readDataFromCSV(vector<Process>& processes, const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Unable to open file " << filename << endl;
        exit(1);  // Exit the program if the file can't be opened
    }
    string line;
    getline(file, line); // Skip header line

    while (getline(file, line)) {
        stringstream ss(line);
        string idStr, arrivalTimeStr, burstTimeStr;

        getline(ss, idStr, ',');
        getline(ss, arrivalTimeStr, ',');
        getline(ss, burstTimeStr, ',');

        if (!idStr.empty() && !arrivalTimeStr.empty() && !burstTimeStr.empty()) {
            Process p = { stoi(idStr), stoi(arrivalTimeStr), stoi(burstTimeStr), 0, 0, 0, stoi(burstTimeStr) };
            processes.push_back(p);
        }
    }
    file.close();
}

// First-Come, First-Served (FCFS)
void calculateFCFS(vector<Process>& processes) {
    int currentTime = 0;
    for (auto& p : processes) {
        if (currentTime < p.arrivalTime)
            currentTime = p.arrivalTime;
        p.waitingTime = currentTime - p.arrivalTime;
        p.turnaroundTime = p.waitingTime + p.burstTime;
        p.responseTime = p.waitingTime;
        currentTime += p.burstTime;
    }
}

// Shortest Job First (SJF), as we know SJF when its preeptive it works based on the least burst time
bool compareByBurstTime(Process a, Process b) {
    return a.burstTime < b.burstTime;
}

void calculateSJF(vector<Process>& processes) {
    sort(processes.begin(), processes.end(), compareByBurstTime);
    int currentTime = 0;
    for (auto& p : processes) {
        if (currentTime < p.arrivalTime)
            currentTime = p.arrivalTime;
        p.waitingTime = currentTime - p.arrivalTime;
        p.turnaroundTime = p.waitingTime + p.burstTime;
        p.responseTime = p.waitingTime;
        currentTime += p.burstTime;
    }
}

// Round Robin (RR)
void calculateRR(vector<Process>& processes, int timeQuantum) {
    int currentTime = 0;
    queue<int> q;
    vector<bool> inQueue(processes.size(), false);

    // Push all processes that have arrived at time 0
    for (size_t i = 0; i < processes.size(); i++) {
        if (processes[i].arrivalTime <= currentTime) {
            q.push(i);
            inQueue[i] = true;
        }
    }

    while (!q.empty()) {
        int i = q.front();
        q.pop();

        if (processes[i].remainingTime > timeQuantum) {
            currentTime += timeQuantum;
            processes[i].remainingTime -= timeQuantum;
        }
        else {
            currentTime += processes[i].remainingTime;
            processes[i].remainingTime = 0;
            processes[i].turnaroundTime = currentTime - processes[i].arrivalTime;
            processes[i].waitingTime = processes[i].turnaroundTime - processes[i].burstTime;
            processes[i].responseTime = processes[i].waitingTime;
        }

        // Push new processes into the queue that have arrived within the current time
        for (size_t j = 0; j < processes.size(); j++) {
            if (!inQueue[j] && processes[j].arrivalTime <= currentTime) {
                q.push(j);
                inQueue[j] = true;
            }
        }

        if (processes[i].remainingTime > 0) {
            q.push(i);
        }
    }
}

// Function to print the results
void printResults(vector<Process>& processes) {
    cout << "ProcessID       ArrivalTime     BurstTime       WaitingTime     TurnaroundTime  ResponseTime\n";
    for (const auto& p : processes) {
        cout << p.id << "\t\t" << p.arrivalTime << "\t\t" << p.burstTime << "\t\t"
            << p.waitingTime << "\t\t" << p.turnaroundTime << "\t\t" << p.responseTime << "\n";
    }
}

// Main function
int main() {
    vector<Process> processes;
    // Data file 1 & 2 path= "X:/All about college ASU/1 semester 2024-2025/OS/Assignments/3/Data2.csv" & "X:/All about college ASU/1 semester 2024-2025/OS/Assignments/3/Data1.csv"
    string filePath = "X:/All about college ASU/1 semester 2024-2025/OS/Assignments/3/Data2.csv"; // add your custom path here

    cout << "Reading CSV file from: " << filePath << endl;
    readDataFromCSV(processes, filePath);

    cout << "\n--- Processes Read from CSV File ---\n";
    for (const auto& p : processes) {
        cout << "ID: " << p.id << ", Arrival Time: " << p.arrivalTime << ", Burst Time: " << p.burstTime << "\n";
    }

    // Run the algorithms
    cout << "\n--- First-Come, First-Served (FCFS) ---\n";
    vector<Process> fcfsProcesses = processes;
    calculateFCFS(fcfsProcesses);
    printResults(fcfsProcesses);

    cout << "\n--- Shortest Job First (SJF) ---\n";
    vector<Process> sjfProcesses = processes;
    calculateSJF(sjfProcesses);
    printResults(sjfProcesses);

    cout << "\n--- Round Robin (RR) ---\n";
    vector<Process> rrProcesses = processes;
    int timeQuantum = 4;
    calculateRR(rrProcesses, timeQuantum);
    printResults(rrProcesses);

    return 0;
}

