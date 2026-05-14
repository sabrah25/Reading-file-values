/*
 * COEN 244 Assignment 4 - Winter 2026
 * Tasks 1 and 2
 */

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include "paircontainer.h"

using namespace std;

// ============================================================
//  TASK 1 HELPERS
// ============================================================

int countSamples(const string& filePath) {
    ifstream file(filePath);
    if (!file) {
        throw runtime_error("Cannot open file: " + filePath);
    }
    string line;
    getline(file, line); // skip header
    int count = 0;
    while (getline(file, line)) {
        if (!line.empty()) ++count;
    }
    return count;
}

string readHeader(const string& filePath) {
    ifstream file(filePath);
    if (!file) throw runtime_error("Cannot open file: " + filePath);
    string header;
    getline(file, header);
    return header;
}

void extract(int begin, int end, const string& sourceFile, const string& path) {
    ifstream inFile(sourceFile);
    if (!inFile) throw runtime_error("Cannot open source file: " + sourceFile);

    ofstream outFile(path);
    if (!outFile) throw runtime_error("Cannot create output file: " + path);

    string line;
    getline(inFile, line);
    outFile << line << "\n";

    int currentLine = 0;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        if (currentLine >= begin && currentLine < end) {
            outFile << line << "\n";
        }
        if (currentLine >= end) break;
        ++currentLine;
    }

    inFile.close();
    outFile.close();
}

void task1() {
    cout << "\n===== TASK 1: Data Sharding =====\n";

    string sourceFile;
    cout << "Enter the full path to the IoT data file (e.g. C:\\Users\\you\\iot-shard.txt): ";
    getline(cin, sourceFile);

    int partitionSize;
    cout << "Enter the partition size (number of samples per shard): ";
    cin >> partitionSize;
    cin.ignore();

    string outputDir;
    cout << "Enter the output directory for shard files (e.g. C:\\Users\\you\\shards): ";
    getline(cin, outputDir);

    int totalSamples = countSamples(sourceFile);
    cout << "\nTotal samples found: " << totalSamples << "\n";

    int shardIndex = 0;
    int begin = 0;
    while (begin < totalSamples) {
        int end = begin + partitionSize;
        if (end > totalSamples) end = totalSamples;

        string shardPath = outputDir + "\\shard_" + to_string(shardIndex) + ".txt";
        extract(begin, end, sourceFile, shardPath);
        cout << "Created: " << shardPath
            << "  (samples " << begin << " to " << end - 1 << ")\n";
        begin = end;
        ++shardIndex;
    }

    cout << "\nDone! Created " << shardIndex << " shard file(s) in '" << outputDir << "'\n";
}

// ============================================================
//  TASK 2
// ============================================================

void analyzeFlows(PairContainer<int, double>& container) {
    double total = 0.0;

    for (const auto& p : container) {
        total += p.second;
    }

    cout << "Total cumulative flow duration across all origin ports: "
        << total << " seconds.\n";
}

void task2() {
    cout << "\n===== TASK 2: IoT Attribute Correlation using PairContainer =====\n";

    string filePath;
    cout << "Enter the full path to the IoT data file (e.g. C:\\Users\\you\\iot-shard.txt): ";
    getline(cin, filePath);

    ifstream file(filePath);
    if (!file) {
        throw runtime_error("Cannot open file: " + filePath);
    }

    string headerLine;
    getline(file, headerLine);

    stringstream headerSS(headerLine);
    string colName;
    int colIndex = 0;
    int portColIndex = -1;
    int durationColIndex = -1;

    while (getline(headerSS, colName, ',')) {
        if (colName == "id.orig_p")     portColIndex = colIndex;
        if (colName == "flow_duration") durationColIndex = colIndex;
        ++colIndex;
    }

    if (portColIndex == -1 || durationColIndex == -1) {
        throw runtime_error("Could not find required columns in header.");
    }

    PairContainer<int, double> iotAnalytics;
    string line;
    int sampleCount = 0;

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string token;
        int col = 0;
        int port = 0;
        double duration = 0.0;

        while (getline(ss, token, ',')) {
            if (col == portColIndex) {
                port = stoi(token);
            }
            if (col == durationColIndex) {
                duration = stod(token);
            }
            ++col;
        }

        iotAnalytics.insert(port, duration);
        ++sampleCount;
    }

    file.close();

    cout << "\nIoT Data Loaded (" << filePath << "): ["
        << sampleCount << "] samples stored in PairContainer.\n";

    analyzeFlows(iotAnalytics);
}

// ============================================================
//  MAIN
// ============================================================

int main() {
    cout << "COEN 244 Assignment 4 - IoT Data Processor\n";
    cout << "===========================================\n";

    cout << "\nWhich task do you want to run?\n";
    cout << "  1 - Task 1: Create data shards\n";
    cout << "  2 - Task 2: IoT attribute analysis\n";
    cout << "  3 - Both tasks\n";
    cout << "Enter choice: ";

    int choice;
    cin >> choice;
    cin.ignore();

    if (choice == 1 || choice == 3) {
        task1();
    }
    if (choice == 2 || choice == 3) {
        task2();
    }

    return 0;
}