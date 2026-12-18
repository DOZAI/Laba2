#include <iostream>
#include <random>
#include <chrono>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <clocale>

using namespace std;
using namespace std::chrono;

const int N = 100;
int arr[N];

void printArray(int a[])
{
    for (int i = 0; i < N; i++)
    {
        cout << a[i] << " ";
    }
    cout << endl;
}

void copyArray(int from[], int to[])
{
    for (int i = 0; i < N; i++)
    {
        to[i] = from[i];
    }
}

void generateArray()
{
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(-99, 99);

    for (int i = 0; i < N; i++)
    {
        arr[i] = dist(gen);
    }
}

void inputArray()
{
    cout << "Введите " << N << " целых чисел: " << endl;

    for (int i = 0; i < N; i++)
    {
        cin >> arr[i];
    }
}

void bubbleSort(int a[])
{
    for (int i = 0; i < N - 1; i++)
    {
        for (int j = 0; j < N - 1 - i; j++)
        {
            if (a[j] > a[j + 1])
            {
                swap(a[j], a[j + 1]);
            }
        }
    }
}

void insertionSort(int a[])
{
    for (int i = 1; i < N; i++)
    {
        int key = a[i];
        int j = i - 1;

        while (j >= 0 && a[j] > key)
        {
            a[j + 1] = a[j];
            j--;
        }

        a[j + 1] = key;
    }
}

void selectionSort(int a[])
{
    for (int i = 0; i < N - 1; i++)
    {
        int minIndex = i;

        for (int j = i + 1; j < N; j++)
        {
            if (a[j] < a[minIndex])
            {
                minIndex = j;
            }
        }

        swap(a[i], a[minIndex]);
    }
}

void cocktailSort(int a[])
{
    int left = 0;
    int right = N - 1;

    while (left < right)
    {
        for (int i = left; i < right; i++)
        {
            if (a[i] > a[i + 1])
            {
                swap(a[i], a[i + 1]);
            }
        }

        right--;

        for (int i = right; i > left; i--)
        {
            if (a[i] < a[i - 1])
            {
                swap(a[i], a[i - 1]);
            }
        }

        left++;
    }
}

void quickSort(int a[], int left, int right)
{
    if (left >= right)
    {
        return;
    }

    int pivot = a[(left + right) / 2];
    int i = left;
    int j = right;
    while (i <= j)
    {
        while (a[i] < pivot)
        {
            i++;
        }
        while (a[j] > pivot)
        {
            j--;
        }
        if (i <= j)
        {
            swap(a[i], a[j]);
            i++;
            j--;
        }
    }

    quickSort(a, left, j);
    quickSort(a, i, right);
}

void findMinMax(int a[], int &minValue, int &maxValue, int &minIndex, int &maxIndex)
{
    minValue = a[0];
    maxValue = a[0];
    minIndex = 0;
    maxIndex = 0;
    for (int i = 1; i < N; i++)
    {
        if (a[i] < minValue)
        {
            minValue = a[i];
            minIndex = i;
        }
        if (a[i] > maxValue)
        {
            maxValue = a[i];
            maxIndex = i;
        }
    }
}

void findEqualIndices(int a[], int value, int indices[], int &count)
{
    count = 0;

    for (int i = 0; i < N; i++)
    {
        if (a[i] == value)
        {
            indices[count] = i;
            count++;
        }
    }
}

bool binarySearch(int a[], int value)
{
    int left = 0;
    int right = N - 1;

    while (left <= right)
    {
        int middle = (left + right) / 2;

        if (a[middle] == value)
        {
            return true;
        }

        if (a[middle] < value)
        {
            left = middle + 1;
        }
        else
        {
            right = middle - 1;
        }
    }

    return false;
}

bool linearSearch(int a[], int value)
{
    for (int i = 0; i < N; i++)
    {
        if (a[i] == value)
        {
            return true;
        }
    }

    return false;
}

void reverseArray(int a[])
{
    for (int i = 0; i < N / 2; i++)
    {
        swap(a[i], a[N - 1 - i]);
    }
}

void sortAndMeasure()
{
    int work[N];

    copyArray(arr, work);
    auto t1 = steady_clock::now();
    bubbleSort(work);
    auto t2 = steady_clock::now();
    cout << "Пузырьковая сортировка: "
         << duration_cast<microseconds>(t2 - t1).count() << " мкс" << endl;

    copyArray(arr, work);
    t1 = steady_clock::now();
    insertionSort(work);
    t2 = steady_clock::now();
    cout << "Сортировка вставками: "
         << duration_cast<microseconds>(t2 - t1).count() << " мкс" << endl;

    copyArray(arr, work);
    t1 = steady_clock::now();
    selectionSort(work);
    t2 = steady_clock::now();
    cout << "Сортировка выбором: "
         << duration_cast<microseconds>(t2 - t1).count() << " мкс" << endl;

    copyArray(arr, work);
    t1 = steady_clock::now();
    cocktailSort(work);
    t2 = steady_clock::now();
    cout << "Шейкерная сортировка: "
         << duration_cast<microseconds>(t2 - t1).count() << " мкс" << endl;

    copyArray(arr, work);
    t1 = steady_clock::now();
    quickSort(work, 0, N - 1);
    t2 = steady_clock::now();
    cout << "Быстрая сортировка: "
         << duration_cast<microseconds>(t2 - t1).count() << " мкс" << endl;
}

void minMaxAndMeasure()
{
    int minValue, maxValue, minIndex, maxIndex;

    auto t1 = steady_clock::now();
    findMinMax(arr, minValue, maxValue, minIndex, maxIndex);
    auto t2 = steady_clock::now();

    cout << "Неотсортированный массив:" << endl;
    cout << "Минимум = " << minValue << " (индекс " << minIndex << ")" << endl;
    cout << "Максимум = " << maxValue << " (индекс " << maxIndex << ")" << endl;
    cout << "Время поиска: "
         << duration_cast<nanoseconds>(t2 - t1).count() << " нс" << endl;

    int work[N];
    copyArray(arr, work);
    quickSort(work, 0, N - 1);

    t1 = steady_clock::now();
    int minSorted = work[0];
    int maxSorted = work[N - 1];
    t2 = steady_clock::now();

    cout << "Отсортированный массив:" << endl;
    cout << "Минимум = " << minSorted << endl;
    cout << "Максимум = " << maxSorted << endl;
    cout << "Время поиска: "
         << duration_cast<nanoseconds>(t2 - t1).count() << " нс" << endl;
}

void averageAndMeasure()
{
    int minValue, maxValue, minIndex, maxIndex;
    findMinMax(arr, minValue, maxValue, minIndex, maxIndex);

    int average = round((minValue + maxValue) / 2.0);
    cout << "Среднее значение минимума и максимума: " << average << endl;

    int indices[N];
    int count;

    auto t1 = steady_clock::now();
    findEqualIndices(arr, average, indices, count);
    auto t2 = steady_clock::now();

    cout << "В неотсортированном массиве найдено элементов: " << count << endl;
    cout << "Индексы: ";
    for (int i = 0; i < count; i++)
    {
        cout << indices[i] << " ";
    }
    cout << endl;
    cout << "Время поиска: "
         << duration_cast<nanoseconds>(t2 - t1).count() << " нс" << endl;

    int work[N];
    copyArray(arr, work);
    quickSort(work, 0, N - 1);

    t1 = steady_clock::now();
    int *left = lower_bound(work, work + N, average);
    int *right = upper_bound(work, work + N, average);
    t2 = steady_clock::now();

    cout << "В отсортированном массиве найдено элементов: " << (right - left) << endl;
    cout << "Индексы: ";
    for (int *p = left; p != right; p++)
    {
        cout << (p - work) << " ";
    }
    cout << endl;
    cout << "Время поиска: "
         << duration_cast<nanoseconds>(t2 - t1).count() << " нс" << endl;
}

void countLessAndGreater()
{
    int a, b;
    cout << "Введите число a: ";
    cin >> a;
    cout << "Введите число b: ";
    cin >> b;

    int work[N];
    copyArray(arr, work);
    quickSort(work, 0, N - 1);

    int lessA = lower_bound(work, work + N, a) - work;
    int greaterB = (work + N) - upper_bound(work, work + N, b);

    cout << "Элементов меньше " << a << ": " << lessA << endl;
    cout << "Элементов больше " << b << ": " << greaterB << endl;
}

void searchAndCompare()
{
    int value;
    cout << "Введите число для поиска: ";
    cin >> value;

    int work[N];
    copyArray(arr, work);
    quickSort(work, 0, N - 1);

    bool binaryResult = binarySearch(work, value);
    bool linearResult = linearSearch(work, value);

    cout << "Бинарный поиск: "
         << (binaryResult ? "число найдено" : "число не найдено") << endl;
    cout << "Линейный поиск: "
         << (linearResult ? "число найдено" : "число не найдено") << endl;

    const int REPS = 100000;
    volatile int check = 0;

    auto t1 = steady_clock::now();
    for (int i = 0; i < REPS; i++)
    {
        check += binarySearch(work, value);
    }
    auto t2 = steady_clock::now();

    long long binaryTime = duration_cast<nanoseconds>(t2 - t1).count();

    t1 = steady_clock::now();
    for (int i = 0; i < REPS; i++)
    {
        check += linearSearch(work, value);
    }
    t2 = steady_clock::now();

    long long linearTime = duration_cast<nanoseconds>(t2 - t1).count();

    cout << fixed << setprecision(2);
    cout << "Среднее время бинарного поиска: "
         << (double)binaryTime / REPS << " нс" << endl;
    cout << "Среднее время линейного поиска: "
         << (double)linearTime / REPS << " нс" << endl;
}

void swapElements()
{
    int first, second;
    cout << "Введите первый индекс: ";
    cin >> first;
    cout << "Введите второй индекс: ";
    cin >> second;

    if (first < 0 || first >= N || second < 0 || second >= N)
    {
        cout << "Неверные индексы" << endl;
        return;
    }

    int work[N];
    copyArray(arr, work);

    const int REPS = 100000;

    auto t1 = steady_clock::now();
    for (int i = 0; i < REPS; i++)
    {
        swap(work[first], work[second]);
    }
    auto t2 = steady_clock::now();

    long long totalTime = duration_cast<nanoseconds>(t2 - t1).count();

    swap(arr[first], arr[second]);

    cout << fixed << setprecision(2);
    cout << "Элементы после обмена: arr[" << first << "] = " << arr[first]
         << ", arr[" << second << "] = " << arr[second] << endl;
    cout << "Среднее время одного обмена: "
         << (double)totalTime / REPS << " нс" << endl;
}

void individualTask()
{
    int minValue, maxValue, minIndex, maxIndex;

    findMinMax(arr, minValue, maxValue, minIndex, maxIndex);
    int differenceBefore = maxValue - minValue;

    reverseArray(arr);

    findMinMax(arr, minValue, maxValue, minIndex, maxIndex);
    int differenceAfter = maxValue - minValue;

    cout << "Разность между максимумом и минимумом до инверсии: "
         << differenceBefore << endl;
    cout << "Разность между максимумом и минимумом после инверсии: "
         << differenceAfter << endl;
    cout << "Массив после инверсии:" << endl;
    printArray(arr);
}

void showMenu()
{
    cout << endl;
    cout << "1. Заполнить массив случайными числами" << endl;
    cout << "2. Ввести массив вручную" << endl;
    cout << "3. Вывести массив" << endl;
    cout << "4. Сортировки и замер времени" << endl;
    cout << "5. Поиск минимума и максимума и замер времени" << endl;
    cout << "6. Среднее минимума и максимума и поиск совпадений" << endl;
    cout << "7. Подсчёт элементов меньше a и больше b" << endl;
    cout << "8. Бинарный и линейный поиск" << endl;
    cout << "9. Обмен двух элементов по индексам" << endl;
    cout << "10. Индивидуальное задание: инверсия массива" << endl;
    cout << "0. Выход" << endl;
    cout << "Выберите пункт: ";
}

int main()
{
    setlocale(LC_ALL, "Russian");

    int choice;

    while (true)
    {
        showMenu();
        cin >> choice;

        if (!cin)
        {
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 0)
        {
            break;
        }

        switch (choice)
        {
            case 1:
                generateArray();
                cout << "Массив заполнен случайными числами." << endl;
                break;

            case 2:
                inputArray();
                cout << "Массив введён." << endl;
                break;

            case 3:
                printArray(arr);
                break;

            case 4:
                sortAndMeasure();
                break;

            case 5:
                minMaxAndMeasure();
                break;

            case 6:
                averageAndMeasure();
                break;

            case 7:
                countLessAndGreater();
                break;

            case 8:
                searchAndCompare();
                break;

            case 9:
                swapElements();
                break;

            case 10:
                individualTask();
                break;

            default:
                cout << "Нет такого пункта" << endl;
                break;
        }
    }

    return 0;
}