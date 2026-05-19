#define CRT_SECURE_NO_WARNING
#include <iostream>
#include <fstream>
#include <cstdlib>
#include "worker.h"

using namespace std;

void insertionSort(worker a[], int n)
{
    for (int i = 1; i < n; i++)
    {
        worker key = a[i];
        int j = i - 1;

        while (j >= 0 && a[j] > key) //{11 1 12 2}
        {
            a[j + 1] = a[j]; // {11 11 12 2}
            j = j - 1; // -1
        }

        a[j + 1] = key; //{1 11 12 2}
    }
}

void selectionSort(worker a[], int n)
{
    for (int i = 0; i < n - 1; i++)// 0 1 2//{11 1 12 2}
    {
        int minIndex = i; //0(11) 

        for (int j = i + 1; j < n; j++) //1(1) //2(12) //3(2)
        {
            if (a[minIndex] > a[j]) // 11>1 11>12 
            {
                minIndex = j; //(1)
            }
        }
        swap(a[i], a[minIndex]); //{1 11 12 2} {}
    }
}

void bubbleSort(worker a[], int n) //{11 1 12 2}
{
    for (int i = 0; i < n - 1; i++) //0 1 2 
    {
        for (int j = 0; j < n - i - 1; j++) //0 1 2
        {
            if (a[j] > a[j + 1])
            {
                swap(a[j], a[j + 1]); //-> {1 11 12 2} -> {1 11 12 2} -> {1 11 2 12}
            }
        }
    }
}

void shellSort(worker a[], int n) //{10 7 9 8 2 5 6}
{
    for (int gap = n / 2; gap > 0; gap = gap / 2) //gap = 3
    {
        for (int i = gap; i < n; i++) //i=3 4 5
        {
            worker temp = a[i]; //a[3] [4] [5]
            int j = i; //j=[3] [4] [5]

            while (j >= gap && a[j - gap] > temp)
            {
                a[j] = a[j - gap];
                j = j - gap;
            }

            a[j] = temp; //{8 7 9 10 2 5 6} -> {8 2 9 10 7 5 6}
        }
    }
}

int partition(worker a[], int low, int high)
{
    worker pivot = a[high]; //{11 1 12 2}
    int i = low - 1;

    for (int j = low; j < high; j++) //j=11 j=1
    {
        if (pivot > a[j]) //(2 > 11) (2 > 1)
        {
            i++;
            swap(a[i], a[j]); //{1 11 12 2}
        }
    }

    swap(a[i + 1], a[high]); //{1 11 12 2} -> {1 2 12 11}

    return i + 1;
}

void quickSort(worker a[], int low, int high)
{
    if (low < high)
    {
        int p = partition(a, low, high);

        quickSort(a, low, p - 1);
        quickSort(a, p + 1, high);
    }
}

int compareWorker(const void* x, const void* y)
{
    worker* a = (worker*)x;
    worker* b = (worker*)y;

    if (*a > *b)
        return 1;

    if (*b > *a)
        return -1;

    return 0;
}

int main()
{
    worker workers[10];

    ifstream fin("worker.txt");

    if (!fin)
    {
        cout << "file not found\n";
        return 0;
    }

    for (int i = 0; i < 10; i++)
    {
        fin >> workers[i];
    }

    fin.close();

    cout << "Original workers:\n";

    for (int i = 0; i < 10; i++)
    {
        cout << workers[i] << endl;
    }
    
    insertionSort(workers, 10);
    // selectionSort(workers, 10);
    // bubbleSort(workers, 10);
    // shellSort(workers, 10);
    // quickSort(workers, 0, 9);
    // qsort(workers, 10, sizeof(worker), compareWorker);

    cout << "\nSorted workers:\n";

    for (int i = 0; i < 10; i++)
    {
        cout << workers[i] << endl;
    }

    ofstream fout("worker.bin", ios::binary);

    for (int i = 0; i < 10; i++)
    {
        fout.write((char*)&workers[i], sizeof(worker));
    }

    fout.close();

    worker w2[10];

    ifstream fin2("worker.bin", ios::binary);

    for (int i = 0; i < 10; i++)
    {
        fin2.read((char*)&w2[i], sizeof(worker));
    }

    fin2.close();

    int exp;

    cout << "\nEnter work experience: ";
    cin >> exp;

    int NowIs = 2026;

    bool found = false;

    cout << "\nWorkers with experience more than "
        << exp << ":\n";

    for (int i = 0; i < 10; i++)
    {
        int experience = NowIs - w2[i].getICS();

        if (experience > exp)
        {
            cout << w2[i] << endl;
            found = true;
        }
    }

    if (!found)
    {
        cout << "No workers found\n";
    }

    return 0;
}
