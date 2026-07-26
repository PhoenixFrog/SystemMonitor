#include <iostream>
#include <fstream>
#include <string>
#include <thread>
using namespace std;
struct systemInfo{
    long MemTotal;
    long MemAvailable;

    long getMemUsed() {
        return MemTotal - MemAvailable;
    }
    long getPercentage() {
        return static_cast<double>(getMemUsed()) / MemTotal * 100.0;
    }
};
void bar(long percent) {
    int fullBars = static_cast<int>(percent) / 5;
    int emptyBars = 20 - fullBars;
    string asciiFull = "█";
    string asciiEmpty ="░";
    cout << "[";
    while (fullBars != 0) {
        cout << asciiFull;
        fullBars--;
    }
    while (emptyBars != 0) {
        cout << asciiEmpty;
        emptyBars--;
    }
    cout << "]\n";
}

void printMemoryUsage() {
    systemInfo s = {};
    ifstream memoryFile("/proc/meminfo"); //process, memory info
    string key;

    while (memoryFile >> key) {
        // assigns the next word in the file to key until the end of the file
        if (key == "MemTotal:") {
            memoryFile >> s.MemTotal; //kB
        } else if (key == "MemAvailable:") {
            memoryFile >> s.MemAvailable;
        }

    }


    cout << "RAM Usage: " << s.getMemUsed() / 1024 << " / " << s.MemTotal / 1024
         << " MB (" << s.getPercentage() << "%)\n";
    bar(s.getPercentage());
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