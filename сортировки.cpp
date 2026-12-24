#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
#include <stdexcept>
#include <string>
#include <set>

using namespace std;

// Заполнение массива в прямом порядке
void best_case(vector<int>& arr, int n)
{
    for (int i = 0; i < n; i++)
    {
        arr[i] = i + 1;
    }
}

// Заполнение массива в обратном порядке
void worst_case(vector<int>& arr, int n)
{
    for (int i = 0; i < n; i++)
    {
        arr[i] = n - i;
    }
}

// Заполнение массива в случайном порядке
void generate_random_data(vector<int>& arr, mt19937& generator)
{
    // заполнение с равномерным распределением данных в диапазоне от 1 до 1000000
    uniform_int_distribution<int> distribution(1, 1000000);
    for (size_t i = 0; i < arr.size(); i++) {
        arr[i] = distribution(generator);
    }
}

// Сортировка выбором
void selection_sort(vector<int>& a, int n, unsigned long long& comparisons,
    unsigned long long& swaps, bool count)
{
    for (int i = 0; i < n - 1; i++)
    {
        int min_index = i;
        for (int j = i + 1; j < n; j++)
        {
            if (count)
                comparisons++;

            if (a[j] < a[min_index])
                min_index = j;
        }

        if (min_index != i)
        {
            swap(a[i], a[min_index]);
            if (count)
                swaps++;
        }
    }
}

// Восстановление свойства двоичной кучи
void sift_down(vector<int>& a, int n, int i, unsigned long long& comparisons,
    unsigned long long& swaps, bool count)
{
    while (true)
    {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int largest = i;

        if (left < n)
        {
            if (count)
                comparisons++;

            if (a[left] > a[largest])
                largest = left;
        }

        if (right < n)
        {
            if (count)
                comparisons++;

            if (a[right] > a[largest])
                largest = right;
        }

        if (largest == i)
            return;

        swap(a[i], a[largest]);
        if (count)
            swaps++;

        i = largest;
    }
}

// Пирамидальная сортировка
void heap_sort(vector<int>& a, int n, unsigned long long& comparisons,
    unsigned long long& swaps, bool count)
{
    if (n < 2)
        return;

    // Построение двоичной кучи
    for (int i = n / 2 - 1; i >= 0; i--)
    {
        sift_down(a, n, i, comparisons, swaps, count);
    }

    // Перенос максимального элемента в конец массива
    for (int end = n - 1; end > 0; end--)
    {
        swap(a[0], a[end]);
        if (count)
            swaps++;

        sift_down(a, end, 0, comparisons, swaps, count);
    }
}

// Проверка корректности сортировки по эталонному массиву
void check_sorting(const vector<int>& arr, const vector<int>& sorted_data)
{
    if (arr != sorted_data)
        throw runtime_error("Array is not sorted correctly!");
}

// Запись средних значений
void add_to_file(int n, const string& type, int runs, long long selection_time,
    long long heap_time, long long sort_time, unsigned long long selection_comparisons,
    unsigned long long heap_comparisons, unsigned long long selection_swaps,
    unsigned long long heap_swaps, ofstream& file)
{
    vector<double> sum = {
        double(selection_time), double(heap_time), double(sort_time),
        double(selection_comparisons), double(heap_comparisons),
        double(selection_swaps), double(heap_swaps)
    };

    file << n << ";" << type;
    for (size_t k = 0; k < sum.size(); k++)
    {
        string s = to_string(sum[k] / runs);
        s.resize(s.find('.') + 3);
        replace(s.begin(), s.end(), '.', ',');
        file << ";" << s;
    }
    file << "\n";
}

int main()
{
    const int TEST_RUNS = 100;
    ofstream file("results.csv");
    if (!file)
        return 1;

    file << "size;order;selection_ns;heap_ns;sort_ns;selection_comparisons;heap_comparisons;selection_swaps;heap_swaps\n";

    int array_lengths[] = { 10, 100, 200, 500, 1000, 2000, 5000, 10000 };

    for (int n : array_lengths)
    {
        vector<int> data(n), arr(n), arr2(n), arr3(n), sorted_data(n);
        mt19937 generator(42);
        set<vector<int>> used_data;

        long long selection_time, heap_time, sort_time;
        unsigned long long selection_comparisons, heap_comparisons, selection_swaps, heap_swaps;

        // прямой порядок
        best_case(data, n);
        best_case(sorted_data, n);
        selection_time = heap_time = sort_time = 0;
        selection_comparisons = heap_comparisons = selection_swaps = heap_swaps = 0;

        for (int t = 0; t < TEST_RUNS; t++)
        {

            arr = data;
            arr2 = data;
            arr3 = data;

            auto start_selection = chrono::steady_clock::now();
            selection_sort(arr, n, selection_comparisons, selection_swaps, false);
            auto finish_selection = chrono::steady_clock::now();
            selection_time += chrono::duration_cast<chrono::nanoseconds>(finish_selection - start_selection).count();

            auto start_heap = chrono::steady_clock::now();
            heap_sort(arr2, n, heap_comparisons, heap_swaps, false);
            auto finish_heap = chrono::steady_clock::now();
            heap_time += chrono::duration_cast<chrono::nanoseconds>(finish_heap - start_heap).count();

            auto start_sort = chrono::steady_clock::now();
            std::sort(arr3.begin(), arr3.end());
            auto finish_sort = chrono::steady_clock::now();
            sort_time += chrono::duration_cast<chrono::nanoseconds>(finish_sort - start_sort).count();

            check_sorting(arr, sorted_data);
            check_sorting(arr2, sorted_data);
            check_sorting(arr3, sorted_data);

            // Подсчёт операций вне замеров времени
            if (t == 0)
            {
                arr = data;
                arr2 = data;
                selection_sort(arr, n, selection_comparisons, selection_swaps, true);
                heap_sort(arr2, n, heap_comparisons, heap_swaps, true);
                check_sorting(arr, sorted_data);
                check_sorting(arr2, sorted_data);
            }
        }
        selection_comparisons *= TEST_RUNS;
        heap_comparisons *= TEST_RUNS;
        selection_swaps *= TEST_RUNS;
        heap_swaps *= TEST_RUNS;
        add_to_file(n, "direct", TEST_RUNS, selection_time, heap_time, sort_time,
            selection_comparisons, heap_comparisons, selection_swaps, heap_swaps, file);

        // обратный
        worst_case(data, n);
        best_case(sorted_data, n);
        selection_time = heap_time = sort_time = 0;
        selection_comparisons = heap_comparisons = selection_swaps = heap_swaps = 0;

        for (int t = 0; t < TEST_RUNS; t++)
        {

            arr = data;
            arr2 = data;
            arr3 = data;

            auto start_selection = chrono::steady_clock::now();
            selection_sort(arr, n, selection_comparisons, selection_swaps, false);
            auto finish_selection = chrono::steady_clock::now();
            selection_time += chrono::duration_cast<chrono::nanoseconds>(finish_selection - start_selection).count();

            auto start_heap = chrono::steady_clock::now();
            heap_sort(arr2, n, heap_comparisons, heap_swaps, false);
            auto finish_heap = chrono::steady_clock::now();
            heap_time += chrono::duration_cast<chrono::nanoseconds>(finish_heap - start_heap).count();

            auto start_sort = chrono::steady_clock::now();
            std::sort(arr3.begin(), arr3.end());
            auto finish_sort = chrono::steady_clock::now();
            sort_time += chrono::duration_cast<chrono::nanoseconds>(finish_sort - start_sort).count();

            check_sorting(arr, sorted_data);
            check_sorting(arr2, sorted_data);
            check_sorting(arr3, sorted_data);

            // Подсчёт операций вне замеров времени
            if (t == 0)
            {
                arr = data;
                arr2 = data;
                selection_sort(arr, n, selection_comparisons, selection_swaps, true);
                heap_sort(arr2, n, heap_comparisons, heap_swaps, true);
                check_sorting(arr, sorted_data);
                check_sorting(arr2, sorted_data);
            }
        }
        selection_comparisons *= TEST_RUNS;
        heap_comparisons *= TEST_RUNS;
        selection_swaps *= TEST_RUNS;
        heap_swaps *= TEST_RUNS;
        add_to_file(n, "reverse", TEST_RUNS, selection_time, heap_time, sort_time,
            selection_comparisons, heap_comparisons, selection_swaps, heap_swaps, file);

        // случайный

        selection_time = heap_time = sort_time = 0;
        selection_comparisons = heap_comparisons = selection_swaps = heap_swaps = 0;

        for (int t = 0; t < TEST_RUNS; t++)
        {
            do
            {
                generate_random_data(data, generator);
            } while (!used_data.insert(data).second);
            sorted_data = data;
            std::sort(sorted_data.begin(), sorted_data.end());
            arr = data;
            arr2 = data;
            arr3 = data;

            auto start_selection = chrono::steady_clock::now();
            selection_sort(arr, n, selection_comparisons, selection_swaps, false);
            auto finish_selection = chrono::steady_clock::now();
            selection_time += chrono::duration_cast<chrono::nanoseconds>(finish_selection - start_selection).count();

            auto start_heap = chrono::steady_clock::now();
            heap_sort(arr2, n, heap_comparisons, heap_swaps, false);
            auto finish_heap = chrono::steady_clock::now();
            heap_time += chrono::duration_cast<chrono::nanoseconds>(finish_heap - start_heap).count();

            auto start_sort = chrono::steady_clock::now();
            std::sort(arr3.begin(), arr3.end());
            auto finish_sort = chrono::steady_clock::now();
            sort_time += chrono::duration_cast<chrono::nanoseconds>(finish_sort - start_sort).count();

            check_sorting(arr, sorted_data);
            check_sorting(arr2, sorted_data);
            check_sorting(arr3, sorted_data);

            // Подсчёт операций вне замеров времени
            arr = data;
            arr2 = data;
            selection_sort(arr, n, selection_comparisons, selection_swaps, true);
            heap_sort(arr2, n, heap_comparisons, heap_swaps, true);
            check_sorting(arr, sorted_data);
            check_sorting(arr2, sorted_data);
        }

        add_to_file(n, "random", TEST_RUNS, selection_time, heap_time, sort_time,
            selection_comparisons, heap_comparisons, selection_swaps, heap_swaps, file);
        cout << "size = " << n << " done" << endl;
    }

    file.close();
    return file ? 0 : 1;
}
