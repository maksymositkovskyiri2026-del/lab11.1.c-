#include "pch.h"
#include "CppUnitTest.h"
#include <cstdio>
#include <fstream>
#include <string>
#include "../lab11.1.c++/main.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest111
{
    TEST_CLASS(UnitTest111)
    {
    private:
        // Створює тимчасовий файл, рахує групи та видаляє файл
        static int CountInText(const std::string& text)
        {
            const char* fname = "test_11_1.txt";
            {
                std::ofstream fout(fname);
                fout << text;
            }
            int result = CountGroups(fname);
            std::remove(fname);
            return result;
        }

    public:
        TEST_METHOD(EmptyFile)
        {
            Assert::AreEqual(0, CountInText(""));
        }

        TEST_METHOD(NoGroups)
        {
            Assert::AreEqual(0, CountInText("ab xy ca bz"));
        }

        TEST_METHOD(GroupsDoNotOverlap)
        {
            Assert::AreEqual(1, CountInText("aaaa"));
            Assert::AreEqual(2, CountInText("aaaaaa"));
        }

        TEST_METHOD(MixedLetters)
        {
            Assert::AreEqual(3, CountInText("abc cab bbb"));
        }

        TEST_METHOD(SeveralLines)
        {
            Assert::AreEqual(2, CountInText("abc\nxx cba\n"));
        }

        TEST_METHOD(GroupIsNotSplitBetweenLines)
        {
            Assert::AreEqual(0, CountInText("ab\nc"));
        }
    };
}