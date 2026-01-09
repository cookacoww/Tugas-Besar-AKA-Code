#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
#include <iomanip>

using namespace std;
using namespace std::chrono;

struct Mahasiswa {
    int id;
    float nilai;
};

// Fungsi Merge (Penggabungan)
void merge(vector<Mahasiswa>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    vector<Mahasiswa> L(n1), R(n2);

    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i].nilai <= R[j].nilai) {
            arr[k] = L[i]; i++;
        } else {
            arr[k] = R[j]; j++;
        }
        k++;
    }
    while (i < n1) { arr[k] = L[i]; i++; k++; }
    while (j < n2) { arr[k] = R[j]; j++; k++; }
}

void mergeSortRecursive(vector<Mahasiswa>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortRecursive(arr, left, mid);
        mergeSortRecursive(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

void mergeSortIterative(vector<Mahasiswa>& arr) {
    int n = arr.size();
    for (int curr_size = 1; curr_size <= n - 1; curr_size = 2 * curr_size) {
        for (int left_start = 0; left_start < n - 1; left_start += 2 * curr_size) {
            int mid = min(left_start + curr_size - 1, n - 1);
            int right_end = min(left_start + 2 * curr_size - 1, n - 1);
            merge(arr, left_start, mid, right_end);
        }
    }
}

vector<Mahasiswa> generateData(int n) {
    vector<Mahasiswa> data(n);
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dis(0.0, 100.0);
    for (int i = 0; i < n; ++i) {
        data[i].id = i + 1;
        data[i].nilai = dis(gen);
    }
    return data;
}

int main() {
    vector<int> test_sizes = {10, 100, 1000, 5000, 10000, 20000};
    cout << "Ukuran (N) \t Rekursif (ms) \t Iteratif (ms)" << endl;

    for (int n : test_sizes) {
        vector<Mahasiswa> dataAwal = generateData(n);
        vector<Mahasiswa> dataRekursif = dataAwal;
        vector<Mahasiswa> dataIteratif = dataAwal;

        auto startRec = high_resolution_clock::now();
        mergeSortRecursive(dataRekursif, 0, n - 1);
        auto stopRec = high_resolution_clock::now();
        double msRec = duration_cast<microseconds>(stopRec - startRec).count() / 1000.0;

        auto startIter = high_resolution_clock::now();
        mergeSortIterative(dataIteratif);
        auto stopIter = high_resolution_clock::now();
        double msIter = duration_cast<microseconds>(stopIter - startIter).count() / 1000.0;

        cout << n << " \t\t " << msRec << " \t\t " << msIter << endl;
    }
    return 0;
}
