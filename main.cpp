#include <iostream>
#include<string>
#include <sys/sysctl.h>
using namespace std;

string getStatus(double usage) {

    if (usage < 0 || usage > 100) {
        return "INVALID NUMBER (ONLY 0-100)";
    }
    else if (usage < 50){
        return "NORMAL";
    }
    else if (usage < 80){
        return "WARNING";
    }
    else {
        return "CRITICAL";
    }
}

int getCPUCount() {
    int cpuCount = 0; // stores the cpu count
    size_t size = sizeof(cpuCount); // stores size of cpu count

    sysctlbyname("hw.ncpu", &cpuCount, &size, nullptr, 0);

    // "hw.ncpu" - Information we are requesting
    // &cpuCount - Address where the result will be stored
    // &size - Address of the buffer size variable

    return cpuCount;
}

int main() {

    double cpuUsage = 92.3;
    double memoryUsage = 62.3;

    cout << "SYSTEM RESOURCE MONITOR";
    cout << "\nCPU Usage: " << cpuUsage << "%";
    cout << "\nCPU Status: " << getStatus(cpuUsage);
    cout << "\nMemory Usage: " << memoryUsage << "%\n"; 
    cout << "Memory Status: " << getStatus(memoryUsage) << endl;

    return 0;
}