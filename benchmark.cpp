#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <chrono>
#include <iomanip>
#include "median_algorithms.h"

std::vector<std::vector<int>> load_samples(const std::string& filename) {
    std::vector<std::vector<int>> samples;
    std::ifstream file(filename);
    
    if (!file.is_open()) {
        return samples;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        
        std::vector<int> sample;
        std::stringstream ss(line);
        std::string value;
        
        while (std::getline(ss, value, ',')) {
            sample.push_back(std::stoi(value));
        }
        
        samples.push_back(sample);
    }
    
    file.close();
    return samples;
}

std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

std::vector<int> load_sizes(const std::string& metadata_file) {
    std::vector<int> sizes;
    std::ifstream file(metadata_file);
    
    if (!file.is_open()) {
        std::cerr << "Erro: não foi possível abrir " << metadata_file << std::endl;
        return sizes;
    }
    
    std::string line;
    bool in_sizes_section = false;
    
    while (std::getline(file, line)) {
        line = trim(line);
        
        if (line == "sizes") {
            in_sizes_section = true;
            continue;
        }
        
        if (in_sizes_section && !line.empty()) {
            try {
                int size = std::stoi(line);
                sizes.push_back(size);
            } catch (const std::exception& e) {
                continue;
            }
        }
    }
    
    file.close();
    return sizes;
}

std::string get_filename_for_size(int size, const std::string& data_dir = "benchmark_data") {
    std::stringstream ss;
    ss << data_dir << "/size_" << std::setfill('0') << std::setw(8) << size << ".csv";
    return ss.str();
}

struct BenchmarkResult {
    int size;
    double avg_time_ns;
    double avg_time_ms;
    int num_samples;
    std::vector<int> medians;  // Medianas calculadas para verificação
};

BenchmarkResult benchmark_sorting(int size, const std::vector<std::vector<int>>& samples, int warmup_runs = 3) {
    BenchmarkResult result;
    result.size = size;
    result.num_samples = samples.size();
    
    // Aquecimento
    for (int w = 0; w < warmup_runs; w++) {
        for (const auto& sample : samples) {
            std::vector<int> data = sample;
            volatile int median = median_by_sorting(data);
            (void)median;
        }
    }
    
    // Medição
    long long total_time_ns = 0;
    
    for (const auto& sample : samples) {
        std::vector<int> data = sample;
        
        auto start = std::chrono::high_resolution_clock::now();
        int median = median_by_sorting(data);
        auto end = std::chrono::high_resolution_clock::now();
        
        auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
        total_time_ns += duration.count();
        
        result.medians.push_back(median);
    }
    
    result.avg_time_ns = static_cast<double>(total_time_ns) / samples.size();
    result.avg_time_ms = result.avg_time_ns / 1000000.0;
    
    return result;
}

BenchmarkResult benchmark_quickselect(int size, const std::vector<std::vector<int>>& samples, int warmup_runs = 3) {
    BenchmarkResult result;
    result.size = size;
    result.num_samples = samples.size();
    
    // Aquecimento
    for (int w = 0; w < warmup_runs; w++) {
        for (const auto& sample : samples) {
            std::vector<int> data = sample;
            volatile int median = median_by_quickselect(data);
            (void)median;
        }
    }
    
    // Medição
    long long total_time_ns = 0;
    
    for (const auto& sample : samples) {
        std::vector<int> data = sample;
        
        auto start = std::chrono::high_resolution_clock::now();
        int median = median_by_quickselect(data);
        auto end = std::chrono::high_resolution_clock::now();
        
        auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start);
        total_time_ns += duration.count();
        
        result.medians.push_back(median);
    }
    
    result.avg_time_ns = static_cast<double>(total_time_ns) / samples.size();
    result.avg_time_ms = result.avg_time_ns / 1000000.0;
    
    return result;
}

void save_results_to_csv(const std::string& filename, 
                         const std::vector<BenchmarkResult>& results) {
    std::ofstream file(filename);
    
    if (!file.is_open()) {
        std::cerr << "Erro ao criar arquivo " << filename << std::endl;
        return;
    }
    
    file << "input_size,execution_time_ms\n";
    
    for (const auto& result : results) {
        file << result.size << "," << std::fixed << std::setprecision(6) 
             << result.avg_time_ms << "\n";
    }
    
    file.close();
    std::cout << "✓ Resultados salvos em " << filename << std::endl;
}

bool verify_correctness(const std::vector<BenchmarkResult>& sorting_results,
                        const std::vector<BenchmarkResult>& quickselect_results) {
    bool all_correct = true;
    int mismatches = 0;
    
    std::cout << "Verificando corretude dos algoritmos..." << std::endl;
    
    for (size_t i = 0; i < sorting_results.size(); i++) {
        const auto& sort_res = sorting_results[i];
        const auto& qs_res = quickselect_results[i];
        
        if (sort_res.medians.size() != qs_res.medians.size()) {
            std::cerr << "Erro: número diferente de amostras!" << std::endl;
            all_correct = false;
            continue;
        }
        
        for (size_t j = 0; j < sort_res.medians.size(); j++) {
            if (sort_res.medians[j] != qs_res.medians[j]) {
                std::cerr << "❌ ERRO: Tamanho " << sort_res.size 
                          << ", amostra " << j 
                          << " - Sort: " << sort_res.medians[j]
                          << ", QuickSelect: " << qs_res.medians[j] << std::endl;
                mismatches++;
                all_correct = false;
            }
        }
    }
    
    if (all_correct) {
        std::cout << "✓ Todos os resultados conferem! Algoritmos corretos." << std::endl;
    } else {
        std::cerr << "❌ " << mismatches << " diferenças encontradas!" << std::endl;
    }
    
    return all_correct;
}

void save_correctness_verification(const std::vector<BenchmarkResult>& sorting_results,
                                   const std::vector<BenchmarkResult>& quickselect_results) {
    std::ofstream file("verification_medians.csv");
    
    if (!file.is_open()) {
        std::cerr << "Erro ao criar arquivo de verificação" << std::endl;
        return;
    }
    
    file << "input_size,sample_num,median_sort,median_quickselect,match\n";
    
    for (size_t i = 0; i < sorting_results.size(); i++) {
        const auto& sort_res = sorting_results[i];
        const auto& qs_res = quickselect_results[i];
        
        for (size_t j = 0; j < sort_res.medians.size(); j++) {
            bool match = (sort_res.medians[j] == qs_res.medians[j]);
            file << sort_res.size << ","
                 << j << ","
                 << sort_res.medians[j] << ","
                 << qs_res.medians[j] << ","
                 << (match ? "OK" : "ERRO") << "\n";
        }
    }
    
    file.close();
    std::cout << "✓ Verificação salva em verification_medians.csv" << std::endl;
}

int main() {
    const int WARMUP_RUNS = 3;
    
    std::cout << "========================================" << std::endl;
    std::cout << "  BENCHMARK DE ALGORITMOS DE MEDIANA  " << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
    
    auto sizes = load_sizes("benchmark_data/metadata.csv");
    
    if (sizes.empty()) {
        std::cerr << "Erro: nenhum tamanho encontrado no metadata" << std::endl;
        return 1;
    }
    
    std::cout << "Tamanhos: " << sizes.size() << std::endl;
    std::cout << "Intervalo: " << sizes.front() << " a " << sizes.back() << std::endl;
    std::cout << "Aquecimento: " << WARMUP_RUNS << " rodadas por tamanho" << std::endl;
    std::cout << std::endl;
    
    std::vector<BenchmarkResult> sorting_results;
    std::vector<BenchmarkResult> quickselect_results;
    
    std::cout << "Executando benchmarks..." << std::endl;
    std::cout << std::string(60, '-') << std::endl;
    std::cout << std::setw(12) << "Tamanho" 
              << std::setw(18) << "Sort (ms)" 
              << std::setw(18) << "QuickSelect (ms)" 
              << std::setw(12) << "Speedup" << std::endl;
    std::cout << std::string(60, '-') << std::endl;
    
    for (size_t i = 0; i < sizes.size(); i++) {
        int size = sizes[i];
        std::string filename = get_filename_for_size(size);
        auto samples = load_samples(filename);
        
        if (samples.empty()) {
            continue;
        }
        
        auto sort_result = benchmark_sorting(size, samples, WARMUP_RUNS);
        auto qs_result = benchmark_quickselect(size, samples, WARMUP_RUNS);
        
        sorting_results.push_back(sort_result);
        quickselect_results.push_back(qs_result);
        
        double speedup = sort_result.avg_time_ms / qs_result.avg_time_ms;
        
        std::cout << std::setw(12) << size
                  << std::setw(18) << std::fixed << std::setprecision(3) << sort_result.avg_time_ms
                  << std::setw(18) << std::fixed << std::setprecision(3) << qs_result.avg_time_ms
                  << std::setw(11) << std::fixed << std::setprecision(2) << speedup << "x"
                  << std::endl;
    }
    
    std::cout << std::string(60, '-') << std::endl;
    std::cout << std::endl;
    
    std::cout << "Salvando resultados..." << std::endl;
    save_results_to_csv("results_sorting.csv", sorting_results);
    save_results_to_csv("results_quickselect.csv", quickselect_results);
    
    std::cout << std::endl;
    
    // Verificar corretude dos algoritmos
    verify_correctness(sorting_results, quickselect_results);
    save_correctness_verification(sorting_results, quickselect_results);
    
    std::cout << std::endl;
    std::cout << "✓ Benchmark concluído!" << std::endl;
    
    return 0;
}
