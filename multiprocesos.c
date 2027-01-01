#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUCLEOS 3
#define PROCESOS_POR_NUCLEO 3
#define TIEMPO_MAXIMO 20

struct nodo {
    int id;
    int tiempo_restante;
    struct nodo *siguiente;
};

struct cola {
    struct nodo *frente;
    struct nodo *final;
    int cantidad;
};

// Operaciones de la cola
void inicializar(struct cola *cola);
void encolar(struct cola *cola, struct nodo *nodo);
struct nodo *desencolar(struct cola *cola);
void liberar(struct cola *cola);

// Simulación
int crear_procesos(struct cola *distribuidor, int procesos);
int asignar_procesos(struct cola *distribuidor, struct cola nucleos[]);
int ejecutar_segundo(struct cola *nucleo, int numero, int segundo);
int simular(struct cola *distribuidor);
void imprimir_procesos(const struct cola *distribuidor);
void imprimir_nucleos(const struct cola nucleos[]);

// Uso: ./multiprocesos [procesos] [semilla]
int main(int argc, char *argv[])
{
    int procesos = 0;

    if (argc > 1) {
        procesos = atoi(argv[1]);
    } else {
        printf("Total de procesos: ");
        if (scanf("%d", &procesos) != 1)
            procesos = 0;
    }
    if (procesos < 1) {
        fprintf(stderr, "La cantidad de procesos debe ser un número mayor que cero\n");
        return 1;
    }
    // Con la misma semilla se repiten los mismos tiempos
    srand(argc > 2 ? (unsigned)atoi(argv[2]) : (unsigned)time(NULL));

    struct cola distribuidor;
    inicializar(&distribuidor);
    int tiempo_secuencial = crear_procesos(&distribuidor, procesos);
    imprimir_procesos(&distribuidor);

    int tiempo = simular(&distribuidor);
    printf("\nTiempo de ejecución: %d segundos\n", tiempo);
    printf("Tiempo con un proceso a la vez: %d segundos\n", tiempo_secuencial);

    liberar(&distribuidor);
    return 0;
}

void inicializar(struct cola *cola)
{
    cola->frente = NULL;
    cola->final = NULL;
    cola->cantidad = 0;
}

void encolar(struct cola *cola, struct nodo *nodo)
{
    nodo->siguiente = NULL;
    if (cola->frente == NULL)
        cola->frente = nodo;
    else
        cola->final->siguiente = nodo;
    cola->final = nodo;
    cola->cantidad++;
}

struct nodo *desencolar(struct cola *cola)
{
    struct nodo *nodo = cola->frente;
    if (nodo == NULL)
        return NULL;

    cola->frente = nodo->siguiente;
    if (cola->frente == NULL)
        cola->final = NULL;
    cola->cantidad--;
    return nodo;
}

void liberar(struct cola *cola)
{
    struct nodo *nodo;
    while ((nodo = desencolar(cola)) != NULL)
        free(nodo);
}

// Crea los procesos con una duración aleatoria y devuelve la suma de las duraciones
int crear_procesos(struct cola *distribuidor, int procesos)
{
    int total = 0;
    for (int id = 1; id <= procesos; id++) {
        struct nodo *nuevo = malloc(sizeof(struct nodo));
        if (nuevo == NULL) {
            fprintf(stderr, "No hay memoria para más procesos\n");
            break;
        }
        nuevo->id = id;
        nuevo->tiempo_restante = rand() % TIEMPO_MAXIMO + 1;
        total += nuevo->tiempo_restante;
        encolar(distribuidor, nuevo);
    }
    return total;
}

// Entrega los procesos en espera al núcleo con menos carga, mientras haya espacio
int asignar_procesos(struct cola *distribuidor, struct cola nucleos[])
{
    int asignados = 0;
    while (distribuidor->frente != NULL) {
        int destino = 0;
        for (int i = 1; i < NUCLEOS; i++) {
            if (nucleos[i].cantidad < nucleos[destino].cantidad)
                destino = i;
        }
        if (nucleos[destino].cantidad == PROCESOS_POR_NUCLEO)
            break;
        encolar(&nucleos[destino], desencolar(distribuidor));
        asignados++;
    }
    return asignados;
}

// Descuenta un segundo a cada proceso del núcleo y retira los que terminan
int ejecutar_segundo(struct cola *nucleo, int numero, int segundo)
{
    int terminados = 0;
    int pendientes = nucleo->cantidad;
    for (int i = 0; i < pendientes; i++) {
        struct nodo *proceso = desencolar(nucleo);
        proceso->tiempo_restante--;
        if (proceso->tiempo_restante > 0) {
            encolar(nucleo, proceso);
        } else {
            printf("[%3d s] Núcleo %d: proceso %d terminado\n", segundo, numero, proceso->id);
            free(proceso);
            terminados++;
        }
    }
    return terminados;
}

// Ejecuta todos los procesos y devuelve los segundos transcurridos
int simular(struct cola *distribuidor)
{
    struct cola nucleos[NUCLEOS];
    for (int i = 0; i < NUCLEOS; i++)
        inicializar(&nucleos[i]);

    int segundo = 0;
    int activos = asignar_procesos(distribuidor, nucleos);
    imprimir_nucleos(nucleos);

    while (activos > 0) {
        segundo++;
        for (int i = 0; i < NUCLEOS; i++)
            activos -= ejecutar_segundo(&nucleos[i], i + 1, segundo);
        activos += asignar_procesos(distribuidor, nucleos);
    }
    return segundo;
}

void imprimir_procesos(const struct cola *distribuidor)
{
    for (const struct nodo *nodo = distribuidor->frente; nodo != NULL; nodo = nodo->siguiente)
        printf("Proceso %d: %d segundos\n", nodo->id, nodo->tiempo_restante);
}

void imprimir_nucleos(const struct cola nucleos[])
{
    printf("\nAsignación inicial\n");
    for (int i = 0; i < NUCLEOS; i++) {
        printf("Núcleo %d:", i + 1);
        for (const struct nodo *nodo = nucleos[i].frente; nodo != NULL; nodo = nodo->siguiente)
            printf(" %d", nodo->id);
        printf("\n");
    }
    printf("\n");
}
