#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <iomanip>
#include <string>
#include <algorithm>

using namespace std;

struct Person
{
    string name;
    double spent = 0.0;      // фактические расходы
    double shouldPay = 0.0;  // сколько должен был внести
};

// Удаление лишних пробелов в начале и конце строки
string trim(string s)
{
    while (!s.empty() && s.front() == ' ')
        s.erase(s.begin());

    while (!s.empty() && s.back() == ' ')
        s.pop_back();

    return s;
}

int main()
{
    ifstream fin("input.txt");
    ofstream fout("output.txt");
    setlocale(LC_ALL,"ru");
    if (!fin.is_open())
    {
        cout << "Ошибка: файл input.txt не найден!" << endl;
        return 1;
    }

    int n;
    fin >> n;

    Person* people = new Person[n];
    map<string, int> id; // имя -> номер участника

    // Чтение участников
    for (int i = 0; i < n; i++)
    {
        fin >> people[i].name;
        id[people[i].name] = i;
    }

    string line;
    getline(fin, line); // переход после первой строки

    // чтение покупок
    while (getline(fin, line))
    {
        line = trim(line);

        if (line.empty())
            continue;

        stringstream ss(line); // сжатие пробелов

        string buyer;
        double sum;

        ss >> buyer >> sum;

        // добавление расхода покупателю
        people[id[buyer]].spent += sum;

        bool* excluded = new bool[n];

        for (int i = 0; i < n; i++)
            excluded[i] = false;

        string slash;

        // Если после суммы есть /
        if (ss >> slash)
        {
            string rest;
            getline(ss, rest);

            rest = trim(rest);

            string name = "";

            for (int i = 0; i < rest.length(); i++)
            {
                char c = rest[i];

                if (c == ',' || c == ' ')
                {
                    if (!name.empty())
                    {
                        excluded[id[name]] = true;
                        name = "";
                    }
                }
                else
                {
                    name += c;
                }
            }

            if (!name.empty())
                excluded[id[name]] = true;
        }

        // подсчёт участников покупки
        int count = 0;

        for (int i = 0; i < n; i++)
            if (!excluded[i])
                count++;

        double part = sum / count;

        for (int i = 0; i < n; i++)
            if (!excluded[i])
                people[i].shouldPay += part;

        delete[] excluded;
    }

    fout << fixed << setprecision(1);

    //  ЗАДАНИЕ 1 
    for (int i = 0; i < n; i++)
    {
        fout << people[i].name << " "
            << people[i].spent << " "
            << people[i].shouldPay << endl;
    }

    //  ЗАДАНИЕ 2 

    string* debtorsName = new string[n]; // должники
    double* debtorsSum = new double[n];

    string* creditorsName = new string[n]; // кому должны вернуть
    double* creditorsSum = new double[n];

    int debtCount = 0;
    int credCount = 0;

    for (int i = 0; i < n; i++)
    {
        double diff = people[i].spent - people[i].shouldPay;

        if (diff > 0.001)
        {
            creditorsName[credCount] = people[i].name;
            creditorsSum[credCount] = diff;
            credCount++;
        }
        else if (diff < -0.001)
        {
            debtorsName[debtCount] = people[i].name;
            debtorsSum[debtCount] = -diff;
            debtCount++;
        }
    }

    int i = 0;
    int j = 0;

    // список переводов
    while (i < debtCount && j < credCount)
    {
        double pay = min(debtorsSum[i], creditorsSum[j]);

        fout << debtorsName[i] << " "
            << pay << " "
            << creditorsName[j] << endl;

        debtorsSum[i] -= pay;
        creditorsSum[j] -= pay;

        if (debtorsSum[i] < 0.001)
            i++;

        if (creditorsSum[j] < 0.001)
            j++;
    }

    delete[] people;
    delete[] debtorsName;
    delete[] debtorsSum;
    delete[] creditorsName;
    delete[] creditorsSum;

    fin.close();
    fout.close();

    cout << "Программа успешно выполнена. Результат записан в output.txt" << endl;

    return 0;
}