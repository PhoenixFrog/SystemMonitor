#include <iostream>
#include <fstream>
#include <string>
#include <thread>
using namespace std;

void printMemoryUsage() {
    ifstream memoryFile("/proc/meminfo"); //process, memory info
    string key;
    long MemTotal = 0;
    long MemAvailable = 0;

    while (memoryFile >> key) {
        // assigns the next word in the file to key until the end of the file
        if (key == "MemTotal:") {
            memoryFile >> MemTotal; //kB
        } else if (key == "MemAvailable:") {
            memoryFile >> MemAvailable;
        }
    }

    long MemUsed = MemTotal - MemAvailable;
    double percentage = static_cast<double>(MemUsed) / MemTotal * 100.0;

    cout << "RAM Usage: " << MemUsed / 1024 << " / " << MemTotal / 1024
         << " MB (" << percentage << "%)\n";
}

int main () {
    while (true) {
        cout << "\033[2J\033[1;1H"; // \033 - escape character. [2J - clear screen. [1;1H - 1;1 cursor pos
        cout << "SYSTEM MEMORY\n\n";
        printMemoryUsage();

        this_thread::sleep_for(chrono::seconds(1));
    }
    return 0;
}