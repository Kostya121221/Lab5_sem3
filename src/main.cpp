#include "gradebook.h"

#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <utility>

namespace {

int readInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        int value = 0;
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        }
        if (std::cin.eof()) return -1;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Введите целое число.\n";
    }
}

std::string readText(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

int readTwoChoice(const std::string& prompt) {
    while (true) {
        const int value = readInt(prompt);
        if (value == 1 || value == 2 || value == -1) return value;
        std::cout << "Выберите 1 или 2.\n";
    }
}

void showAction(const std::string& action, bool succeeded) {
    std::cout << (succeeded ? "[Выполнено] " : "[Не выполнено] ")
              << action << '\n';
}

void runSuperUserMenu(University& university, SuperUser& admin) {
    while (true) {
        std::cout << "\n--- Меню суперпользователя ---\n"
                  << "1. Добавить преподавателя\n"
                  << "2. Добавить студента\n"
                  << "3. Создать предмет\n"
                  << "4. Назначить преподавателя на предмет\n"
                  << "5. Записать студента на предмет\n"
                  << "6. Показать справочник\n"
                  << "0. Назад\n";
        const int choice = readInt("Ваш выбор: ");
        if (choice == 0 || choice == -1) return;

        if (choice == 1 || choice == 2) {
            const int id = readInt("ID нового пользователя: ");
            if (id == -1) return;
            const std::string name = readText("ФИО: ");
            const bool ok = choice == 1
                ? admin.addTeacher(university, id, name)
                : admin.addStudent(university, id, name);
            showAction("добавление пользователя", ok);
        } else if (choice == 3) {
            const std::string name = readText("Название предмета: ");
            const int id = admin.addSubject(university, name);
            if (id == 0) std::cout << "Не удалось создать предмет.\n";
            else std::cout << "Создан предмет с ID " << id << ".\n";
        } else if (choice == 4) {
            const int subjectId = readInt("ID предмета: ");
            if (subjectId == -1) return;
            const int teacherId = readInt("ID преподавателя: ");
            if (teacherId == -1) return;
            showAction("назначение преподавателя",
                       admin.assignTeacher(university, subjectId, teacherId));
        } else if (choice == 5) {
            const int subjectId = readInt("ID предмета: ");
            if (subjectId == -1) return;
            const int studentId = readInt("ID студента: ");
            if (studentId == -1) return;
            showAction("запись студента на предмет",
                       admin.assignStudent(university, subjectId, studentId));
        } else if (choice == 6) {
            university.printUsers();
            university.printCatalog();
        } else {
            std::cout << "Нет такого пункта меню.\n";
        }
    }
}

void runTeacherMenu(University& university, Teacher& teacher) {
    while (true) {
        std::cout << "\n--- Меню преподавателя: " << teacher.name() << " ---\n"
                  << "1. Добавить преподавателя\n"
                  << "2. Создать предмет (преподаватель назначится автоматически)\n"
                  << "3. Назначить преподавателя на предмет\n"
                  << "4. Записать студента на предмет\n"
                  << "5. Добавить доклад\n"
                  << "6. Добавить лабораторную работу\n"
                  << "7. Подтвердить или отклонить запись на доклад\n"
                  << "8. Принять сдачу доклада (сдано / не сдано)\n"
                  << "9. Принять или отклонить лабораторную\n"
                  << "10. Показать журнал предмета\n"
                  << "11. Показать справочник\n"
                  << "0. Назад\n";
        const int choice = readInt("Ваш выбор: ");
        if (choice == 0 || choice == -1) return;

        if (choice == 1) {
            const int id = readInt("ID нового преподавателя: ");
            if (id == -1) return;
            const std::string name = readText("ФИО: ");
            showAction("добавление преподавателя",
                       teacher.addTeacher(university, id, name));
        } else if (choice == 2) {
            const std::string name = readText("Название предмета: ");
            const int id = teacher.addSubject(university, name);
            if (id == 0) std::cout << "Не удалось создать предмет.\n";
            else std::cout << "Создан предмет #" << id
                           << ", преподаватель назначен автоматически.\n";
        } else if (choice == 3 || choice == 4) {
            const int subjectId = readInt("ID предмета: ");
            if (subjectId == -1) return;
            const int userId = readInt(choice == 3
                ? "ID преподавателя: " : "ID студента: ");
            if (userId == -1) return;
            const bool ok = choice == 3
                ? teacher.assignTeacher(university, subjectId, userId)
                : teacher.assignStudent(university, subjectId, userId);
            showAction(choice == 3 ? "назначение преподавателя"
                                   : "запись студента на предмет", ok);
        } else if (choice == 5) {
            const int subjectId = readInt("ID предмета: ");
            if (subjectId == -1) return;
            const std::string title = readText("Тема доклада: ");
            const int places = readInt("Число мест для докладчиков: ");
            if (places == -1) return;
            const int id = places > 0
                ? teacher.addReport(university, subjectId, title,
                                    static_cast<std::size_t>(places))
                : 0;
            if (id == 0) std::cout << "Не удалось добавить доклад.\n";
            else std::cout << "Добавлен доклад с ID " << id << ".\n";
        } else if (choice == 6) {
            const int subjectId = readInt("ID предмета: ");
            if (subjectId == -1) return;
            const std::string title = readText("Название лабораторной: ");
            const int id = teacher.addLab(university, subjectId, title);
            if (id == 0) std::cout << "Не удалось добавить лабораторную.\n";
            else std::cout << "Добавлена лабораторная с ID " << id << ".\n";
        } else if (choice == 7) {
            const int subjectId = readInt("ID предмета: ");
            if (subjectId == -1) return;
            const int reportId = readInt("ID доклада: ");
            if (reportId == -1) return;
            const int studentId = readInt("ID студента: ");
            if (studentId == -1) return;
            const int decision = readTwoChoice("1 — подтвердить, 2 — отклонить: ");
            if (decision == -1) return;
            showAction("обработка записи на доклад",
                       teacher.reviewRegistration(university, subjectId,
                           reportId, studentId, decision == 1));
        } else if (choice == 8) {
            const int subjectId = readInt("ID предмета: ");
            if (subjectId == -1) return;
            const int reportId = readInt("ID доклада: ");
            if (reportId == -1) return;
            const int studentId = readInt("ID студента: ");
            if (studentId == -1) return;
            const int decision = readTwoChoice("1 — сдано, 2 — не сдано: ");
            if (decision == -1) return;
            showAction("проверка доклада",
                       teacher.reviewReport(university, subjectId,
                           reportId, studentId, decision == 1));
        } else if (choice == 9) {
            const int subjectId = readInt("ID предмета: ");
            if (subjectId == -1) return;
            const int labId = readInt("ID лабораторной: ");
            if (labId == -1) return;
            const int studentId = readInt("ID студента: ");
            if (studentId == -1) return;
            const int decision = readTwoChoice("1 — принять, 2 — отклонить: ");
            if (decision == -1) return;
            int grade = 0;
            if (decision == 1) {
                grade = readInt("Оценка от 1 до 10: ");
                if (grade == -1) return;
            }
            showAction("проверка лабораторной",
                       teacher.reviewLab(university, subjectId, labId,
                           studentId, decision == 1, grade));
        } else if (choice == 10) {
            const int subjectId = readInt("ID предмета: ");
            if (subjectId == -1) return;
            teacher.showSubjectGrades(university, subjectId);
        } else if (choice == 11) {
            university.printUsers();
            university.printCatalog();
        } else {
            std::cout << "Нет такого пункта меню.\n";
        }
    }
}

void runStudentMenu(University& university, Student& student) {
    while (true) {
        std::cout << "\n--- Меню студента: " << student.name() << " ---\n"
                  << "1. Записаться на доклад\n"
                  << "2. Отменить неподтверждённую запись\n"
                  << "3. Отметить доклад как сданный\n"
                  << "4. Сдать лабораторную работу\n"
                  << "5. Посмотреть оценки по всем предметам\n"
                  << "6. Показать справочник\n"
                  << "0. Назад\n";
        const int choice = readInt("Ваш выбор: ");
        if (choice == 0 || choice == -1) return;

        if (choice >= 1 && choice <= 4) {
            const int subjectId = readInt("ID предмета: ");
            if (subjectId == -1) return;
            if (choice == 1 || choice == 2 || choice == 3) {
                const int reportId = readInt("ID доклада: ");
                if (reportId == -1) return;
                bool ok = false;
                if (choice == 1) ok = student.signUpForReport(university, subjectId, reportId);
                else if (choice == 2) ok = student.cancelReportSignup(university, subjectId, reportId);
                else ok = student.submitReport(university, subjectId, reportId);
                const char* action = choice == 1 ? "запись на доклад"
                                   : choice == 2 ? "отмена записи"
                                                 : "отправка доклада на проверку";
                showAction(action, ok);
            } else {
                const int labId = readInt("ID лабораторной: ");
                if (labId == -1) return;
                showAction("сдача лабораторной",
                           student.submitLab(university, subjectId, labId));
            }
        } else if (choice == 5) {
            student.showAllGrades(university);
        } else if (choice == 6) {
            university.printCatalog();
        } else {
            std::cout << "Нет такого пункта меню.\n";
        }
    }
}

void createDemonstrationData(University& university, SuperUser& admin) {
    admin.addTeacher(university, 10, "Анна Иванова");
    admin.addStudent(university, 20, "Мария Смирнова");
    admin.addStudent(university, 21, "Иван Петров");

    const int programming = admin.addSubject(university, "Основы программирования");
    admin.assignTeacher(university, programming, 10);
    admin.assignStudent(university, programming, 20);
    admin.assignStudent(university, programming, 21);

    Teacher* teacher = university.getTeacher(10);
    if (!teacher) return;
    const int oop = teacher->addSubject(university,
                                        "Объектно-ориентированное программирование");
    teacher->assignStudent(university, oop, 20);
    teacher->assignStudent(university, oop, 21);
    teacher->addReport(university, programming, "Классы и объекты", 1);
    teacher->addLab(university, programming, "Первая лабораторная работа");
    teacher->addLab(university, oop, "Наследование в C++");
}

} // namespace

int main() {
    University university;
    auto adminStorage = UserFactory::createSuperUser(1, "Администратор");
    SuperUser* admin = adminStorage.get();
    if (!university.addUser(std::move(adminStorage))) {
        std::cerr << "Не удалось создать суперпользователя.\n";
        return 1;
    }

    createDemonstrationData(university, *admin);

    std::cout << "Система выставления и учёта оценок — вариант 3\n"
              << "Демонстрационные пользователи и предметы уже добавлены.\n"
              << "Посмотрите справочник, чтобы узнать их ID.\n";
    university.printUsers();
    university.printCatalog();

    while (true) {
        std::cout << "\n=== Главное меню ===\n"
                  << "1. Суперпользователь\n"
                  << "2. Преподаватель\n"
                  << "3. Студент\n"
                  << "4. Показать пользователей и предметы\n"
                  << "5. Сохранить данные для отдельного приложения экспорта\n"
                  << "0. Выход\n";
        const int choice = readInt("Ваш выбор: ");
        if (choice == 0 || choice == -1) break;

        if (choice == 1) {
            runSuperUserMenu(university, *admin);
        } else if (choice == 2) {
            university.printUsers();
            const int id = readInt("Введите ID преподавателя: ");
            if (id == -1) break;
            Teacher* teacher = university.getTeacher(id);
            if (teacher) runTeacherMenu(university, *teacher);
            else std::cout << "Преподаватель с таким ID не найден.\n";
        } else if (choice == 3) {
            university.printUsers();
            const int id = readInt("Введите ID студента: ");
            if (id == -1) break;
            Student* student = university.getStudent(id);
            if (student) runStudentMenu(university, *student);
            else std::cout << "Студент с таким ID не найден.\n";
        } else if (choice == 4) {
            university.printUsers();
            university.printCatalog();
        } else if (choice == 5) {
            if (university.saveExportData("gradebook_data.txt")) {
                std::cout << "Данные сохранены в gradebook_data.txt. "
                          << "Теперь запустите ./gradebook_export.\n";
            } else {
                std::cout << "Не удалось записать gradebook_data.txt.\n";
            }
        } else {
            std::cout << "Нет такого пункта меню.\n";
        }
    }

    std::cout << "Работа программы завершена.\n";
    return 0;
}
