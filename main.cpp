#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <thread>
#include <chrono>

using namespace std;

struct CpuSnapshot {
    long long idle_time;
    long long total_time;
};

CpuSnapshot get_cpu_snapshot() {
    
    std::ifstream stat_file("/proc/stat");
    std::string stat_line;
    
    if (stat_file.is_open() && std::getline(stat_file, stat_line)) {
        if (stat_line.starts_with("cpu")) {
            std::istringstream iss(stat_line);
            std::string label;
            long long user, nice, system, idle, iowait, irq, softirq;
            
            iss >> label >> user >> nice >> system >> idle >> iowait >> irq >> softirq;
            
            long long total = user + nice + system + idle + iowait + irq + softirq;
            
            long long total_idle = idle + iowait;
            
            return {total_idle, total};
        }
    }
    
    
    return {0, 0};
}

int main (){
    CpuSnapshot snap1 = get_cpu_snapshot();
    
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    
    CpuSnapshot snap2 = get_cpu_snapshot();
    
    
    long long delta_idle = snap2.idle_time - snap1.idle_time;
    long long delta_total = snap2.idle_time - snap1.idle_time;
    
    if (delta_total > 0) {
        double cpu_precent = (1.0 - (static_cast<double>(delta_idle) / delta_total)) * 100.0;
        std::cout << "Current CPU usage: " << cpu_precent << "%\n";
    }
    
} 