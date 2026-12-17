#include <iostream>
#include <fstream>
#include <string>
#include <cctype>
using namespace std;

const char* F1 = "f1.txt";
const char* F2 = "f2.txt";

bool hasSameStart(string s)
{
    char firsts[100];
    int cnt = 0;
    string cur = "";
    for (int i = 0; i <= s.size(); i++)
    {
        char c = (i < s.size()) ? s[i] : ' ';
        if (isalpha(c))
        {
            cur += c;
        } else {
            if (cur != "")
            {
                char f = tolower(cur[0]);
                for (int j = 0; j < cnt; j++)
                    if (firsts[j] == f) return true;
                firsts[cnt++] = f;
                cur = "";
            }
        }
    }
    return false;
}

void createFile()
{
    ofstream f(F1);
    int n;
    cout << "Number of lines: "; cin >> n;
    cin.ignore();
    for (int i = 0; i < n; i++)
    {
        string s;
        cout << "Line " << i + 1 << ": ";
        getline(cin, s);
        f << s << endl;
    }
    f.close();
}

void printFile(const char* name)
{
    ifstream f(name);
    string s;
    cout << "\n--- " << name << " ---\n";
    while (getline(f, s)) cout << s << endl;
    f.close();
}

void copyFile() 
{
    ifstream in(F1);
    ofstream out(F2);
    string s;
    while (getline(in, s))
    {
        if (!hasSameStart(s)) out << s << endl;
    }
    in.close();
    out.close();
}

void findShortest()
{
    ifstream f(F2);
    string s, shortest = "";
    bool found = false;
    while (getline(f, s))
    {
        string cur = "";
        for (int i = 0; i <= s.size(); i++)
        {
            char c = (i < s.size()) ? s[i] : ' ';
            if (isalpha(c)) cur += c;
            else
            {
                if (cur != "")
                {
                    if (!found || cur.size() < shortest.size())
                    {
                        shortest = cur;
                        found = true;
                    }
                    cur = "";
                }
            }
        }
    }
    f.close();
    if (found)
        cout << "Shortest word: " << shortest
             << " (" << shortest.size() << ")\n";
    else
        cout << "No words in F2.\n";
}

int main()
{
    createFile();
    printFile(F1);
    copyFile();
    printFile(F2);
    findShortest();
    return 0;
}