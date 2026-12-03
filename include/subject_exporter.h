#pragma once

#include <string>

class SubjectExporter {
public:
    bool exportFile(const std::string& inputPath,
                    const std::string& outputPath) const;
};
