#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

enum Spec {
    COMPUTER_SCIENCE,
    INFORMATICS,
    MATH_ECONOMICS,
    PHYSICS_INFORMATICS,
    LABOR_TRAINING
};

union ThirdMark {
    int programming;
    int numerical;
    int pedagogy;
};

struct Student {
    string surname;
    int course;
    Spec spec;
    int physics;
    int math;
    ThirdMark third;
};

// третя оцінка
int thirdMark(Student s) {
    if (s.spec == COMPUTER_SCIENCE)
        return s.third.programming;
    else if (s.spec == INFORMATICS)
        return s.third.numerical;
    else
        return s.third.pedagogy;
}

// порівняння:
// 1) спеціальність
// 2) третя оцінка
// 3) прізвище
bool compare(Student a, Student b) {
    if (a.spec != b.spec)
        return a.spec < b.spec;

    if (thirdMark(a) != thirdMark(b))
        return thirdMark(a) < thirdMark(b);

    return a.surname < b.surname;
}

// фізичне сортування
void sortStudents(Student* s, int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (!compare(s[j], s[j + 1]))
                swap(s[j], s[j + 1]);
}

// індексне сортування
void indexSort(Student* s, int* idx, int n) {
    for (int i = 0; i < n; i++)
        idx[i] = i;

    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (!compare(s[idx[j]], s[idx[j + 1]]))
                swap(idx[j], idx[j + 1]);
}

// бінарний пошук
int binarySearch(Student* s, int n, string surname, Spec spec, int mark) {
    int l = 0;
    int r = n - 1;

    Student key;
    key.surname = surname;
    key.spec = spec;
    key.course = 1;
    key.physics = 1;
    key.math = 1;

    if (spec == COMPUTER_SCIENCE)
        key.third.programming = mark;
    else if (spec == INFORMATICS)
        key.third.numerical = mark;
    else
        key.third.pedagogy = mark;

    while (l <= r) {
        int mid = (l + r) / 2;

        if (s[mid].surname == surname &&
            s[mid].spec == spec &&
            thirdMark(s[mid]) == mark)
            return mid;

        if (compare(s[mid], key))
            l = mid + 1;
        else
            r = mid - 1;
    }

    return -1;
}

// вивід таблиці
void print(Student* s, int n) {
    cout << "\n---------------------------------------------------------------------------------\n";
    cout << "| # | Surname | Course | Spec | Phys | Math | Prog | Num | Ped |\n";
    cout << "---------------------------------------------------------------------------------\n";

    for (int i = 0; i < n; i++) {
        cout << "| " << setw(2) << i + 1
            << " | " << setw(7) << s[i].surname
            << " | " << setw(6) << s[i].course
            << " | " << setw(4) << s[i].spec
            << " | " << setw(4) << s[i].physics
            << " | " << setw(4) << s[i].math;

        if (s[i].spec == COMPUTER_SCIENCE) {
            cout << " | " << setw(4) << s[i].third.programming
                << " |  -  |  -  |";
        }
        else if (s[i].spec == INFORMATICS) {
            cout << " |  -  | " << setw(4) << s[i].third.numerical
                << " |  -  |";
        }
        else {
            cout << " |  -  |  -  | " << setw(4) << s[i].third.pedagogy << " |";
        }

        cout << endl;
    }

    cout << "---------------------------------------------------------------------------------\n";
}

// вивід індексного сортування
void printIndexSort(Student* s, int* idx, int n) {
    cout << "\nIndex sorted table:\n";
    cout << "---------------------------------------------------------------------------------\n";
    cout << "| # | Surname | Course | Spec | Phys | Math | Prog | Num | Ped |\n";
    cout << "---------------------------------------------------------------------------------\n";

    for (int i = 0; i < n; i++) {
        int k = idx[i];

        cout << "| " << setw(2) << i + 1
            << " | " << setw(7) << s[k].surname
            << " | " << setw(6) << s[k].course
            << " | " << setw(4) << s[k].spec
            << " | " << setw(4) << s[k].physics
            << " | " << setw(4) << s[k].math;

        if (s[k].spec == COMPUTER_SCIENCE) {
            cout << " | " << setw(4) << s[k].third.programming
                << " |  -  |  -  |";
        }
        else if (s[k].spec == INFORMATICS) {
            cout << " |  -  | " << setw(4) << s[k].third.numerical
                << " |  -  |";
        }
        else {
            cout << " |  -  |  -  | " << setw(4) << s[k].third.pedagogy << " |";
        }

        cout << endl;
    }

    cout << "---------------------------------------------------------------------------------\n";
}

// введення
void input(Student* s, int n) {
    for (int i = 0; i < n; i++) {
        cout << "\nStudent #" << i + 1 << endl;

        cout << "Surname: ";
        cin >> s[i].surname;

        do {
            cout << "Course: ";
            cin >> s[i].course;
        } while (s[i].course < 1 || s[i].course > 6);

        int sp;
        do {
            cout << "Spec (0-CS, 1-Inf, 2-ME, 3-PI, 4-LT): ";
            cin >> sp;
        } while (sp < 0 || sp > 4);

        s[i].spec = (Spec)sp;

        do {
            cout << "Physics: ";
            cin >> s[i].physics;
        } while (s[i].physics < 1 || s[i].physics > 5);

        do {
            cout << "Math: ";
            cin >> s[i].math;
        } while (s[i].math < 1 || s[i].math > 5);

        if (s[i].spec == COMPUTER_SCIENCE) {
            do {
                cout << "Programming: ";
                cin >> s[i].third.programming;
            } while (s[i].third.programming < 1 || s[i].third.programming > 5);
        }
        else if (s[i].spec == INFORMATICS) {
            do {
                cout << "Numerical: ";
                cin >> s[i].third.numerical;
            } while (s[i].third.numerical < 1 || s[i].third.numerical > 5);
        }
        else {
            do {
                cout << "Pedagogy: ";
                cin >> s[i].third.pedagogy;
            } while (s[i].third.pedagogy < 1 || s[i].third.pedagogy > 5);
        }
    }
}

// меню
void menu(Student* s, int n) {
    int choice;

    do {
        cout << "\n1 - Show\n";
        cout << "2 - Sort\n";
        cout << "3 - Index sort\n";
        cout << "4 - Search\n";
        cout << "0 - Exit\n";
        cout << "Your choice: ";
        cin >> choice;

        if (choice == 1) {
            print(s, n);
        }

        else if (choice == 2) {
            sortStudents(s, n);
            cout << "Sorted\n";
            print(s, n);
        }

        else if (choice == 3) {
            int* idx = new int[n];

            indexSort(s, idx, n);
            printIndexSort(s, idx, n);

            delete[] idx;
        }

        else if (choice == 4) {
            string name;
            int sp;
            int mark;

            sortStudents(s, n);

            cout << "Surname: ";
            cin >> name;

            do {
                cout << "Spec (0-CS, 1-Inf, 2-ME, 3-PI, 4-LT): ";
                cin >> sp;
            } while (sp < 0 || sp > 4);

            do {
                cout << "Third mark: ";
                cin >> mark;
            } while (mark < 1 || mark > 5);

            int pos = binarySearch(s, n, name, (Spec)sp, mark);

            if (pos != -1)
                cout << "Found at position " << pos + 1 << endl;
            else
                cout << "Not found\n";
        }

    } while (choice != 0);
}

#ifndef UNIT_TEST

int main() {
    int n;

    do {
        cout << "n = ";
        cin >> n;
    } while (n <= 0);

    Student* s = new Student[n];

    input(s, n);
    menu(s, n);

    delete[] s;
    return 0;
}

#endif