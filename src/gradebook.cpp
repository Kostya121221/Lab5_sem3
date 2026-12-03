#include "gradebook.h"

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <utility>

User::User(int id, std::string name)
    : id_(id), name_(std::move(name)) {}

int User::id() const { return id_; }
const std::string& User::name() const { return name_; }

std::string SuperUser::roleName() const { return "Суперпользователь"; }
std::string Teacher::roleName() const { return "Преподаватель"; }
std::string Student::roleName() const { return "Студент"; }

std::unique_ptr<SuperUser> UserFactory::createSuperUser(
    int id, const std::string& name) {
    return std::make_unique<SuperUser>(id, name);
}

std::unique_ptr<Teacher> UserFactory::createTeacher(
    int id, const std::string& name) {
    return std::make_unique<Teacher>(id, name);
}

std::unique_ptr<Student> UserFactory::createStudent(
    int id, const std::string& name) {
    return std::make_unique<Student>(id, name);
}

bool SuperUser::addTeacher(University& university, int id,
                           const std::string& name) const {
    return university.addUser(UserFactory::createTeacher(id, name));
}

bool SuperUser::addStudent(University& university, int id,
                           const std::string& name) const {
    return university.addUser(UserFactory::createStudent(id, name));
}

int SuperUser::addSubject(University& university,
                          const std::string& name) const {
    return university.createSubject(name);
}

bool SuperUser::assignTeacher(University& university, int subjectId,
                              int teacherId) const {
    return university.assignTeacher(subjectId, teacherId);
}

bool SuperUser::assignStudent(University& university, int subjectId,
                              int studentId) const {
    return university.assignStudent(subjectId, studentId);
}

int Teacher::addSubject(University& university,
                        const std::string& name) const {
    const int subjectId = university.createSubject(name);
    if (subjectId != 0 && !university.assignTeacher(subjectId, id())) {
        return 0;
    }
    return subjectId;
}

bool Teacher::addTeacher(University& university, int id,
                         const std::string& name) const {
    return university.addUser(UserFactory::createTeacher(id, name));
}

bool Teacher::assignTeacher(University& university, int subjectId,
                            int teacherId) const {
    return university.assignTeacher(subjectId, teacherId);
}

bool Teacher::assignStudent(University& university, int subjectId,
                            int studentId) const {
    return university.assignStudent(subjectId, studentId);
}

int Teacher::addReport(University& university, int subjectId,
                       const std::string& title, std::size_t places) const {
    return university.addReport(id(), subjectId, title, places);
}

int Teacher::addLab(University& university, int subjectId,
                    const std::string& title) const {
    return university.addLab(id(), subjectId, title);
}

bool Teacher::reviewRegistration(University& university, int subjectId,
                                 int reportId, int studentId,
                                 bool approved) const {
    return university.reviewRegistration(id(), subjectId, reportId,
                                         studentId, approved);
}

bool Teacher::reviewReport(University& university, int subjectId,
                           int reportId, int studentId,
                           bool passed) const {
    return university.reviewReport(id(), subjectId, reportId,
                                   studentId, passed);
}

bool Teacher::reviewLab(University& university, int subjectId, int labId,
                        int studentId, bool accepted, int grade) const {
    return university.reviewLab(id(), subjectId, labId, studentId,
                                accepted, grade);
}

void Teacher::showSubjectGrades(const University& university,
                                int subjectId) const {
    university.printSubjectGrades(id(), subjectId);
}

bool Student::signUpForReport(University& university, int subjectId,
                              int reportId) const {
    return university.signUpForReport(id(), subjectId, reportId);
}

bool Student::cancelReportSignup(University& university, int subjectId,
                                 int reportId) const {
    return university.cancelReportSignup(id(), subjectId, reportId);
}

bool Student::submitReport(University& university, int subjectId,
                           int reportId) const {
    return university.submitReport(id(), subjectId, reportId);
}

bool Student::submitLab(University& university, int subjectId,
                        int labId) const {
    return university.submitLab(id(), subjectId, labId);
}

void Student::showAllGrades(const University& university) const {
    university.printStudentGrades(id());
}

Report::Report(int id, std::string title, std::size_t places)
    : id_(id), title_(std::move(title)), places_(places) {}

int Report::id() const { return id_; }
const std::string& Report::title() const { return title_; }

bool Report::hasFreePlace() const {
    std::size_t occupied = 0;
    for (const auto& [studentId, status] : registrations_) {
        (void)studentId;
        if (status != RegistrationStatus::Cancelled &&
            status != RegistrationStatus::Declined) {
            ++occupied;
        }
    }
    return occupied < places_;
}

bool Report::signUp(int studentId) {
    const auto existing = registrations_.find(studentId);
    if (existing != registrations_.end() &&
        existing->second != RegistrationStatus::Cancelled &&
        existing->second != RegistrationStatus::Declined) {
        return false;
    }
    if (!hasFreePlace()) {
        return false;
    }
    registrations_[studentId] = RegistrationStatus::Pending;
    return true;
}

bool Report::cancelSignup(int studentId) {
    auto it = registrations_.find(studentId);
    if (it == registrations_.end() || it->second != RegistrationStatus::Pending) {
        return false;
    }
    it->second = RegistrationStatus::Cancelled;
    return true;
}

bool Report::decideSignup(int studentId, bool approved) {
    auto it = registrations_.find(studentId);
    if (it == registrations_.end() || it->second != RegistrationStatus::Pending) {
        return false;
    }
    it->second = approved ? RegistrationStatus::Approved
                          : RegistrationStatus::Declined;
    return true;
}

bool Report::submit(int studentId) {
    auto it = registrations_.find(studentId);
    if (it == registrations_.end() ||
        it->second != RegistrationStatus::Approved) {
        return false;
    }
    it->second = RegistrationStatus::Submitted;
    return true;
}

bool Report::review(int studentId, bool passed) {
    auto it = registrations_.find(studentId);
    if (it == registrations_.end() || it->second != RegistrationStatus::Submitted) {
        return false;
    }
    it->second = passed ? RegistrationStatus::Passed : RegistrationStatus::Failed;
    return true;
}

std::string Report::statusFor(int studentId) const {
    const auto it = registrations_.find(studentId);
    if (it == registrations_.end()) return "нет записи";
    switch (it->second) {
    case RegistrationStatus::Pending: return "ожидает подтверждения";
    case RegistrationStatus::Approved: return "запись подтверждена";
    case RegistrationStatus::Declined: return "запись отклонена";
    case RegistrationStatus::Cancelled: return "запись отменена";
    case RegistrationStatus::Submitted: return "сдано, ожидает проверки";
    case RegistrationStatus::Passed: return "сдано";
    case RegistrationStatus::Failed: return "не сдано";
    }
    return "неизвестный статус";
}

LabWork::LabWork(int id, std::string title)
    : id_(id), title_(std::move(title)) {}

int LabWork::id() const { return id_; }
const std::string& LabWork::title() const { return title_; }

bool LabWork::submit(int studentId) {
    auto it = records_.find(studentId);
    if (it != records_.end() && it->second.status != LabStatus::Rejected) {
        return false;
    }
    records_[studentId] = {LabStatus::Pending, 0};
    return true;
}

bool LabWork::review(int studentId, bool accepted, int grade) {
    auto it = records_.find(studentId);
    if (it == records_.end() || it->second.status != LabStatus::Pending) {
        return false;
    }
    if (accepted && (grade < 1 || grade > 10)) {
        return false;
    }
    it->second.status = accepted ? LabStatus::Accepted : LabStatus::Rejected;
    it->second.grade = accepted ? grade : 0;
    return true;
}

std::string LabWork::statusFor(int studentId) const {
    const auto it = records_.find(studentId);
    if (it == records_.end()) return "не сдано";
    if (it->second.status == LabStatus::Pending) return "ожидает проверки";
    if (it->second.status == LabStatus::Rejected) return "отклонено";
    return "оценка " + std::to_string(it->second.grade);
}

Subject::Subject(int id, std::string name)
    : id_(id), name_(std::move(name)) {}

int Subject::id() const { return id_; }
const std::string& Subject::name() const { return name_; }

bool Subject::hasTeacher(int teacherId) const {
    return std::find(teacherIds.begin(), teacherIds.end(), teacherId) != teacherIds.end();
}

bool Subject::hasStudent(int studentId) const {
    return std::find(studentIds.begin(), studentIds.end(), studentId) != studentIds.end();
}

bool Subject::addTeacher(int teacherId) {
    if (hasTeacher(teacherId)) return false;
    teacherIds.push_back(teacherId);
    return true;
}

bool Subject::addStudent(int studentId) {
    if (hasStudent(studentId)) return false;
    studentIds.push_back(studentId);
    return true;
}

Report* Subject::findReport(int reportId) {
    for (auto& report : reports) if (report.id() == reportId) return &report;
    return nullptr;
}

const Report* Subject::findReport(int reportId) const {
    for (const auto& report : reports) if (report.id() == reportId) return &report;
    return nullptr;
}

LabWork* Subject::findLab(int labId) {
    for (auto& lab : labs) if (lab.id() == labId) return &lab;
    return nullptr;
}

const LabWork* Subject::findLab(int labId) const {
    for (const auto& lab : labs) if (lab.id() == labId) return &lab;
    return nullptr;
}

bool University::addUser(std::unique_ptr<User> user) {
    if (!user || user->id() <= 0 || user->name().empty() ||
        users_.find(user->id()) != users_.end()) {
        return false;
    }

    // В системе может существовать только один суперпользователь.
    if (dynamic_cast<SuperUser*>(user.get())) {
        for (const auto& [id, existingUser] : users_) {
            (void)id;
            if (dynamic_cast<const SuperUser*>(existingUser.get())) {
                return false;
            }
        }
    }

    users_.emplace(user->id(), std::move(user));
    return true;
}

Teacher* University::getTeacher(int teacherId) {
    return findTeacher(teacherId);
}

Student* University::getStudent(int studentId) {
    return findStudent(studentId);
}

int University::createSubject(const std::string& name) {
    if (name.empty()) return 0;
    const int id = nextSubjectId_++;
    subjects_.emplace_back(id, name);
    return id;
}

bool University::assignTeacher(int subjectId, int teacherId) {
    Subject* subject = findSubject(subjectId);
    if (!subject || !findTeacher(teacherId)) return false;
    return subject->addTeacher(teacherId);
}

bool University::assignStudent(int subjectId, int studentId) {
    Subject* subject = findSubject(subjectId);
    if (!subject || !findStudent(studentId)) return false;
    return subject->addStudent(studentId);
}

int University::addReport(int teacherId, int subjectId,
                          const std::string& title, std::size_t places) {
    Subject* subject = findSubject(subjectId);
    if (!teacherCanManage(teacherId, subjectId) || !subject ||
        title.empty() || places == 0) return 0;
    const int id = nextAssignmentId_++;
    subject->reports.emplace_back(id, title, places);
    return id;
}

int University::addLab(int teacherId, int subjectId,
                        const std::string& title) {
    Subject* subject = findSubject(subjectId);
    if (!teacherCanManage(teacherId, subjectId) || !subject ||
        title.empty()) return 0;
    const int id = nextAssignmentId_++;
    subject->labs.emplace_back(id, title);
    return id;
}

bool University::signUpForReport(int studentId, int subjectId, int reportId) {
    Subject* subject = findSubject(subjectId);
    Report* report = subject ? subject->findReport(reportId) : nullptr;
    return subject && subject->hasStudent(studentId) && findStudent(studentId) &&
           report && report->signUp(studentId);
}

bool University::cancelReportSignup(int studentId, int subjectId, int reportId) {
    Subject* subject = findSubject(subjectId);
    Report* report = subject ? subject->findReport(reportId) : nullptr;
    return subject && subject->hasStudent(studentId) && report &&
           report->cancelSignup(studentId);
}

bool University::reviewRegistration(int teacherId, int subjectId, int reportId,
                                    int studentId, bool approved) {
    Subject* subject = findSubject(subjectId);
    Report* report = subject ? subject->findReport(reportId) : nullptr;
    return teacherCanManage(teacherId, subjectId) && subject &&
           subject->hasStudent(studentId) && report &&
           report->decideSignup(studentId, approved);
}

bool University::submitReport(int studentId, int subjectId, int reportId) {
    Subject* subject = findSubject(subjectId);
    Report* report = subject ? subject->findReport(reportId) : nullptr;
    return subject && subject->hasStudent(studentId) && report &&
           report->submit(studentId);
}

bool University::reviewReport(int teacherId, int subjectId, int reportId,
                              int studentId, bool passed) {
    Subject* subject = findSubject(subjectId);
    Report* report = subject ? subject->findReport(reportId) : nullptr;
    return teacherCanManage(teacherId, subjectId) && subject &&
           subject->hasStudent(studentId) && report &&
           report->review(studentId, passed);
}

bool University::submitLab(int studentId, int subjectId, int labId) {
    Subject* subject = findSubject(subjectId);
    LabWork* lab = subject ? subject->findLab(labId) : nullptr;
    return subject && subject->hasStudent(studentId) && lab &&
           lab->submit(studentId);
}

bool University::reviewLab(int teacherId, int subjectId, int labId,
                           int studentId, bool accepted, int grade) {
    Subject* subject = findSubject(subjectId);
    LabWork* lab = subject ? subject->findLab(labId) : nullptr;
    return teacherCanManage(teacherId, subjectId) && subject &&
           subject->hasStudent(studentId) && lab &&
           lab->review(studentId, accepted, grade);
}

bool University::saveExportData(const std::string& path) const {
    std::ofstream output(path);
    if (!output) return false;

    for (const auto& subject : subjects_) {
        output << "SUBJECT " << subject.id() << ' '
               << std::quoted(subject.name()) << '\n';
        for (int studentId : subject.studentIds) {
            const Student* student = findStudent(studentId);
            if (!student) continue;
            output << "STUDENT " << subject.id() << ' ' << studentId << ' '
                   << std::quoted(student->name()) << '\n';
            for (const auto& report : subject.reports) {
                output << "GRADE " << subject.id() << ' ' << studentId << ' '
                       << std::quoted(student->name()) << ' '
                       << std::quoted("Доклад") << ' '
                       << std::quoted(report.title()) << ' '
                       << std::quoted(report.statusFor(studentId)) << '\n';
            }
            for (const auto& lab : subject.labs) {
                output << "GRADE " << subject.id() << ' ' << studentId << ' '
                       << std::quoted(student->name()) << ' '
                       << std::quoted("Лабораторная") << ' '
                       << std::quoted(lab.title()) << ' '
                       << std::quoted(lab.statusFor(studentId)) << '\n';
            }
        }
    }
    return output.good();
}

void University::printUsers() const {
    std::vector<const User*> users;
    users.reserve(users_.size());
    for (const auto& [id, user] : users_) {
        (void)id;
        users.push_back(user.get());
    }
    std::sort(users.begin(), users.end(), [](const User* left, const User* right) {
        return left->id() < right->id();
    });

    std::cout << "\nПользователи системы (роль определяется полиморфно):\n";
    for (const User* user : users) {
        std::cout << "  " << user->roleName() << ": " << user->name()
                  << " (ID " << user->id() << ")\n";
    }
}

void University::printCatalog() const {
    std::cout << "\nПредметы и задания (используйте указанные ID):\n";
    for (const auto& subject : subjects_) {
        std::cout << "\nПредмет #" << subject.id() << " «" << subject.name() << "»\n";
        std::cout << "  Преподаватели:";
        if (subject.teacherIds.empty()) std::cout << " нет";
        for (int id : subject.teacherIds) {
            const auto it = users_.find(id);
            if (it != users_.end()) {
                std::cout << " " << it->second->name() << " (ID " << id << ")";
            }
        }
        std::cout << "\n  Студенты:";
        if (subject.studentIds.empty()) std::cout << " нет";
        for (int id : subject.studentIds) {
            const auto it = users_.find(id);
            if (it != users_.end()) {
                std::cout << " " << it->second->name() << " (ID " << id << ")";
            }
        }
        std::cout << '\n';
        for (const auto& report : subject.reports) {
            std::cout << "  Доклад #" << report.id() << ": «" << report.title() << "»\n";
        }
        for (const auto& lab : subject.labs) {
            std::cout << "  Лабораторная #" << lab.id() << ": «" << lab.title() << "»\n";
        }
    }
}

bool University::printSubjectGrades(int teacherId, int subjectId) const {
    const Subject* subject = findSubject(subjectId);
    if (!teacherCanManage(teacherId, subjectId)) {
        std::cout << "Нет доступа: преподаватель не назначен на этот предмет.\n";
        return false;
    }
    if (!subject) {
        std::cout << "Предмет не найден.\n";
        return false;
    }
    std::cout << "\nЖурнал предмета «" << subject->name() << "»\n";
    for (int studentId : subject->studentIds) {
        const Student* student = findStudent(studentId);
        if (!student) continue;
        std::cout << student->name() << ":\n";
        for (const auto& report : subject->reports) {
            std::cout << "  Доклад «" << report.title() << "»: "
                      << report.statusFor(studentId) << '\n';
        }
        for (const auto& lab : subject->labs) {
            std::cout << "  Лабораторная «" << lab.title() << "»: "
                      << lab.statusFor(studentId) << '\n';
        }
    }
    return true;
}

void University::printStudentGrades(int studentId) const {
    const Student* student = findStudent(studentId);
    if (!student) {
        std::cout << "Студент не найден.\n";
        return;
    }
    std::cout << "\nОценки студента " << student->name() << " по всем предметам:\n";
    for (const auto& subject : subjects_) {
        if (!subject.hasStudent(studentId)) continue;
        std::cout << "Предмет «" << subject.name() << "»:\n";
        for (const auto& report : subject.reports) {
            std::cout << "  Доклад «" << report.title() << "»: "
                      << report.statusFor(studentId) << '\n';
        }
        for (const auto& lab : subject.labs) {
            std::cout << "  Лабораторная «" << lab.title() << "»: "
                      << lab.statusFor(studentId) << '\n';
        }
    }
}

Subject* University::findSubject(int subjectId) {
    for (auto& subject : subjects_) if (subject.id() == subjectId) return &subject;
    return nullptr;
}

const Subject* University::findSubject(int subjectId) const {
    for (const auto& subject : subjects_) if (subject.id() == subjectId) return &subject;
    return nullptr;
}

Student* University::findStudent(int studentId) {
    const auto it = users_.find(studentId);
    return it == users_.end() ? nullptr : dynamic_cast<Student*>(it->second.get());
}

const Student* University::findStudent(int studentId) const {
    const auto it = users_.find(studentId);
    return it == users_.end() ? nullptr : dynamic_cast<const Student*>(it->second.get());
}

Teacher* University::findTeacher(int teacherId) {
    const auto it = users_.find(teacherId);
    return it == users_.end() ? nullptr : dynamic_cast<Teacher*>(it->second.get());
}

const Teacher* University::findTeacher(int teacherId) const {
    const auto it = users_.find(teacherId);
    return it == users_.end() ? nullptr : dynamic_cast<const Teacher*>(it->second.get());
}

bool University::teacherCanManage(int teacherId, int subjectId) const {
    const Subject* subject = findSubject(subjectId);
    return findTeacher(teacherId) && subject && subject->hasTeacher(teacherId);
}
