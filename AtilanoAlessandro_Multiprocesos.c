#include <stdio.h>
#include <stdlib.h>
#define tamanio_cola 3

struct nodo{
    int dato;
    int tiempo_de_ejecucion;
    struct nodo* siguiente;
};

struct cola{
    struct nodo* frente;
    struct nodo* final;
    struct cola* siguiente_cola;
};

// Mis funciones básicas
int insercion(struct cola *primera, int dato);
int inicializar(struct cola *primera, struct cola *siguiente_cola);
int liberar(struct cola *cola, struct nodo *nodo);
int eliminar_con_dato(struct cola *cola, struct nodo *nodo, int dato);
struct nodo *busqueda(struct cola *cola, struct nodo *nodo, int dato);

// Funciones especiales para mi programa
void solicitar_procesos(int *procesos);
int crear_procesos(struct cola *distribuidor, int procesos, int control_procesos);
int ordenar(struct cola *distribuidor, struct cola *en_cuestion, int contador_de_nodos[], int iterador);
int multitasking(struct cola *distribuidor, struct cola *nucleo1, struct cola *nucleo2, struct cola *nucleo3, int contador_de_nodos[]);
int proceso_terminado(struct cola *nucleo1, int conador_de_nodos[], int iterador);
int imprimir_procesos(struct cola *distribuidor);

int main()
{   
    int contador_nodos[3] = {0}, i = 0;  // Almacenará cuántos nodos tiene cada cola
    int procesos, control_procesos = 1; // El usuario elegirá la cantidad de procesos que se ejecutarán en total antes de finalizar el programa

    // Creación de los procesadores y el que les asignará tareas
    struct cola distribuidor;
    struct cola nucleo1;
    struct cola nucleo2;
    struct cola nucleo3;

    // Inicializo el frente y el final de cada cola en NULL y conecto las colas entre ellas, esto servirá para cuando busque que cola tiene espacio disponible para asignar un nodo
    inicializar(&distribuidor, &nucleo1);
    inicializar(&nucleo1, &nucleo2);
    inicializar(&nucleo2, &nucleo3);
    inicializar(&nucleo3, NULL);

    solicitar_procesos(&procesos);  // Solicito al usuario la cantidad de procesos total para finalizar el programa
    crear_procesos(&distribuidor, procesos, control_procesos);  //Creo la cantidad de procesos en la cola "distribuidor"
    imprimir_procesos(&distribuidor);   //Imprimo 1 vez los procesos con su ID y el tiempo de cada uno
    //A continuacion aparece la magia, ordeno los procesos en cada cola "nucleo", les descuento tiempo y conforme vayan terminando
    // imprimo "Proceso %d terminado", luego llamo a la funcion ordenar para ocupar el espacio vacio si aún hay procesos por asignar
    // y así sucesivamente hasta que terminan todos los procesos
    multitasking(&distribuidor, &nucleo1, &nucleo2, &nucleo3, contador_nodos);

    // Libero las 3 colas
    liberar(&distribuidor, (&distribuidor)->frente);
    liberar(&nucleo1, (&nucleo1)->frente);
    liberar(&nucleo2, (&nucleo2)->frente);
    liberar(&nucleo3, (&nucleo3)->frente);
    return 0;
}

int inicializar(struct cola* primera, struct cola* siguiente_cola)   // Inicializo el frente y el final en NULL
{
    primera->frente = NULL;
    primera->final = NULL;
    primera->siguiente_cola = siguiente_cola;
    return 1;
}

int insercion(struct cola* primera, int dato)   // Insertar datos en la cola
{
    struct nodo* nuevo = (struct nodo*)malloc(sizeof(struct nodo));
    if(!nuevo)
        return 0;

    nuevo->dato = dato;
    nuevo->siguiente = NULL; // Establecer el siguiente del nuevo nodo como NULL

    if(dato != 0)
        nuevo->tiempo_de_ejecucion = rand() % 20;

    if(primera->frente == NULL) { // Si la cola está vacía
        primera->frente = nuevo;
        primera->final = nuevo;
    } else {
        primera->final->siguiente = nuevo; // El siguiente del final actual apunta al nuevo nodo
        primera->final = nuevo; // El nuevo nodo se convierte en el nuevo final de la cola
    }

    return 1;
}

int liberar(struct cola* cola, struct nodo* nodo)   // Libero todos los elementos de la cola
{
    if(!nodo)
        return 0;

    struct nodo* next = nodo->siguiente;
    if(next == cola->frente)
    {
        free(nodo);
        return 0;
    }

    free(nodo);
    return liberar(cola, next);
}

int eliminar_con_dato(struct cola* cola, struct nodo* nodo, int dato)
{
    if(!nodo)
        return 0;

    if((nodo->siguiente == cola->frente) && (nodo->dato != dato))   //si no se encuentra el dato se termina la recursión
        return 0;

    if(nodo->dato == dato && nodo->siguiente == nodo)  //Si el nodo a eliminar es el primero de la cola y no hay siguiente
    {
        free(nodo);
        return 1;
    }

    if(nodo->dato == dato) {    //Si el nodo a eliminar es el primero de la cola y existe un nodo siguiente
        struct nodo* temporal = nodo->siguiente;
        free(nodo);
        cola->frente = temporal;
        cola->final->siguiente = temporal;
        return 1;
    }

    if(nodo->siguiente->dato == dato) {     //Si el nodo a eliminar es el siguiente
        struct nodo* temporal = nodo->siguiente;
        nodo->siguiente = temporal->siguiente;
        if(temporal == cola->final)     //Si el nodo a eliminar es el final de la cola
            cola->final = nodo;
        free(temporal);
        return 1;
    }

    return eliminar_con_dato(cola, nodo->siguiente, dato);
}

struct nodo* busqueda(struct cola* cola, struct nodo* nodo, int dato)   // Buscar y retornar la dirección de memoria de el nodo que contenga un dato
{
    if(!nodo)
        return NULL;

    if((nodo->siguiente == cola->frente) && (nodo->dato != dato))
        return NULL;

    if(nodo->dato == dato)
        return nodo;

    return busqueda(cola, nodo->siguiente, dato);
}

void solicitar_procesos(int *procesos)
{
    printf("Total de procesos: ");
    scanf(" %d", procesos);
}

int crear_procesos(struct cola *distribuidor, int procesos, int proceso_actual)
{
    if (proceso_actual > procesos) {
        // Una vez que se hayan creado todos los procesos solicitados por el usuario, 
        // crear un proceso adicional con valores 0
        insercion(distribuidor, 0);
        return 1;
    }
    //Crea la cantidad de procesos ingresada por el usuario en la cola distribuidor
    insercion(distribuidor, proceso_actual);
    return crear_procesos(distribuidor, procesos, proceso_actual + 1);
}

int ordenar(struct cola *distribuidor, struct cola *en_cuestion, int contador_de_nodos[], int iterador)
{
    // Si la cola distribuidor está vacía, es decir, todos los nodos han sido eliminados
    if (distribuidor->frente == NULL) {
        while (en_cuestion != NULL) {
            while (contador_de_nodos[iterador] < tamanio_cola) {  //Esto se ejecutará si ya no hay mas nodos en la cola distribuidor pero no quiero dejar vacías las colas, por ende insertaré 0 para representar NULL o que ese proceso no existe
                insercion(en_cuestion, 0); // Insertar nodos con valor 0
                contador_de_nodos[iterador]++; // Incrementar el contador de nodos de la cola
            }
            en_cuestion = en_cuestion->siguiente_cola; // Pasar a la siguiente cola
            iterador++; // Incrementar el iterador
        }
        return 0; // Salir de la función ya que no hay más nodos que ordenar
    }

    // Si la cola actual ya tiene el número deseado de nodos, pasar al siguiente núcleo si está disponible
    if (contador_de_nodos[iterador] == tamanio_cola) {
        if (en_cuestion->siguiente_cola != NULL) {
            return ordenar(distribuidor, en_cuestion->siguiente_cola, contador_de_nodos, iterador + 1);
        } else {
            return 0;
        }
    }

    // Crear un nuevo nodo y asignarle el valor del nodo del distribuidor
    struct nodo *nuevo = (struct nodo *)malloc(sizeof(struct nodo));
    if (!nuevo) {
        return -1;
    }

    if (distribuidor->frente->dato != 0) {  //Asigno los valores de los nodo de la cola distribuidor a los nodos en los nucleos
        nuevo->dato = distribuidor->frente->dato;
        nuevo->tiempo_de_ejecucion = distribuidor->frente->tiempo_de_ejecucion;
    } else {
        nuevo->dato = 0;
        nuevo->tiempo_de_ejecucion = 1000;
    }

    // Insertar el nuevo nodo en la cola del núcleo
    if (en_cuestion->frente == NULL) {
        nuevo->siguiente = nuevo;
        en_cuestion->frente = nuevo;
        en_cuestion->final = nuevo;
    } else {
        nuevo->siguiente = en_cuestion->frente;
        en_cuestion->final->siguiente = nuevo;
        en_cuestion->final = nuevo;
    }

    // Eliminar el nodo del distribuidor
    if (distribuidor->frente->dato != 0) {
        eliminar_con_dato(distribuidor, distribuidor->frente, nuevo->dato);
    }

    contador_de_nodos[iterador]++; // Incremento el contador de nodos en el núcleo actual

    printf("Nodo %d insertado en la cola Nucleo%d\n", nuevo->dato, iterador + 1);

    return ordenar(distribuidor, en_cuestion, contador_de_nodos, iterador); // Llamo recursivamente a ordenar() para seguir insertando nodos
}

int imprimir_procesos(struct cola *distribuidor)
{
    struct nodo *auxiliar = distribuidor->frente;

    while (auxiliar != NULL && auxiliar->dato != 0) {
        printf("\nProceso %d Tiempo: %d", auxiliar->dato, auxiliar->tiempo_de_ejecucion);
        auxiliar = auxiliar->siguiente;
    }
    printf("\n\n");
}

int proceso_terminado(struct cola *nucleo1, int contador_de_nodos[], int iterador)
{
    /*Pensando que hay 3 nodos en la cola, verifico si el frente, el siguiente y el final tienen un tiempo = 0
    si es así, imprimo el numero del proceso a eliminar, posteriormente lo elimino y después le resto 1 al contador de nodos
    de dicha cola :D*/

    if(nucleo1->frente->tiempo_de_ejecucion <= 0)
    {
        if(nucleo1->frente->dato != 0)
            printf("*Proceso %d terminado!\n", nucleo1->frente->dato);
        if(nucleo1->frente == nucleo1->final)      
        {
            eliminar_con_dato(nucleo1, nucleo1->frente, nucleo1->frente->dato);
            inicializar(nucleo1, nucleo1->siguiente_cola);
        }else{
            eliminar_con_dato(nucleo1, nucleo1->frente, nucleo1->frente->dato);
        }
        contador_de_nodos[iterador] -= 1;

    }
        
    if(nucleo1->frente->siguiente->tiempo_de_ejecucion <= 0)
    {
        if(nucleo1->frente->siguiente->dato != 0)
            printf("*Proceso %d terminado!\n", nucleo1->frente->siguiente->dato);
        eliminar_con_dato(nucleo1, nucleo1->frente, nucleo1->frente->siguiente->dato);;
        contador_de_nodos[iterador] -= 1;
    }
        
    if(nucleo1->frente->siguiente->siguiente->tiempo_de_ejecucion <= 0)
    {   
        if(nucleo1->frente->siguiente->siguiente->dato != 0)
            printf("*Proceso %d terminado!\n", nucleo1->frente->siguiente->siguiente->dato);
        eliminar_con_dato(nucleo1, nucleo1->frente, nucleo1->frente->siguiente->siguiente->dato);
        contador_de_nodos[iterador] -= 1;
    }

    return 1;
}

int multitasking(struct cola *distribuidor, struct cola *nucleo1, struct cola *nucleo2, struct cola *nucleo3, int contador_de_nodos[])
{
    int tiempo_total = 0, impresion_final = 0;

    // Calcular el tiempo total necesario para completar todos los procesos
    struct nodo *auxiliar = distribuidor->frente;
    while (auxiliar != NULL && auxiliar->dato != 0) {
        tiempo_total += auxiliar->tiempo_de_ejecucion;
        auxiliar = auxiliar->siguiente;
    }

    for (int tiempo = 0; tiempo < tiempo_total; tiempo++) {
        
        if(tiempo == 0) //Solo pasará una vez
        {
            // Ordenar los procesos en cada cola por primera vez
            ordenar(distribuidor, nucleo1, contador_de_nodos, 0);
            ordenar(distribuidor, nucleo2, contador_de_nodos, 1);
            ordenar(distribuidor, nucleo3, contador_de_nodos, 2);
            //Imprimir el primer orden de todos los procesos
            printf("\n-------------------------------------------");
            printf("\nEstado inicial de los procesos en cada cola:\n");
            printf("Nucleo 1: %d %d %d\n", nucleo1->frente->dato, nucleo1->frente->siguiente->dato, nucleo1->frente->siguiente->siguiente->dato);
            printf("Nucleo 2: %d %d %d\n", nucleo2->frente->dato, nucleo2->frente->siguiente->dato, nucleo2->frente->siguiente->siguiente->dato);
            printf("Nucleo 3: %d %d %d\n", nucleo3->frente->dato, nucleo3->frente->siguiente->dato, nucleo3->frente->siguiente->siguiente->dato);
            printf("-------------------------------------------");
            printf("\n\n");
        }
        
        // Verificar y eliminar procesos terminados en cada cola
        proceso_terminado(nucleo1, contador_de_nodos, 0);
        proceso_terminado(nucleo2, contador_de_nodos, 1);
        proceso_terminado(nucleo3, contador_de_nodos, 2);
  
        // Ordenar nuevamente los procesos en cada cola para llenar los espacios vacíos
        if (distribuidor->frente->dato != 0)
        {
            ordenar(distribuidor, nucleo1, contador_de_nodos, 0);
            ordenar(distribuidor, nucleo2, contador_de_nodos, 1);
            ordenar(distribuidor, nucleo3, contador_de_nodos, 2);
        }

        // Descontar 1 al tiempo de ejecución de cada proceso en cada cola en cada iteración
        struct nodo *nodos[3] = {nucleo1->frente, nucleo2->frente, nucleo3->frente};
        for (int i = 0; i < 3; i++) {
            struct nodo *temporal = nodos[i];  // Usamos un nodo temporal para recorrer la cola circular
            do {
                temporal->tiempo_de_ejecucion--;  // Decrementamos el tiempo de ejecución del nodo actual
                temporal = temporal->siguiente;   // Avanzamos al siguiente nodo en la cola circular
            } while (temporal != nodos[i]);  // Seguimos recorriendo hasta volver al inicio de la cola
        }

        if ((distribuidor->frente == NULL || distribuidor->frente->dato == 0) && impresion_final == 0) {
            printf("\n---Estado final de los procesos en cada cola antes de terminar---\n");
            printf("Nucleo 1: %d %d %d\n", nucleo1->frente->dato, nucleo1->frente->siguiente->dato, nucleo1->frente->siguiente->siguiente->dato);
            printf("Nucleo 2: %d %d %d\n", nucleo2->frente->dato, nucleo2->frente->siguiente->dato, nucleo2->frente->siguiente->siguiente->dato);
            printf("Nucleo 3: %d %d %d\n", nucleo3->frente->dato, nucleo3->frente->siguiente->dato, nucleo3->frente->siguiente->siguiente->dato);
            printf("---------------------------------------------------------------\n\n");
            impresion_final = 1;
        }
    }

    printf("\n\nTIEMPO DE EJECUCION: %d segundos", tiempo_total);
    return 0;
}
