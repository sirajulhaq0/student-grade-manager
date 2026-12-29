// Student Grade Manager
// Software Construction & Development - Practice Task
#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
using namespace std;

class Student {
public:
    string roll, name;
    double marks;

    Student(string r, string n, double m) : roll(r), name(n), marks(m) {
        if (r.empty() || n.empty())
            throw invalid_argument("Roll number and name cannot be empty");
        if (!(m >= 0 && m <= 100))
            throw invalid_argument("Marks must be between 0 and 100");
    }

    char grade() const {
        if (marks >= 80) return 'A';
        if (marks >= 70) return 'B';
        if (marks >= 60) return 'C';
        if (marks >= 50) return 'D';
        return 'F';
    }
};

class GradeBook {
    map<string, Student> students;
public:
    void add(const Student& s) {
        if (!students.emplace(s.roll, s).second)
            throw invalid_argument("Roll number already exists");
    }
    const Student* find(const string& roll) const {
        auto it = students.find(roll);
        return it == students.end() ? nullptr : &it->second;
    }
    double average() const {
        if (students.empty()) return 0;
        double total = 0;
        for (const auto& item : students) total += item.second.marks;
        return total / students.size();
    }
    size_t count() const { return students.size(); }
};

string ask(const string& label) {
    string value;
    cout << label;
    getline(cin, value);
    return value;
}

int main() {
    GradeBook book;
    cout << "=== Student Grade Manager ===\n";
    while (cin) {
        string choice = ask("1.Add 2.Search 3.Average 4.Exit: ");
        try {
            if (choice == "1") {
                string roll = ask("Roll: ");
                string name = ask("Name: ");
                book.add(Student(roll, name, stod(ask("Marks: "))));
                cout << "Student added\n";
            } else if (choice == "2") {
                const Student* s = book.find(ask("Roll: "));
                if (s) cout << s->name << ": " << s->marks << " (" << s->grade() << ")\n";
                else cout << "Not found\n";
            } else if (choice == "3") {
                cout << "Average: " << book.average() << "\n";
            } else if (choice == "4") {
                break;
            } else {
                cout << "Invalid choice\n";
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }
    return 0;
}
