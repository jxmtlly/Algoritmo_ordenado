#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stddef.h> 

// --- ESTRUTURA E DEFINIÇÕES ---

// Estrutura para coletar métricas de desempenho
typedef struct {
    long long steps_cmp;  // Contador de Comparações (passos)
    long long steps_swap; // Contador de Trocas
} Metrics;

// Definições de constantes e tamanhos
#define RGM_SIZE 8
#define RGM_VALUE 46422111
#define REPETITIONS 5 

const size_t TEST_SIZES[] = {100, 1000, 10000};
const int NUM_TEST_SIZES = sizeof(TEST_SIZES) / sizeof(TEST_SIZES[0]);

typedef void (*SortFunction)(int *, size_t, Metrics *);
struct SortInfo {
    const char *name;
    SortFunction func;
};

// --- PROTÓTIPOS DAS FUNÇÕES ---
void reset_metrics(Metrics *m);
void swap(int *a, int *b, Metrics *m);
void copy_array(int *dest, const int *src, size_t n);
void generate_random_array(int *v, size_t n, int max_val);
void generate_reverse_array(int *v, size_t n);

void bubble_sort(int *v, size_t n, Metrics *m);
void insertion_sort(int *v, size_t n, Metrics *m);
void quick_sort(int *v, size_t n, Metrics *m); 
int partition_lomuto(int *v, int low, int high, Metrics *m);
void quick_sort_recursive(int *v, int low, int high, Metrics *m);

double run_sort(void (*fn)(int *, size_t, Metrics *), int *v, size_t n, Metrics *m);
void run_test_case(const char *case_name, int *data, size_t n, FILE *csv_file);


// --- IMPLEMENTAÇÃO DAS FUNÇÕES AUXILIARES ---

void reset_metrics(Metrics *m) {
    m->steps_cmp = 0;
    m->steps_swap = 0;
}

void swap(int *a, int *b, Metrics *m) {
    int temp = *a;
    *a = *b;
    *b = temp;
    m->steps_swap++; 
}

void copy_array(int *dest, const int *src, size_t n) {
    for (size_t i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

void generate_random_array(int *v, size_t n, int max_val) {
    for (size_t i = 0; i < n; i++) {
        v[i] = rand() % max_val;
    }
}

void generate_reverse_array(int *v, size_t n) {
    for (size_t i = 0; i < n; i++) {
        v[i] = (int)n - i;
    }
}

// --- IMPLEMENTAÇÃO DOS ALGORITMOS DE ORDENAÇÃO ---

void bubble_sort(int *v, size_t n, Metrics *m) {
    size_t i, j;
    int swapped; 
    for (i = 0; i < n - 1; i++) {
        swapped = 0;
        for (j = 0; j < n - i - 1; j++) {
            m->steps_cmp++; 
            if (v[j] > v[j + 1]) {
                swap(&v[j], &v[j + 1], m);
                swapped = 1;
            }
        }
        if (swapped == 0)
            break;
    }
}

void insertion_sort(int *v, size_t n, Metrics *m) {
    size_t i, j;
    int key;
    for (i = 1; i < n; i++) {
        key = v[i];
        j = i;
        
        while (j > 0) {
            m->steps_cmp++; 
            if (v[j - 1] > key) {
                v[j] = v[j - 1]; 
                j--;
            } else {
                break; 
            }
        }
        v[j] = key; 
    }
}

int partition_lomuto(int *v, int low, int high, Metrics *m) {
    int pivot = v[high]; 
    int i = (low - 1);   

    for (int j = low; j <= high - 1; j++) {
        m->steps_cmp++; 
        if (v[j] <= pivot) {
            i++;
            swap(&v[i], &v[j], m);
        }
    }
    swap(&v[i + 1], &v[high], m); 
    return (i + 1);
}

void quick_sort_recursive(int *v, int low, int high, Metrics *m) {
    if (low < high) {
        int pi = partition_lomuto(v, low, high, m);

        quick_sort_recursive(v, low, pi - 1, m);
        quick_sort_recursive(v, pi + 1, high, m);
    }
}

void quick_sort(int *v, size_t n, Metrics *m) {
    if (n > 0) {
        quick_sort_recursive(v, 0, (int)n - 1, m);
    }
}

// --- FUNÇÃO DE EXECUÇÃO E MEDIÇÃO DE TEMPO ---

double run_sort(void (*fn)(int *, size_t, Metrics *), int *v, size_t n, Metrics *m) {
    clock_t t0, t1;
    
    reset_metrics(m);
    
    t0 = clock();
    fn(v, n, m); 
    t1 = clock();
    
    // Retorna o tempo em milissegundos
    return 1000.0 * (t1 - t0) / CLOCKS_PER_SEC;
}

// --- ROTINA DE TESTE E CSV ---

const struct SortInfo SORTS[] = {
    {"bubble", bubble_sort},
    {"insertion", insertion_sort},
    {"quick", quick_sort}
};
const int NUM_SORTS = sizeof(SORTS) / sizeof(SORTS[0]);


void run_test_case(const char *case_name, int *data, size_t n, FILE *csv_file) {
    int *data_copy = (int *)malloc(n * sizeof(int));
    Metrics metrics;
    double time_ms;
    
    if (!data_copy) {
        fprintf(stderr, "Erro de alocação de memória!\n");
        return;
    }

    for (int i = 0; i < NUM_SORTS; i++) {
        for (int rep = 1; rep <= REPETITIONS; rep++) {
            copy_array(data_copy, data, n); 
            
            time_ms = run_sort(SORTS[i].func, data_copy, n, &metrics);
            
            // Imprime no arquivo CSV
            fprintf(csv_file, "%s,%zu,%s,%d,%.6f,%lld,%lld\n",
                    SORTS[i].name,      
                    n,                  
                    case_name,          
                    rep,                
                    time_ms,            
                    metrics.steps_cmp,  
                    metrics.steps_swap  
            );
        }
    }

    free(data_copy);
}

int main() {
    // 1. Inicialização
    srand(time(NULL));
    // CORREÇÃO: Remove "data/" para salvar o arquivo na raiz do ambiente online.
    FILE *csv_file = fopen("results.csv", "w");

    if (!csv_file) {
        fprintf(stderr, "ERRO: Não foi possível criar/abrir 'results.csv'. Verifique as permissões de arquivo.\n");
        return 1; 
    }

    // Cabeçalho do CSV
    fprintf(csv_file, "metodo,tamanho_N,caso,execucao,tempo_ms,comparacoes,trocas\n");

    // --- 2. Teste do RGM ---
    int rgm_original[RGM_SIZE] = {4, 6, 4, 2, 2, 1, 1, 1};
    printf("Executando teste RGM (N=%d)... ", RGM_SIZE);
    run_test_case("rgm", rgm_original, RGM_SIZE, csv_file);
    printf("Finalizado.\n");

    // --- 3. Teste com Amostras Maiores ---
    for (int i = 0; i < NUM_TEST_SIZES; i++) {
        size_t n = TEST_SIZES[i];
        int *data = (int *)malloc(n * sizeof(int));
        
        if (!data) continue;

        // Caso ALEATÓRIO
        generate_random_array(data, n, (int)n * 2); 
        printf("Executando teste Aleatório (N=%zu)... ", n);
        run_test_case("random", data, n, csv_file);
        printf("Finalizado.\n");

        // Caso REVERSO
        generate_reverse_array(data, n); 
        printf("Executando teste Reverso (N=%zu)... ", n);
        run_test_case("reverse", data, n, csv_file);
        printf("Finalizado.\n");
        
        free(data);
    }
    
    fclose(csv_file);
    // CORREÇÃO: Remove "data/" da mensagem final.
    printf("\nTestes concluídos. Resultados salvos em 'results.csv'.\n");

    return 0;
}
