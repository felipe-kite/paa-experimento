# Benchmark de Algoritmos para Encontrar a Mediana

Análise comparativa de dois algoritmos para encontrar a mediana em conjuntos de dados de salários.

## Algoritmos Implementados

### 5.1) Mediana por Ordenação - O(n log n)
- Ordena o array completo usando `std::sort`
- Acessa o elemento do meio diretamente
- Simples e confiável, mas mais lento para grandes volumes de dados

### 5.2) QuickSelect - O(n) Médio
- Usa particionamento semelhante ao QuickSort
- Recursivamente reduz a busca até o elemento mediano
- Processa apenas as partições necessárias
- Mais rápido em média, especialmente para grandes conjuntos

## Estrutura do Projeto

```
CPP/
├── median_algorithms.h        # Implementação dos algoritmos
├── benchmark.cpp              # Programa de benchmark
├── Makefile                   # Automação de build
│
├── generate_data.py           # Gerador de dados
├── plot_results.py            # Visualização dos resultados
├── requirements.txt           # Dependências Python
│
└── README.md                  # Este arquivo
```

## Como Usar

### 1. Instalar Dependências Python

```bash
pip install -r requirements.txt
```

### 2. Gerar Dados de Teste

```bash
make generate_data
```

Isso cria:
- 50 tamanhos de entrada (espaçamento geométrico de 1.000 a 1.000.000)
- 10 amostras por tamanho
- Valores de salário: 1.000 a 50.000 (distribuição exponencial)

### 3. Compilar o Benchmark

```bash
make
```

### 4. Executar o Benchmark

```bash
make run
```

### 5. Visualizar os Resultados

```bash
make plot
```

## Saída do Programa

O programa gera:
- **`results_sorting.csv`** - Tempos de execução da ordenação
- **`results_quickselect.csv`** - Tempos de execução do QuickSelect
- **`verification_medians.csv`** - Verificação de corretude (medianas calculadas)

### Arquivos de Tempo

```csv
input_size,execution_time_ms
1000,0.021333
1151,0.016121
...
```

### Arquivo de Verificação

```csv
input_size,sample_num,median_sort,median_quickselect,match
1000,0,2467,2467,OK
1000,1,2891,2891,OK
...
```

O programa **verifica automaticamente** se ambos os algoritmos calculam a mesma mediana para cada amostra, garantindo a corretude da implementação.

## Exemplo de Saída

```
========================================
  BENCHMARK DE ALGORITMOS DE MEDIANA  
========================================

Tamanhos: 50
Intervalo: 1000 a 1000000
Aquecimento: 3 rodadas por tamanho

Executando benchmarks...
------------------------------------------------------------
    Tamanho          Sort (ms)   QuickSelect (ms)     Speedup
------------------------------------------------------------
        1000              0.021              0.010        2.10x
       10985              0.163              0.074        2.20x
      104811              1.623              0.710        2.29x
     1000000             12.266              6.133        2.00x
------------------------------------------------------------

Salvando resultados...
✓ Resultados salvos em results_sorting.csv
✓ Resultados salvos em results_quickselect.csv

Verificando corretude dos algoritmos...
✓ Todos os resultados conferem! Algoritmos corretos.
✓ Verificação salva em verification_medians.csv

✓ Benchmark concluído!
```

## Detalhes dos Algoritmos

### Mediana por Ordenação

```cpp
int median_by_sorting(std::vector<int>& data) {
    std::sort(data.begin(), data.end());
    return data[data.size() / 2];
}
```

**Complexidade:** O(n log n)  
**Espaço:** O(1) - ordenação in-place  
**Vantagens:** Simples, determinístico  
**Desvantagens:** Mais lento para grandes conjuntos  

### QuickSelect

```cpp
int median_by_quickselect(std::vector<int>& data) {
    size_t n = data.size();
    int k = n / 2;
    return quickselect(data, 0, n - 1, k);
}
```

**Complexidade:** O(n) médio, O(n²) pior caso  
**Espaço:** O(log n) - pilha de recursão  
**Vantagens:** Muito mais rápido em média  
**Desvantagens:** Pior caso pode ser lento (mitigado com pivô aleatório)  

## Verificação de Corretude

O benchmark **valida automaticamente** que ambos os algoritmos produzem resultados idênticos:

- Salva a mediana calculada por cada algoritmo
- Compara os resultados amostra por amostra
- Reporta qualquer diferença encontrada
- Gera arquivo `verification_medians.csv` com todas as medianas

Se houver alguma diferença, o programa exibe:
```
❌ ERRO: Tamanho 1000, amostra 5 - Sort: 2467, QuickSelect: 2468
```

Se tudo estiver correto:
```
✓ Todos os resultados conferem! Algoritmos corretos.
```

## Warm-up

O benchmark implementa **aquecimento** antes das medições para garantir precisão:

- 3 iterações de aquecimento por tamanho
- Aquece os caches da CPU (L1, L2, L3)
- Permite estabilização da frequência da CPU
- Treina os predictores de branch
- Garante resultados mais estáveis e precisos

## Comandos do Makefile

```bash
make              # Compila o programa
make generate_data # Gera dados de teste
make run          # Executa o benchmark
make plot         # Gera gráficos
make clean        # Remove binários
make clean_all    # Remove tudo (binários, dados, resultados)
```

## Formato dos Dados

**Entrada:** Arquivos CSV com dados de salário
- Cada linha = uma amostra
- Cada valor = salário entre R$ 1.000 e R$ 50.000
- Distribuição exponencial (mais salários baixos, realista)

**Saída:** Arquivos CSV com resultados do benchmark
- Coluna 1: Tamanho da entrada
- Coluna 2: Tempo médio de execução em milissegundos

## Análise dos Resultados

Você pode plotar os resultados usando Python:

```python
import pandas as pd
import matplotlib.pyplot as plt

sort_df = pd.read_csv('results_sorting.csv')
qs_df = pd.read_csv('results_quickselect.csv')

plt.plot(sort_df['input_size'], sort_df['execution_time_ms'], label='Ordenação')
plt.plot(qs_df['input_size'], qs_df['execution_time_ms'], label='QuickSelect')
plt.xlabel('Tamanho da Entrada')
plt.ylabel('Tempo (ms)')
plt.legend()
plt.show()
```

## Resultados Esperados

Para grandes tamanhos de entrada (n > 100.000):
- **QuickSelect deve ser ~2x mais rápido** que ordenação
- Tempo de ordenação cresce como O(n log n)
- Tempo de QuickSelect cresce aproximadamente linear O(n)

## Requisitos

**Compilador C++:**
- GCC 4.8+ ou Clang 3.4+ (suporte a C++11)

**Python (para geração de dados e gráficos):**
- Python 3.6+
- NumPy (para geração de dados)
- pandas e matplotlib (para gráficos)

Instale as dependências:
```bash
pip install -r requirements.txt
```

## Observações

- Ambos os algoritmos modificam o array de entrada
- O benchmark faz uma cópia de cada amostra antes de processar
- Seleção de pivô aleatório reduz probabilidade do pior caso
- Timing usa `std::chrono::high_resolution_clock` para precisão de nanossegundos
- Cada tamanho é testado com 10 amostras diferentes para confiabilidade estatística
- Rodadas de aquecimento são executadas antes da medição para estabilização de cache/CPU

## Compilação Manual

```bash
# Compilar
g++ -std=c++11 -O2 -o benchmark benchmark.cpp

# Executar
./benchmark
```

## Limpeza

```bash
# Remover apenas binários
make clean

# Remover tudo (binários, dados, resultados)
make clean_all
```
