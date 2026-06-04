#include "pch.h"
#include "CppUnitTest.h"

#define UNIT_TEST
#include "../Lab9_2B/Lab9_2B.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTestLab9B
{
    TEST_CLASS(UnitTestLab9B)
    {
    public:

        TEST_METHOD(Test1_ThirdMark_Programming)
        {
            Student s;

            s = { "Ivanov", 1, COMPUTER_SCIENCE, 5, 4 };
            s.third.programming = 3;

            Assert::AreEqual(3, thirdMark(s));
        }

        TEST_METHOD(Test2_ThirdMark_Numerical)
        {
            Student s;

            s = { "Petrov", 2, INFORMATICS, 4, 5 };
            s.third.numerical = 5;

            Assert::AreEqual(5, thirdMark(s));
        }

        TEST_METHOD(Test3_ThirdMark_Pedagogy)
        {
            Student s;

            s = { "Sidorov", 3, MATH_ECONOMICS, 3, 4 };
            s.third.pedagogy = 4;

            Assert::AreEqual(4, thirdMark(s));
        }

        TEST_METHOD(Test4_Compare_BySpecialty)
        {
            Student a;
            Student b;

            a = { "Ivanov", 1, COMPUTER_SCIENCE, 5, 4 };
            a.third.programming = 5;

            b = { "Petrov", 2, INFORMATICS, 4, 5 };
            b.third.numerical = 3;

            Assert::IsTrue(compare(a, b));
        }

        TEST_METHOD(Test5_Compare_ByThirdMark)
        {
            Student a;
            Student b;

            a = { "Ivanov", 1, COMPUTER_SCIENCE, 5, 4 };
            a.third.programming = 3;

            b = { "Petrov", 2, COMPUTER_SCIENCE, 4, 5 };
            b.third.programming = 5;

            Assert::IsTrue(compare(a, b));
        }

        TEST_METHOD(Test6_Compare_BySurname)
        {
            Student a;
            Student b;

            a = { "Bondar", 1, COMPUTER_SCIENCE, 5, 4 };
            a.third.programming = 5;

            b = { "Ivanov", 2, COMPUTER_SCIENCE, 4, 5 };
            b.third.programming = 5;

            Assert::IsTrue(compare(a, b));
        }

        TEST_METHOD(Test7_SortStudents)
        {
            Student s[4];

            s[0] = { "Petrov", 2, INFORMATICS, 5, 4 };
            s[0].third.numerical = 5;

            s[1] = { "Ivanov", 1, COMPUTER_SCIENCE, 4, 5 };
            s[1].third.programming = 4;

            s[2] = { "Bondar", 1, COMPUTER_SCIENCE, 5, 5 };
            s[2].third.programming = 3;

            s[3] = { "Andriy", 2, COMPUTER_SCIENCE, 4, 4 };
            s[3].third.programming = 3;

            sortStudents(s, 4);

            Assert::AreEqual(string("Andriy"), s[0].surname);
            Assert::AreEqual(string("Bondar"), s[1].surname);
            Assert::AreEqual(string("Ivanov"), s[2].surname);
            Assert::AreEqual(string("Petrov"), s[3].surname);
        }

        TEST_METHOD(Test8_IndexSort)
        {
            Student s[4];

            s[0] = { "Petrov", 2, INFORMATICS, 5, 4 };
            s[0].third.numerical = 5;

            s[1] = { "Ivanov", 1, COMPUTER_SCIENCE, 4, 5 };
            s[1].third.programming = 4;

            s[2] = { "Bondar", 1, COMPUTER_SCIENCE, 5, 5 };
            s[2].third.programming = 3;

            s[3] = { "Andriy", 2, COMPUTER_SCIENCE, 4, 4 };
            s[3].third.programming = 3;

            int idx[4];

            indexSort(s, idx, 4);

            Assert::AreEqual(3, idx[0]);
            Assert::AreEqual(2, idx[1]);
            Assert::AreEqual(1, idx[2]);
            Assert::AreEqual(0, idx[3]);
        }

        TEST_METHOD(Test9_BinarySearch_Found)
        {
            Student s[4];

            s[0] = { "Petrov", 2, INFORMATICS, 5, 4 };
            s[0].third.numerical = 5;

            s[1] = { "Ivanov", 1, COMPUTER_SCIENCE, 4, 5 };
            s[1].third.programming = 4;

            s[2] = { "Bondar", 1, COMPUTER_SCIENCE, 5, 5 };
            s[2].third.programming = 3;

            s[3] = { "Andriy", 2, COMPUTER_SCIENCE, 4, 4 };
            s[3].third.programming = 3;

            sortStudents(s, 4);

            int pos = binarySearch(s, 4, "Ivanov", COMPUTER_SCIENCE, 4);

            Assert::AreEqual(2, pos);
        }

        TEST_METHOD(Test10_BinarySearch_NotFound)
        {
            Student s[3];

            s[0] = { "Ivanov", 1, COMPUTER_SCIENCE, 5, 4 };
            s[0].third.programming = 3;

            s[1] = { "Petrov", 2, INFORMATICS, 4, 5 };
            s[1].third.numerical = 5;

            s[2] = { "Sidorov", 3, MATH_ECONOMICS, 3, 4 };
            s[2].third.pedagogy = 4;

            sortStudents(s, 3);

            int pos = binarySearch(s, 3, "Koval", COMPUTER_SCIENCE, 5);

            Assert::AreEqual(-1, pos);
        }

        TEST_METHOD(Test11_BinarySearch_FirstElement)
        {
            Student s[3];

            s[0] = { "Ivanov", 1, COMPUTER_SCIENCE, 5, 4 };
            s[0].third.programming = 3;

            s[1] = { "Petrov", 2, INFORMATICS, 4, 5 };
            s[1].third.numerical = 5;

            s[2] = { "Sidorov", 3, MATH_ECONOMICS, 3, 4 };
            s[2].third.pedagogy = 4;

            sortStudents(s, 3);

            int pos = binarySearch(s, 3, "Ivanov", COMPUTER_SCIENCE, 3);

            Assert::AreEqual(0, pos);
        }
    };
}