#include <iostream>
#include <string>
#include <cmath>
#include <sys/sysctl.h>
#include <cstdint>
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

    int result = sysctlbyname("hw.ncpu", &cpuCount, &size, nullptr, 0);

    // "hw.ncpu" - Information we are requesting
    // &cpuCount - Address where the result will be stored
    // &size - Address of the buffer size variable

    if (result == -1) {
        cerr << "Error: OPERATION FAILED" << endl;
        return -1;
    }
    
    return cpuCount;
}

uint64_t getTotalMemory() {

    uint64_t totalMemory = 0;
    size_t size = sizeof(totalMemory);

    int result = sysctlbyname("hw.memsize", &totalMemory, &size, nullptr, 0);

    if (result == -1) {
        cerr << "Error: OPERATION FAILED" << endl;
        return 0;
    }

    return totalMemory;

}

double bytesToGiB(uint64_t bytes) {
    return bytes / (1024 * 1024 * 1024);
}

int main() {

    double cpuUsage = 92.3;
    double memoryUsage = 62.3;

    cout << "SYSTEM RESOURCE MONITOR";
    cout << "\nCPU Cores: " << getCPUCount();
    cout << "\nTotal RAM: " << bytesToGiB(getTotalMemory()) << " GiB";
    cout << "\nCPU Usage: " << cpuUsage << "%";
    cout << "\nCPU Status: " << getStatus(cpuUsage);
    cout << "\nMemory Usage: " << memoryUsage << "%\n"; 
    cout << "Memory Status: " << getStatus(memoryUsage) << endl;

    return 0;
}