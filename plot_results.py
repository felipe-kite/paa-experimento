#!/usr/bin/env python3
"""
Gera gráficos comparativos dos resultados do benchmark
"""

import pandas as pd
import matplotlib.pyplot as plt
import sys
import os

def load_results():
    sort_df = pd.read_csv('results_sorting.csv')
    qs_df = pd.read_csv('results_quickselect.csv')
    return sort_df, qs_df

def plot_comparison(sort_df, qs_df):
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(16, 6))
    
    # Gráfico 1: Escala Linear
    ax1.plot(sort_df['input_size'], sort_df['execution_time_ms'], 
             label='Ordenação O(n log n)', marker='o', linewidth=2, markersize=6)
    ax1.plot(qs_df['input_size'], qs_df['execution_time_ms'], 
             label='QuickSelect O(n)', marker='s', linewidth=2, markersize=6)
    
    ax1.set_xlabel('Tamanho da Entrada', fontsize=12)
    ax1.set_ylabel('Tempo de Execução (ms)', fontsize=12)
    ax1.set_title('Escala Linear', fontsize=13, fontweight='bold')
    ax1.legend(fontsize=11)
    ax1.grid(True, alpha=0.3)
    
    # Gráfico 2: Escala Log-Log
    ax2.plot(sort_df['input_size'], sort_df['execution_time_ms'], 
             label='Ordenação O(n log n)', marker='o', linewidth=2, markersize=6)
    ax2.plot(qs_df['input_size'], qs_df['execution_time_ms'], 
             label='QuickSelect O(n)', marker='s', linewidth=2, markersize=6)
    
    ax2.set_xlabel('Tamanho da Entrada', fontsize=12)
    ax2.set_ylabel('Tempo de Execução (ms)', fontsize=12)
    ax2.set_title('Escala Logarítmica (log-log)', fontsize=13, fontweight='bold')
    ax2.legend(fontsize=11)
    ax2.grid(True, alpha=0.3)
    ax2.set_xscale('log')
    ax2.set_yscale('log')
    
    plt.tight_layout()
    plt.savefig('benchmark_comparison.png', dpi=300, bbox_inches='tight')
    print("✓ Salvo: benchmark_comparison.png")

def plot_speedup(sort_df, qs_df):
    plt.figure(figsize=(12, 6))
    
    speedup = sort_df['execution_time_ms'] / qs_df['execution_time_ms']
    
    plt.plot(sort_df['input_size'], speedup, 
             marker='o', linewidth=2, markersize=6, color='green')
    plt.axhline(y=1.0, color='red', linestyle='--', linewidth=1, alpha=0.7)
    
    plt.xlabel('Tamanho da Entrada', fontsize=12)
    plt.ylabel('Fator de Aceleração', fontsize=12)
    plt.title('Aceleração do QuickSelect', fontsize=14, fontweight='bold')
    plt.grid(True, alpha=0.3)
    plt.xscale('log')
    
    avg_speedup = speedup.mean()
    plt.text(0.02, 0.98, f'Aceleração média: {avg_speedup:.2f}x', 
             transform=plt.gca().transAxes, fontsize=11,
             verticalalignment='top', bbox=dict(boxstyle='round', facecolor='wheat', alpha=0.8))
    
    plt.tight_layout()
    plt.savefig('benchmark_speedup.png', dpi=300, bbox_inches='tight')
    print("✓ Salvo: benchmark_speedup.png")

def print_statistics(sort_df, qs_df):
    speedup = sort_df['execution_time_ms'] / qs_df['execution_time_ms']
    
    print("\n" + "="*60)
    print("ESTATÍSTICAS DO BENCHMARK")
    print("="*60)
    print(f"\nTamanhos testados: {len(sort_df)}")
    print(f"Intervalo: {sort_df['input_size'].min():,} a {sort_df['input_size'].max():,}")
    
    print(f"\nOrdenação:")
    print(f"  Tempo mínimo: {sort_df['execution_time_ms'].min():.3f} ms")
    print(f"  Tempo máximo: {sort_df['execution_time_ms'].max():.3f} ms")
    print(f"  Tempo médio:  {sort_df['execution_time_ms'].mean():.3f} ms")
    
    print(f"\nQuickSelect:")
    print(f"  Tempo mínimo: {qs_df['execution_time_ms'].min():.3f} ms")
    print(f"  Tempo máximo: {qs_df['execution_time_ms'].max():.3f} ms")
    print(f"  Tempo médio:  {qs_df['execution_time_ms'].mean():.3f} ms")
    
    print(f"\nAceleração:")
    print(f"  Mínima:  {speedup.min():.2f}x")
    print(f"  Máxima:  {speedup.max():.2f}x")
    print(f"  Média:   {speedup.mean():.2f}x")
    print(f"  Mediana: {speedup.median():.2f}x")
    print("\n" + "="*60 + "\n")

def main():
    if not os.path.exists('results_sorting.csv') or not os.path.exists('results_quickselect.csv'):
        print("Erro: arquivos de resultado não encontrados")
        print("Execute o benchmark primeiro: ./benchmark")
        return 1
    
    print("Carregando resultados...")
    sort_df, qs_df = load_results()
    
    print_statistics(sort_df, qs_df)
    
    print("Gerando gráficos...")
    plot_comparison(sort_df, qs_df)
    plot_speedup(sort_df, qs_df)
    
    print("\n✓ Gráficos gerados!")
    
    try:
        plt.show()
    except:
        pass
    
    return 0

if __name__ == "__main__":
    sys.exit(main())
