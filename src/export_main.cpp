#include "subject_exporter.h"

#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    const std::string inputPath = argc > 1 ? argv[1] : "gradebook_data.txt";
    const std::string outputPath = argc > 2 ? argv[2] : "subject_results.txt";

    SubjectExporter exporter;
    if (!exporter.exportFile(inputPath, outputPath)) return 1;

    std::cout << "Итоги по предметам выгружены в " << outputPath << ".\n";
    return 0;
}
