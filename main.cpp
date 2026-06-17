#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <thread>
#include <chrono>

// FTXui
#include <ftxui/component/component.hpp>
#include <ftxui/component/screen_interactive.hpp>
#include <ftxui/dom/elements.hpp>

using namespace ftxui;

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
    
    /*
     * Render Loop
     */
    auto screen = ScreenInteractive::Fullscreen();
   
   auto renderer = Renderer([&]() {
       
       // Panel 1 CPU Block (Top Left)
       Element panel_cpu = window(text(" CPU Usage (Task Manager Style)"),
           vbox({
               text("Graph / Moving Bars will render here..."),
               text("Current Average: 0%")
           })
       ) | flex;
       
       // Panel 2 Storage Drives Block (Top Right)
       Element panel_disk = window(text(" Storage Disk Volumes "),
           vbox({
               text("/dev/nvme0n1p2 : Loading volumes...")
           })
       ) | flex;
       
       // Panel 3 System Memory Block (Bottom Left)
       Element panel_mem = window(text(" Memory Allocation "),
           vbox ({
               text("Total System Memory: Fetching..."),
               text("[||||||||........] 50%")
           })
       ) | flex;
       
       // Panel 4 Graphics Monitor Block (Bottom Right)
       Element panel_gpu = window(text(" GPU Performance Metrics "), 
                   vbox({
                       text("GPU Core Clock: Loading..."),
                       text("VRAM Usage: 0%")
                   })
               ) | flex;
       
       Element top_row = hbox({ panel_cpu, panel_disk});
       Element bottom_row = hbox({ panel_mem, panel_gpu});
       
       return vbox({ top_row, bottom_row});
   }); 
   
   screen.Loop(renderer);
    
    
    
    /*
     * getting cpu snapshots
     */
    CpuSnapshot snap1 = get_cpu_snapshot();
    
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    
    CpuSnapshot snap2 = get_cpu_snapshot();
    
    
    long long delta_idle = snap2.idle_time - snap1.idle_time;
    long long delta_total = snap2.idle_time - snap1.idle_time;
    
    if (delta_total > 0) {
        double cpu_precent = (1.0 - (static_cast<double>(delta_idle) / delta_total)) * 100.0;
        std::cout << "Current CPU usage: " << cpu_precent << "%\n";
    }
    
    return 0;
} 