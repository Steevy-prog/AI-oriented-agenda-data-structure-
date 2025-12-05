#include <fstream>
#include <iostream>

void exportUserActivityToCSV(int addCount, int removeCount, int searchCount) {
    std::ofstream file("user_activity.csv");

    if (file.is_open()) {
        // Write user activity data to CSV (no header)
        file << addCount << "," << removeCount << "," << searchCount << "\n";
        file.close();
    
    } else {
        std::cerr << "Error: Could not write to user_activity.csv\n";
    }
}