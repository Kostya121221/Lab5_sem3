#include "subject_exporter.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace {

struct WorkResult {
    std::string type;
    std::string title;
    std::string result;
};

struct StudentResult {
    int id = 0;
    std::string name;
    std::vector<WorkResult> works;
};

struct SubjectResult {
    std::string name;
    std::map<int, StudentResult> students;
};

} // namespace

bool SubjectExporter::exportFile(const std::string& inputPath,
                                 const std::string& outputPath) const {
    std::ifstream input(inputPath);
    if (!input) {
        std::cerr << "Не удалось открыть файл " << inputPath
                  << ". Сначала сохраните данные в главной программе.\n";
        return false;
    }

    std::map<int, SubjectResult> subjects;
    std::string line;
    int lineNumber = 0;
    while (std::getline(input, line)) {
        ++lineNumber;
        if (line.empty()) continue;

        std::istringstream row(line);
        std::string recordType;
        row >> recordType;

        if (recordType == "SUBJECT") {
            int subjectId = 0;
            std::string subjectName;
            if (!(row >> subjectId >> std::quoted(subjectName))) {
                std::cerr << "Ошибка формата в строке " << lineNumber << ".\n";
                return false;
            }
            subjects[subjectId].name = subjectName;
        } else if (recordType == "STUDENT") {
            int subjectId = 0;
            int studentId = 0;
            std::string studentName;
            if (!(row >> subjectId >> studentId >> std::quoted(studentName))) {
                std::cerr << "Ошибка формата в строке " << lineNumber << ".\n";
                return false;
            }
            auto subject = subjects.find(subjectId);
            if (subject == subjects.end()) {
                std::cerr << "Для строки " << lineNumber
                          << " не найден заголовок предмета.\n";
                return false;
            }
            StudentResult& student = subject->second.students[studentId];
            student.id = studentId;
            student.name = studentName;
        } else if (recordType == "GRADE") {
            int subjectId = 0;
            int studentId = 0;
            std::string studentName;
            WorkResult work;
            if (!(row >> subjectId >> studentId >> std::quoted(studentName)
                      >> std::quoted(work.type) >> std::quoted(work.title)
                      >> std::quoted(work.result))) {
                std::cerr << "Ошибка формата в строке " << lineNumber << ".\n";
                return false;
            }

            auto subject = subjects.find(subjectId);
            if (subject == subjects.end()) {
                std::cerr << "Для строки " << lineNumber
                          << " не найден заголовок предмета.\n";
                return false;
            }
            StudentResult& student = subject->second.students[studentId];
            student.id = studentId;
            student.name = studentName;
            student.works.push_back(std::move(work));
        } else {
            std::cerr << "Неизвестный тип записи в строке " << lineNumber << ".\n";
            return false;
        }
    }

    if (!input.eof()) {
        std::cerr << "Не удалось полностью прочитать " << inputPath << ".\n";
        return false;
    }

    std::ofstream output(outputPath);
    if (!output) {
        std::cerr << "Не удалось создать файл " << outputPath << ".\n";
        return false;
    }

    output << "ИТОГИ ПО ПРЕДМЕТАМ\n";
    for (const auto& [subjectId, subject] : subjects) {
        output << "\nПредмет #" << subjectId << ": " << subject.name << '\n';
        if (subject.students.empty()) {
            output << "  Студенты и работы пока не добавлены.\n";
        }
        for (const auto& [studentId, student] : subject.students) {
            output << "  Студент #" << studentId << " — " << student.name << ":\n";
            if (student.works.empty()) {
                output << "    Работ пока нет.\n";
            }
            for (const auto& work : student.works) {
                output << "    " << work.type << " «" << work.title
                       << "»: " << work.result << '\n';
            }
        }
    }

    if (!output) {
        std::cerr << "Ошибка при записи файла " << outputPath << ".\n";
        return false;
    }
    return true;
}
