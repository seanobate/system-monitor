#include <iostream>
#include <string>
#include <mach/mach.h>
#include <sys/sysctl.h>
#include <cstdint>
#include <thread>
#include <chrono>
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
    return bytes / (1024.0 * 1024 * 1024);
}

double getCPUUsage() {
    // 1. Declare the three functions
    host_cpu_load_info_data_t firstSnapshot{};
    host_cpu_load_info_data_t secondSnapshot{};
    mach_msg_type_number_t count = HOST_CPU_LOAD_INFO_COUNT;
    kern_return_t result;

    // 2. Call the Mach API
    result = host_statistics(
        mach_host_self(), // Identifies the local host
        HOST_CPU_LOAD_INFO, // Specifies which statistics we want
        reinterpret_cast<host_info_t>(&firstSnapshot), // provide the memmory address where the API stores the CPU Stats, using the pointer type it expects.
        &count // Provides the buffer capacity and receives the returned count.
    );

    // 3. Error Handling
    if (result != KERN_SUCCESS) {
        cerr << "Error: First Snapshot Failed" << endl;
        return -1;
    }

    this_thread::sleep_for(chrono::seconds(1)); // blocks thread for 1 second.

    count = HOST_CPU_LOAD_INFO_COUNT; // Reset buffer count.

    result = host_statistics(
        mach_host_self(), 
        HOST_CPU_LOAD_INFO, 
        reinterpret_cast<host_info_t>(&secondSnapshot), 
        &count 
    );

    if (result != KERN_SUCCESS) {
        cerr << "Error: Second Snapshot Failed" << endl;
        return -1;
    }


    // 4. Display the raw CPU counters
    
    uint64_t userTicks =
        secondSnapshot.cpu_ticks[CPU_STATE_USER] -
        firstSnapshot.cpu_ticks[CPU_STATE_USER];
    uint64_t systemTicks = 
        secondSnapshot.cpu_ticks[CPU_STATE_SYSTEM] -
        firstSnapshot.cpu_ticks[CPU_STATE_SYSTEM];
    uint64_t idleTicks = 
        secondSnapshot.cpu_ticks[CPU_STATE_IDLE] -
        firstSnapshot.cpu_ticks[CPU_STATE_IDLE];
    uint64_t niceTicks = 
        secondSnapshot.cpu_ticks[CPU_STATE_NICE] -
        firstSnapshot.cpu_ticks[CPU_STATE_NICE];

    cout << userTicks << endl;
    cout << systemTicks << endl;
    cout << idleTicks << endl;
    cout << niceTicks << endl;

    return 0;
}

int main() {

    double cpuUsage = 92.3;
    double memoryUsage = 62.3;

    cout << "SYSTEM RESOURCE MONITOR";
    cout << "\nCPU Cores: " << getCPUCount();
    cout << "\nTotal RAM: " << bytesToGiB(getTotalMemory()) << " GiB";
    cout << "\nCPU Usage: " << getCPUUsage() << "%";
    cout << "\nCPU Status: " << getStatus(cpuUsage);
    cout << "\nMemory Usage: " << memoryUsage << "%\n"; 
    cout << "Memory Status: " << getStatus(memoryUsage) << endl;

    return 0;
}