#ifndef MEDIAN_ALGORITHMS_H
#define MEDIAN_ALGORITHMS_H

#include <vector>
#include <algorithm>
#include <random>

// Método 5.1: Mediana por ordenação - O(n log n)
int median_by_sorting(std::vector<int>& data) {
    if (data.empty()) {
        throw std::invalid_argument("Cannot find median of empty array");
    }
    
    std::sort(data.begin(), data.end());
    return data[data.size() / 2];
}

// Particionamento (usa pivô aleatório para evitar pior caso)
int partition(std::vector<int>& arr, int left, int right) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(left, right);
    
    int random_index = dis(gen);
    int pivot = arr[random_index];
    std::swap(arr[random_index], arr[right]);
    
    int i = left - 1;
    for (int j = left; j < right; j++) {
        if (arr[j] <= pivot) {
            i++;
            std::swap(arr[i], arr[j]);
        }
    }
    
    std::swap(arr[i + 1], arr[right]);
    return i + 1;
}

// QuickSelect - O(n) médio
int quickselect(std::vector<int>& arr, int left, int right, int k) {
    if (left == right) {
        return arr[left];
    }
    
    int pivot_index = partition(arr, left, right);
    
    if (k == pivot_index) {
        return arr[k];
    } else if (k < pivot_index) {
        return quickselect(arr, left, pivot_index - 1, k);
    } else {
        return quickselect(arr, pivot_index + 1, right, k);
    }
}

// Método 5.2: Mediana por QuickSelect - O(n) médio
int median_by_quickselect(std::vector<int>& data) {
    if (data.empty()) {
        throw std::invalid_argument("Cannot find median of empty array");
    }
    
    size_t n = data.size();
    int k = n / 2;
    
    return quickselect(data, 0, n - 1, k);
}

#endif
