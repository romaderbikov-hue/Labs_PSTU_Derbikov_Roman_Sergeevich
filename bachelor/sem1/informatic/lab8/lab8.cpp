#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;

struct Info
{
    char medium[50];
    float volume;
    char title[100];
    char author[100];
};

const char* FNAME = "info.dat";

void createFile()
{
    FILE* f = fopen(FNAME, "wb");
    if (!f) { cout << "File open error!" << endl; return; }
    int n;
    cout << "Number of records: "; cin >> n; cin.ignore();
    for (int i = 0; i < n; i++)
    {
        Info r;
        cout << "Record " << i + 1 << ":\n";
        cout << "Medium: "; cin.getline(r.medium, 50);
        cout << "Volume: "; cin >> r.volume; cin.ignore();
        cout << "Title: "; cin.getline(r.title, 100);
        cout << "Author: "; cin.getline(r.author, 100);
        fwrite(&r, sizeof(Info), 1, f);
    }
    fclose(f);
}

void printFile() {
    FILE* f = fopen(FNAME, "rb");
    if (!f) { cout << "File open error!" << endl; return; }
    Info r;
    int i = 0;
    cout << "\n--- File contents ---\n";
    while (fread(&r, sizeof(Info), 1, f) == 1)
    {
        i++;
        cout << i << ") " << r.medium << " | " << r.volume
             << " | " << r.title << " | " << r.author << endl;
    }
    if (!i) cout << "File is empty.\n";
    fclose(f);
}

void delByVol(float v)
{
    FILE* f = fopen(FNAME, "rb");
    if (!f) { cout << "Error!\n"; return; }
    Info a[1000];
    int n = 0;
    while (fread(&a[n], sizeof(Info), 1, f) == 1) n++;
    fclose(f);
    int idx = -1;
    for (int i = 0; i < n; i++)
        if (a[i].volume == v) { idx = i; break; }
    if (idx == -1) { cout << "Not found.\n"; return; }
    for (int i = idx; i < n - 1; i++) a[i] = a[i + 1];
    n--;
    f = fopen(FNAME, "wb");
    for (int i = 0; i < n; i++) fwrite(&a[i], sizeof(Info), 1, f);
    fclose(f);
    cout << "Deleted.\n";
}

void addBefore(int pos)
{
    FILE* f = fopen(FNAME, "rb");
    if (!f) { cout << "Error!\n"; return; }
    Info a[1000];
    int n = 0;
    while (fread(&a[n], sizeof(Info), 1, f) == 1) n++;
    fclose(f);
    if (pos < 1 || pos > n) { cout << "Invalid number.\n"; return; }
    Info r;
    cin.ignore();
    cout << "Medium: "; cin.getline(r.medium, 50);
    cout << "Volume: "; cin >> r.volume; cin.ignore();
    cout << "Title: "; cin.getline(r.title, 100);
    cout << "Author: "; cin.getline(r.author, 100);
    for (int i = n; i >= pos; i--) a[i] = a[i - 1];
    a[pos - 1] = r;
    n++;
    f = fopen(FNAME, "wb");
    for (int i = 0; i < n; i++) fwrite(&a[i], sizeof(Info), 1, f);
    fclose(f);
    cout << "Added.\n";
}

int main()
{
    createFile();
    printFile();
    float v;
    cout << "\nVolume to delete: "; cin >> v;
    delByVol(v);
    printFile();
    int p;
    cout << "\nIndex to insert before: "; cin >> p;
    addBefore(p);
    printFile();
    return 0;
}