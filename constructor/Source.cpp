#include <iostream>
#include <cstring>
using namespace std;

class Student {
    char* name{ nullptr };
public:
    Student() = default;

    // normal constructor
    Student(const char* name) {
        setName(name);
    }

    // copy constructor
    Student(const Student& other) {
        cout << "[Copy constructor called]" << endl;
        setName(other.name);
    }

    // move constructor
    Student(Student&& obj) noexcept {
        cout << "[Move constructor called]" << endl;
        this->name = obj.name;
        obj.name = nullptr;
    }

    // copy assignment
    Student& operator=(const Student& other) {
        cout << "[Copy assignment called]" << endl;
        if (this != &other) setName(other.name);
        return *this;
    }

    void setName(const char* name) {
        if (this->name) delete[] this->name;
        if (name) {
            unsigned int len = strlen(name);
            this->name = new char[len + 1];
            strcpy_s(this->name, len + 1, name);
        }
    }

    ~Student() {
        if (name) delete[] name;
    }
};

void printName(const Student& stObj) {
    cout << "Student name printed from function." << endl;
}

Student createStudent() {
    bool flag = true;
    Student s1("Bob");
    Student s2("Alice");
    if (flag)
        return s1;
    else
        return s2;
}

int main() {
    // normal constructor
    Student st5("John");

    // move constructor (object is moved, not copied)
    Student st6 = move(st5);

    // copy constructor
    Student st7 = st6;

    cout << "\n--- createStudent() ---" << endl;
    // copy or move constructor 
    Student st4{ createStudent() };

    const unsigned int N = 30;
    char* name = new char[N];
    cout << "Enter student name: ";
    cin.getline(name, N);

    {
        // normal constructor
        Student st(name);

        printName(st);

        // copy constructor
        Student st2{ st };

        // default constructor
        Student st3;

        // copy assignment
        st3 = st2;
    }

    cout << name;
    delete[] name;
    return 0;
}
