#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>

namespace {
constexpr int MAX_STUDENTS = 100;
constexpr int NAME_WIDTH = 14;
constexpr int ID_WIDTH = 10;
constexpr int GPA_WIDTH = 8;
constexpr int GPA_PRECISION = 1;
constexpr int AVG_PRECISION = 2;
} // namespace

int main() {
    const std::string inputFileName = "student.txt";
    const std::string outputFileName = "sorted_student.txt";

    std::ifstream inputFile(inputFileName);
    if (!inputFile.is_open()) {
        std::cerr << "Error: Could not open input file '" << inputFileName
                  << "' in the working directory.\n";
        return 1;
    }

    std::string names[MAX_STUDENTS];
    int ids[MAX_STUDENTS];
    double gpas[MAX_STUDENTS];
    int recordCount = 0;

    while (recordCount < MAX_STUDENTS &&
           inputFile >> names[recordCount] >> ids[recordCount] >> gpas[recordCount]) {
        ++recordCount;
    }
    inputFile.close();

    if (recordCount == 0) {
        std::cerr << "Error: No valid student records were read from '"
                  << inputFileName << "'.\n";
        return 1;
    }

    // Insertion sort by ascending name; keep ID and GPA attached to each name.
    for (int i = 1; i < recordCount; ++i) {
        const std::string currentName = names[i];
        const int currentId = ids[i];
        const double currentGpa = gpas[i];

        int j = i - 1;
        while (j >= 0 && names[j] > currentName) {
            names[j + 1] = names[j];
            ids[j + 1] = ids[j];
            gpas[j + 1] = gpas[j];
            --j;
        }

        names[j + 1] = currentName;
        ids[j + 1] = currentId;
        gpas[j + 1] = currentGpa;
    }

    std::ofstream outputFile(outputFileName);
    if (!outputFile.is_open()) {
        std::cerr << "Error: Could not open output file '" << outputFileName
                  << "' for writing.\n";
        return 1;
    }

    outputFile << std::left
               << std::setw(NAME_WIDTH) << "Name"
               << std::setw(ID_WIDTH) << "ID"
               << std::setw(GPA_WIDTH) << "GPA" << '\n';

    double gpaSum = 0.0;
    for (int i = 0; i < recordCount; ++i) {
        gpaSum += gpas[i];
        outputFile << std::left
                   << std::setw(NAME_WIDTH) << names[i]
                   << std::setw(ID_WIDTH) << ids[i]
                   << std::fixed << std::setprecision(GPA_PRECISION)
                   << std::setw(GPA_WIDTH) << gpas[i] << '\n';
    }

    const double averageGpa = gpaSum / static_cast<double>(recordCount);
    outputFile << '\n'
               << "Average GPA: "
               << std::fixed << std::setprecision(AVG_PRECISION)
               << averageGpa << '\n';

    outputFile.close();

    std::cout << "Sorted " << recordCount << " records into '"
              << outputFileName << "'.\n";
    std::cout << "Average GPA: "
              << std::fixed << std::setprecision(AVG_PRECISION)
              << averageGpa << '\n';

    return 0;
}