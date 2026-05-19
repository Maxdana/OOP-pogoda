#include <iostream>
#include <fstream>
#include <iomanip>
#include <Windows.h>

using namespace std;

class FunctionData
{
private:
    int n;
    int functionNumber;
    double* x;
    double* y;

public:
    FunctionData(int size, int number)
    {
        n = size;
        functionNumber = number;
        x = new double[n];
        y = new double[n];
    }

    ~FunctionData()
    {
        delete[] x;
        delete[] y;
    }

    friend istream& operator>>(istream& in, FunctionData& obj);
    friend ostream& operator<<(ostream& out, FunctionData& obj);
    friend void findMinMax(FunctionData& obj);

    void showGraph()
    {
        cout << "\nГрафік функції " << functionNumber << ":\n";

        for (int i = 0; i < n; i++)
        {
            cout << setw(2) << x[i] << " | ";

            for (int j = 0; j < y[i]; j++)
            {
                cout << "*";
            }

            cout << " (" << y[i] << ")" << endl;
        }
    }
};

istream& operator>>(istream& in, FunctionData& obj)
{
    double tempX, tempY1, tempY2;

    for (int i = 0; i < obj.n; i++)
    {
        in >> tempX >> tempY1 >> tempY2;

        obj.x[i] = tempX;

        if (obj.functionNumber == 1)
        {
            obj.y[i] = tempY1;
        }
        else
        {
            obj.y[i] = tempY2;
        }
    }

    return in;
}

ostream& operator<<(ostream& out, FunctionData& obj)
{
    out << "\nДані функції " << obj.functionNumber << ":\n";
    out << "X\tY\n";

    for (int i = 0; i < obj.n; i++)
    {
        out << obj.x[i] << "\t" << obj.y[i] << endl;
    }

    return out;
}

void findMinMax(FunctionData& obj)
{
    double min = obj.y[0];
    double max = obj.y[0];

    for (int i = 1; i < obj.n; i++)
    {
        if (obj.y[i] < min)
        {
            min = obj.y[i];
        }

        if (obj.y[i] > max)
        {
            max = obj.y[i];
        }
    }

    cout << "\nФункція " << obj.functionNumber << endl;
    cout << "Мінімальне значення: " << min << endl;
    cout << "Максимальне значення: " << max << endl;
}

void createStartFile()
{
    ofstream file("functions.txt");

    file << "1 15 18\n";
    file << "2 17 20\n";
    file << "3 19 22\n";
    file << "4 14 16\n";
    file << "5 21 25\n";
    file << "6 18 23\n";
    file << "7 20 24\n";

    file.close();
}

void createFormattedFile()
{
    ifstream in("functions.txt");
    ofstream out("functions_format.txt");

    double x, y1, y2;

    out << fixed << showpos << setprecision(3);

    while (in >> x >> y1 >> y2)
    {
        out << setw(10) << x << "\t"
            << setw(10) << y1 << "\t"
            << setw(10) << y2 << endl;
    }

    in.close();
    out.close();
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    createStartFile();

    FunctionData function1(7, 1);
    FunctionData function2(7, 2);

    ifstream file1("functions.txt");
    file1 >> function1;
    file1.close();

    ifstream file2("functions.txt");
    file2 >> function2;
    file2.close();

    cout << "===== Дані математичних функцій =====\n";

    cout << function1;
    findMinMax(function1);
    function1.showGraph();

    cout << "\n----------------------------------\n";

    cout << function2;
    findMinMax(function2);
    function2.showGraph();

    createFormattedFile();

    cout << "\nСтворено файл functions.txt";
    cout << "\nСтворено форматований файл functions_format.txt";
    cout << "\nПрограма завершена.\n";

    return 0;
}