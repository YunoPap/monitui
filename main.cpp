#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

int main () {
    
    // Opens /proc/meminfo
    std::ifstream meminfo("/proc/meminfo");
    
    // Checks if it open
    if (!meminfo.is_open()) {
        std::cerr << "Error opening /proc/meminfo" << endl;
        return 1;
    }
    
    std::string line;
    
    // Read the file line by line
    while (std::getline(meminfo, line)) {
        if (line.starts_with("MemTotal:") || line.starts_with("MemAvailable:")) {
            std::istringstream iss(line);
            std::string key;
            long long value = 0;
            std::string unit;
            
            iss >> key >> value >> unit;
            
           std::cout << key << " " << value << " " << unit << '\n';
        }
    }
    
    meminfo.close();
    
    
    std::ifstream stat_file("/proc/stat");
    if (!stat_file.is_open()) {
        std::cerr <<"Error opening /proc/stat\n";
        return 1;
    }
    
    std::string stat_line;
    if (std::getline(stat_file, stat_line)) {
        if (stat_line.starts_with("cpu")) {
            std::istringstream iss (stat_line);
            std::string label;
            long long user, nice, system, idle, iowait, irq, softirq;
            
            iss >> label >> user >> nice >> system >> idle >> iowait >> irq >> softirq;
            
            std::cout << "\nRaw CPU Ticks -> User: " << user << " | Idle: " << idle << "\n";
        }
    }
    stat_file.close();
    return 0;
}