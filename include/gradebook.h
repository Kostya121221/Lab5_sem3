#pragma once

#include <memory>
#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

class University;

class User {
public:
    User(int id, std::string name);
    virtual ~User() = default;

    int id() const;
    const std::string& name() const;
    virtual std::string roleName() const = 0;

private:
    int id_;
    std::string name_;
};

class SuperUser final : public User {
public:
    using User::User;
    std::string roleName() const override;

    bool addTeacher(University& university, int id,
                    const std::string& name) const;
    bool addStudent(University& university, int id,
                    const std::string& name) const;
    int addSubject(University& university,
                   const std::string& name) const;
    bool assignTeacher(University& university, int subjectId,
                       int teacherId) const;
    bool assignStudent(University& university, int subjectId,
                       int studentId) const;
};

class Teacher final : public User {
public:
    using User::User;
    std::string roleName() const override;

    int addSubject(University& university,
                   const std::string& name) const;
    bool addTeacher(University& university, int id,
                    const std::string& name) const;
    bool assignTeacher(University& university, int subjectId,
                       int teacherId) const;
    bool assignStudent(University& university, int subjectId,
                       int studentId) const;
    int addReport(University& university, int subjectId,
                  const std::string& title,
                  std::size_t places = 1) const;
    int addLab(University& university, int subjectId,
               const std::string& title) const;
    bool reviewRegistration(University& university, int subjectId,
                            int reportId, int studentId,
                            bool approved) const;
    bool reviewReport(University& university, int subjectId,
                      int reportId, int studentId,
                      bool passed) const;
    bool reviewLab(University& university, int subjectId,
                   int labId, int studentId,
                   bool accepted, int grade = 0) const;
    void showSubjectGrades(const University& university,
                           int subjectId) const;
};

class Student final : public User {
public:
    using User::User;
    std::string roleName() const override;

    bool signUpForReport(University& university, int subjectId,
                         int reportId) const;
    bool cancelReportSignup(University& university, int subjectId,
                            int reportId) const;
    bool submitReport(University& university, int subjectId,
                      int reportId) const;
    bool submitLab(University& university, int subjectId,
                   int labId) const;
    void showAllGrades(const University& university) const;
};

class UserFactory {
public:
    static std::unique_ptr<SuperUser> createSuperUser(
        int id, const std::string& name);
    static std::unique_ptr<Teacher> createTeacher(
        int id, const std::string& name);
    static std::unique_ptr<Student> createStudent(
        int id, const std::string& name);
};

enum class RegistrationStatus {
    Pending,
    Approved,
    Declined,
    Cancelled,
    Submitted,
    Passed,
    Failed
};

enum class LabStatus {
    Pending,
    Rejected,
    Accepted
};

struct LabRecord {
    LabStatus status = LabStatus::Pending;
    int grade = 0;
};

class Report {
public:
    Report(int id, std::string title, std::size_t places);

    int id() const;
    const std::string& title() const;
    bool signUp(int studentId);
    bool cancelSignup(int studentId);
    bool decideSignup(int studentId, bool approved);
    bool submit(int studentId);
    bool review(int studentId, bool passed);
    std::string statusFor(int studentId) const;

private:
    bool hasFreePlace() const;

    int id_;
    std::string title_;
    std::size_t places_;
    std::unordered_map<int, RegistrationStatus> registrations_;
};

class LabWork {
public:
    LabWork(int id, std::string title);

    int id() const;
    const std::string& title() const;
    bool submit(int studentId);
    bool review(int studentId, bool accepted, int grade);
    std::string statusFor(int studentId) const;

private:
    int id_;
    std::string title_;
    std::unordered_map<int, LabRecord> records_;
};

class Subject {
public:
    Subject(int id, std::string name);

    int id() const;
    const std::string& name() const;
    bool hasTeacher(int teacherId) const;
    bool hasStudent(int studentId) const;
    bool addTeacher(int teacherId);
    bool addStudent(int studentId);
    Report* findReport(int reportId);
    const Report* findReport(int reportId) const;
    LabWork* findLab(int labId);
    const LabWork* findLab(int labId) const;

    std::vector<int> teacherIds;
    std::vector<int> studentIds;
    std::vector<Report> reports;
    std::vector<LabWork> labs;

private:
    int id_;
    std::string name_;
};

class University {
public:
    bool addUser(std::unique_ptr<User> user);
    Teacher* getTeacher(int teacherId);
    Student* getStudent(int studentId);
    int createSubject(const std::string& name);
    bool assignTeacher(int subjectId, int teacherId);
    bool assignStudent(int subjectId, int studentId);
    int addReport(int teacherId, int subjectId, const std::string& title,
                  std::size_t places);
    int addLab(int teacherId, int subjectId, const std::string& title);

    bool signUpForReport(int studentId, int subjectId, int reportId);
    bool cancelReportSignup(int studentId, int subjectId, int reportId);
    bool reviewRegistration(int teacherId, int subjectId, int reportId,
                            int studentId, bool approved);
    bool submitReport(int studentId, int subjectId, int reportId);
    bool reviewReport(int teacherId, int subjectId, int reportId,
                      int studentId, bool passed);
    bool submitLab(int studentId, int subjectId, int labId);
    bool reviewLab(int teacherId, int subjectId, int labId,
                   int studentId, bool accepted, int grade);

    bool saveExportData(const std::string& path) const;
    void printUsers() const;
    void printCatalog() const;
    bool printSubjectGrades(int teacherId, int subjectId) const;
    void printStudentGrades(int studentId) const;

private:
    Subject* findSubject(int subjectId);
    const Subject* findSubject(int subjectId) const;
    Student* findStudent(int studentId);
    const Student* findStudent(int studentId) const;
    Teacher* findTeacher(int teacherId);
    const Teacher* findTeacher(int teacherId) const;
    bool teacherCanManage(int teacherId, int subjectId) const;

    int nextSubjectId_ = 1;
    int nextAssignmentId_ = 1;
    std::unordered_map<int, std::unique_ptr<User>> users_;
    std::vector<Subject> subjects_;
};
