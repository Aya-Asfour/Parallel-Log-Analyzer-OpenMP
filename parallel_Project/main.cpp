#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <omp.h>
#include <iomanip>

using namespace std;
using namespace chrono;

void runPerformanceTest(const vector<string>& lines) {
    cout << "\n==========================================================" << endl;
    cout << "              PERFORMANCE BENCHMARKING MODE               " << endl;
    cout << "==========================================================" << endl;
    cout << left << setw(12) << " Threads"
        << left << setw(20) << " Execution Time"
        << left << setw(15) << " Speedup" << endl;
    cout << "----------------------------------------------------------" << endl;

    double seqTime = 0;
    int tests[] = { 1, 2, 4, 8 };

    for (int t : tests) {
        int tempCount = 0;
        omp_set_num_threads(t);
        auto start = high_resolution_clock::now();

#pragma omp parallel for reduction(+:tempCount)
        for (int i = 0; i < (int)lines.size(); i++) {
            if (lines[i].find("ERROR") != string::npos) tempCount++;
        }

        auto end = high_resolution_clock::now();
        double duration = duration_cast<milliseconds>(end - start).count();
        if (t == 1) seqTime = duration;
        double speedup = (seqTime > 0) ? (seqTime / duration) : 1.0;

       
        cout << " " << left << setw(11) << t
            << left << setw(20) << to_string((int)duration) + " ms"
            << left << fixed << setprecision(2) << speedup << "x" << endl;
    }
    cout << "----------------------------------------------------------\n" << endl;
}

int main() {
    

    ifstream file("logs.txt");
    if (!file.is_open()) {
        cout << "Error: Could not open logs.txt!" << endl;
        return 1;
    }

    vector<string> lines;
    string line;
    while (getline(file, line)) lines.push_back(line);
    file.close();

    runPerformanceTest(lines);     

    int errorCount = 0, warningCount = 0, infoCount = 0;
    omp_set_num_threads(omp_get_max_threads());

    auto start = high_resolution_clock::now();
#pragma omp parallel for reduction(+:errorCount, warningCount, infoCount)
    for (int i = 0; i < (int)lines.size(); i++) {
        if (lines[i].find("ERROR") != string::npos) errorCount++;
        else if (lines[i].find("WARNING") != string::npos) warningCount++;
        else if (lines[i].find("INFO") != string::npos) infoCount++;
    }
    auto end = high_resolution_clock::now();
    auto totalDuration = duration_cast<milliseconds>(end - start).count();

    cout << "==========================================================" << endl;
    cout << "                     FINAL ANALYSIS                       " << endl;
    cout << "==========================================================" << endl;
    cout << left << setw(30) << " Total Lines Processed:" << lines.size() << endl;
    cout << left << setw(30) << " Errors Identified:" << errorCount << endl;
    cout << left << setw(30) << " Warnings Identified:" << warningCount << endl;
    cout << left << setw(30) << " Info Messages Identified:" << infoCount << endl;
    cout << "----------------------------------------------------------" << endl;
    cout << left << setw(30) << " Max Hardware Threads:" << omp_get_max_threads() << endl;
    cout << left << setw(30) << " Parallel Execution Time:" << totalDuration << " ms" << endl;
    cout << "==========================================================" << endl;

    return 0;
}