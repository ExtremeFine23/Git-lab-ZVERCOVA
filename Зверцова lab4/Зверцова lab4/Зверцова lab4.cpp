#include <iostream>
#include <fstream>
#include <stdexcept>
#include <vector>
#include <string>
#include <sstream>


using namespace std;

void checkValidInput()
{
    if (cin.fail())
    {
        throw runtime_error("Incorrect input! Please enter numeric values.");
    }
}

void checkValidParams(int n, double a, double b, double h)
{
    if (n < 4)
    {
        throw invalid_argument("Incorrect parameter n! Must be n >= 4.");
    }
    if (a >= b)
    {
        throw invalid_argument("Incorrect interval! Must be a < b.");
    }
    if (h <= 0)
    {
        throw invalid_argument("Incorrect step! Must be h > 0.");
    }
}

double calculate(double x, int n)
{
    double y = 0;
    if (x < 7)
    {
        for (int i = 2; i <= n - 2; i++)
        {
            y += (x + i) * (x + i);
        }
    }
    else
    {
        y = x + 7;
    }
    return y;
}

// [ЛР4] Функція для зчитування вхідних параметрів з файлу
void loadParamsFromFile(const string& filename, double& a, double& b, double& h, int& n)
{
    ifstream fin(filename);
    if (!fin.is_open())
    {
        throw runtime_error("Cannot open input file: " + filename);
    }
    if (!(fin >> a >> b >> h >> n))
    {
        throw runtime_error("Invalid data format in file: " + filename);
    }
    fin.close();
}

int main()
{
    double a, b, h;
    int n;
    char save;
    int inputMode;

    try
    {
        // [ЛР4] Вибір джерела вхідних даних
        cout << "Select input mode (1 - keyboard, 2 - file 'input.txt'): ";
        cin >> inputMode;
        checkValidInput();

        if (inputMode == 2)
        {
            // [ЛР4] Завантаження параметрів з файлу
            loadParamsFromFile("input.txt", a, b, h, n);
            cout << "Loaded from file: a=" << a << ", b=" << b << ", h=" << h << ", n=" << n << "\n";
        }
        else if (inputMode == 1)
        {
            cout << "a = ";
            cin >> a;
            checkValidInput();

            cout << "b = ";
            cin >> b;
            checkValidInput();

            cout << "h = ";
            cin >> h;
            checkValidInput();

            cout << "n (n >= 4) = ";
            cin >> n;
            checkValidInput();
        }
        else
        {
            throw invalid_argument("Unknown input mode selected!");
        }

        // Проверяем все введенные параметры
        checkValidParams(n, a, b, h);

        // [ЛР4] Вектор рядків для збереження сформованої таблиці результатів
        vector<string> resultLines;
        resultLines.push_back("n = " + to_string(n));
        resultLines.push_back("  x     |   y");
        resultLines.push_back("----------------");

        // [ЛР4] Змінні для пошуку мінімального та максимального значення y
        double minY = 0, maxY = 0;
        bool isFirst = true;

        for (double x = a; x <= b + 1e-9; x += h)
        {
            double y = calculate(x, n);

            // [ЛР4] Оновлення мінімуму та максимуму
            if (isFirst)
            {
                minY = maxY = y;
                isFirst = false;
            }
            else
            {
                if (y < minY) minY = y;
                if (y > maxY) maxY = y;
            }

            // [ЛР4] Форматування поточного результату у рядок та запис у список
            ostringstream oss;
            oss << "  " << x << "\t|  " << y;
            resultLines.push_back(oss.str());
        }

        // [ЛР4] Додавання статистики в кінець списку рядків
        resultLines.push_back("----------------");
        ostringstream statsOss;
        statsOss << "Min Y = " << minY << ", Max Y = " << maxY;
        resultLines.push_back(statsOss.str());

        // [ЛР4] Виведення сформованих рядків на екран
        cout << "\n";
        for (const string& line : resultLines)
        {
            cout << line << "\n";
        }

        cout << "\nSave to file? (y/n): ";
        cin >> save;

        if (save == 'y' || save == 'Y')
        {
            ofstream fout("result.txt");
            // [ЛР4] Запис усіх сформованих рядків у файл
            for (const string& line : resultLines)
            {
                fout << line << "\n";
            }
            fout.close();
            cout << "Saved to result.txt\n";
        }
    }
    catch (const exception& ex)
    {
        cout << "\nError: " << ex.what() << endl;
        return 1;
    }

    return 0;
}
