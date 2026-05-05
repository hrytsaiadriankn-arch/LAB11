#include <iostream>
#include <fstream>
using namespace std;

// створення файлу з числами
void CreateBIN(const char* fname)
{
    ofstream f(fname, ios::binary);
    int x;
    char ch;

    do
    {
        cout << "Enter number: ";
        cin >> x;
        f.write((char*)&x, sizeof(x));

        cout << "Continue? (y/n): ";
        cin >> ch;
    } while (ch == 'y' || ch == 'Y');

    f.close();
}

// виведення файлу
void PrintBIN(const char* fname)
{
    ifstream f(fname, ios::binary);
    int x;

    while (f.read((char*)&x, sizeof(x)))
    {
        cout << x << " ";
    }
    cout << endl;

    f.close();
}

// знаходження мін, макс і середнього
void AnalyzeBIN(const char* fname, int& min, int& max, double& avg)
{
    ifstream f(fname, ios::binary);
    int x;
    int sum = 0, count = 0;

    f.read((char*)&x, sizeof(x));
    min = max = x;

    sum += x;
    count++;

    while (f.read((char*)&x, sizeof(x)))
    {
        if (x < min) min = x;
        if (x > max) max = x;

        sum += x;
        count++;
    }

    avg = (double)sum / count;

    f.close();
}

// запис результатів у файл
void WriteResult(const char* gname, double avgMinMax, double avgAll)
{
    ofstream g(gname, ios::binary);

    g.write((char*)&avgMinMax, sizeof(avgMinMax));
    g.write((char*)&avgAll, sizeof(avgAll));

    g.close();
}

// виведення результатів
void PrintResult(const char* gname)
{
    ifstream g(gname, ios::binary);
    double x;

    cout << "Result file:\n";
    while (g.read((char*)&x, sizeof(x)))
    {
        cout << x << endl;
    }

    g.close();
}

int main()
{
    char fname[100];
    cout << "Enter input file name: ";
    cin >> fname;

    CreateBIN(fname);
    cout << "Input file content:\n";
    PrintBIN(fname);

    int min, max;
    double avg;

    AnalyzeBIN(fname, min, max, avg);

    double avgMinMax = (min + max) / 2.0;

    char gname[100];
    cout << "Enter output file name: ";
    cin >> gname;

    WriteResult(gname, avgMinMax, avg);

    PrintResult(gname);

    return 0;
}