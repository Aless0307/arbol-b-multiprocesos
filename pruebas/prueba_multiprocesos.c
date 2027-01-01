#define main programa_multiprocesos
#include "../multiprocesos.c"
#undef main
#include <assert.h>

static void agregar(struct cola *cola, int id, int tiempo)
{
    struct nodo *nodo = malloc(sizeof(struct nodo));
    nodo->id = id;
    nodo->tiempo_restante = tiempo;
    encolar(cola, nodo);
}

int main(void)
{
    struct cola cola;

    // Nueve procesos caben a la vez: el total es la duración del más largo
    inicializar(&cola);
    for (int i = 1; i <= 9; i++)
        agregar(&cola, i, i);
    assert(simular(&cola) == 9 && cola.frente == NULL);

    // El décimo espera a que se libere un lugar
    for (int i = 1; i <= 10; i++)
        agregar(&cola, i, 5);
    assert(simular(&cola) == 10);

    assert(simular(&cola) == 0);

    srand(3);
    int total = crear_procesos(&cola, 200);
    int tiempo = simular(&cola);
    assert(tiempo < total && tiempo >= total / (NUCLEOS * PROCESOS_POR_NUCLEO));

    return 0;
}
