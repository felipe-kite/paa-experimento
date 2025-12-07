# =============================================================================
# Makefile - Benchmark de Algoritmos de Mediana
# =============================================================================
#
# Uso rápido:
#   make generate_data    # Gera dados de teste (executar primeiro)
#   make                  # Compila o programa
#   make run              # Executa o benchmark
#   make plot             # Gera gráficos dos resultados
#   make clean            # Remove binários
#   make clean_all        # Remove tudo (binários, dados, resultados)
#
# =============================================================================

CXX = g++
CXXFLAGS = -std=c++11 -O2 -Wall -Wextra
TARGET = benchmark

.PHONY: all clean run generate_data plot clean_all help

# -----------------------------------------------------------------------------
# Alvos de Compilação
# -----------------------------------------------------------------------------

all: $(TARGET)

# Compila o programa de benchmark
$(TARGET): benchmark.cpp median_algorithms.h
	$(CXX) $(CXXFLAGS) -o $(TARGET) benchmark.cpp
	@echo "✓ Programa compilado com sucesso"

# -----------------------------------------------------------------------------
# Geração de Dados
# -----------------------------------------------------------------------------

# Gera os dados de teste usando Python
# Cria: benchmark_data/ com 50 tamanhos e 10 amostras cada
generate_data:
	@echo "Gerando dados de teste..."
	python3 generate_data.py

# -----------------------------------------------------------------------------
# Execução
# -----------------------------------------------------------------------------

# Executa o benchmark (requer dados já gerados)
run: $(TARGET)
	@if [ ! -d "benchmark_data" ]; then \
		echo "Erro: benchmark_data não encontrado."; \
		echo "Execute 'make generate_data' primeiro."; \
		exit 1; \
	fi
	@echo "Executando benchmark..."
	./$(TARGET)

# -----------------------------------------------------------------------------
# Visualização
# -----------------------------------------------------------------------------

# Gera gráficos dos resultados (requer pandas e matplotlib)
plot:
	@if [ ! -f "results_sorting.csv" ]; then \
		echo "Erro: resultados não encontrados."; \
		echo "Execute 'make run' primeiro."; \
		exit 1; \
	fi
	@echo "Gerando gráficos..."
	python3 plot_results.py

# -----------------------------------------------------------------------------
# Limpeza
# -----------------------------------------------------------------------------

# Remove apenas os binários compilados
clean:
	rm -f $(TARGET)
	@echo "✓ Binários removidos"

# Remove tudo: binários, dados gerados e resultados
clean_all: clean
	rm -rf benchmark_data
	rm -f results_*.csv
	rm -f verification_*.csv
	rm -f benchmark_*.png
	@echo "✓ Projeto limpo completamente"

# -----------------------------------------------------------------------------
# Ajuda
# -----------------------------------------------------------------------------

help:
	@echo "=========================================="
	@echo "  Benchmark de Algoritmos de Mediana"
	@echo "=========================================="
	@echo ""
	@echo "Fluxo de trabalho completo:"
	@echo "  1. pip install -r requirements.txt  # Instala dependências"
	@echo "  2. make generate_data    # Gera dados de teste"
	@echo "  3. make                  # Compila o programa"
	@echo "  4. make run              # Executa benchmark"
	@echo "  5. make plot             # Gera gráficos"
	@echo ""
	@echo "Comandos disponíveis:"
	@echo "  make                     # Compila o programa"
	@echo "  make generate_data       # Gera dados de teste (Python)"
	@echo "  make run                 # Executa o benchmark"
	@echo "  make plot                # Gera gráficos (requer pandas/matplotlib)"
	@echo "  make clean               # Remove binários"
	@echo "  make clean_all           # Remove binários, dados e resultados"
	@echo "  make help                # Mostra esta ajuda"
	@echo ""
	@echo "Requisitos:"
	@echo "  - g++ com suporte a C++11"
	@echo "  - Python 3.6+"
	@echo "  - Dependências Python: pip install -r requirements.txt"
	@echo "    (numpy, pandas, matplotlib)"
	@echo ""
