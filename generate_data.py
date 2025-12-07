#!/usr/bin/env python3
"""
Gerador de dados para testes de algoritmos de mediana
- 50 tamanhos de 1.000 a 1.000.000 (espaçamento geométrico)
- 10 amostras por tamanho
- Valores de salário: 1.000 a 50.000 (distribuição exponencial)
"""

import csv
import numpy as np
import random
from pathlib import Path

def generate_geometrically_spaced_sizes(min_size=1000, max_size=1000000, num_sizes=50):
    sizes = np.geomspace(min_size, max_size, num_sizes)
    return sorted(set(int(size) for size in sizes))

def generate_random_integers(size, min_value=1000, max_value=50000, scale=0.0001):
    salaries = []
    value_range = max_value - min_value
    
    for _ in range(size):
        exp_value = np.random.exponential(scale=scale)
        normalized = min(exp_value / (scale * 10), 1.0)
        salary = int(min_value + normalized * value_range)
        salaries.append(salary)
    
    return salaries

def generate_dataset(output_dir="benchmark_data", min_size=1000, max_size=1000000,
                    num_sizes=50, samples_per_size=10, seed=42):
    random.seed(seed)
    np.random.seed(seed)
    
    output_path = Path(output_dir)
    output_path.mkdir(exist_ok=True)
    
    sizes = generate_geometrically_spaced_sizes(min_size, max_size, num_sizes)
    
    print(f"Gerando dados para {len(sizes)} tamanhos...")
    print(f"Intervalo: {sizes[0]} a {sizes[-1]}")
    print(f"Amostras por tamanho: {samples_per_size}\n")
    
    # Salvar metadata
    metadata_file = output_path / "metadata.csv"
    with open(metadata_file, "w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow(["num_sizes", len(sizes)])
        writer.writerow(["samples_per_size", samples_per_size])
        writer.writerow(["min_size", sizes[0]])
        writer.writerow(["max_size", sizes[-1]])
        writer.writerow(["seed", seed])
        writer.writerow(["value_range_min", 1000])
        writer.writerow(["value_range_max", 50000])
        writer.writerow(["distribution", "exponential (skewed toward minimum)"])
        writer.writerow([])
        writer.writerow(["sizes"])
        for size in sizes:
            writer.writerow([size])
    print(f"✓ metadata.csv salvo")
    
    # Gerar dados
    for size in sizes:
        size_filename = f"size_{size:08d}.csv"
        size_filepath = output_path / size_filename
        
        with open(size_filepath, "w", newline="") as f:
            writer = csv.writer(f)
            for sample_idx in range(samples_per_size):
                data = generate_random_integers(size)
                writer.writerow(data)
        
        print(f"✓ {samples_per_size} amostras para tamanho {size:,}")
    
    print(f"\n✓ Geração completa!")
    print(f"✓ Total: {len(sizes)} arquivos + metadata")

if __name__ == "__main__":
    generate_dataset()

