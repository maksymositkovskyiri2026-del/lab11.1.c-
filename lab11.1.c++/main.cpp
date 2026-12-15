// Lab_11_1_CPP.cpp
// Осітковський Максим
// Лабораторна робота № 11.1
// Пошук символів у текстовому файлі (мова C++).
// Варіант 19

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

bool IsABC(char c)
{
    return c == 'a' || c == 'b' || c == 'c';
}

// Кількість груп із трьох букв a, b, c без перекриття
int CountGroups(const string& fname)
{
    ifstream fin(fname);
    string s;
    int count = 0;

    while (getline(fin, s))
    {
        int run = 0;

        for (size_t i = 0; i < s.length(); i++)
        {
            run = IsABC(s[i]) ? run + 1 : 0;

            if (run == 3)
            {
                count++;
                run = 0;
            }
        }
    }

    return count;
}

int main()
{
    string fname;

    cout << "File name t: ";
    getline(cin, fname);

    if (!ifstream(fname))
    {
        cout << "Failed to open the file." << endl;
        return 1;
    }

    cout << "Number of occurrences of groups consisting of the letters a, b, c: "
        << CountGroups(fname) << endl;

    return 0;
}
