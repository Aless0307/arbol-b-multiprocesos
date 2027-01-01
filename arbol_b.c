#include <stdio.h>
#include <stdlib.h>

struct pagina {
    int magnitud;
    struct cola *cola;
};

struct elementocola {
    int clave;
    struct pagina *izquierda;
    struct pagina *derecha;
    struct elementocola *siguiente;
    struct elementocola *anterior;
};

struct cola {
    struct elementocola *frente;
    struct elementocola *final;
};

struct pagina *crear_pagina();
int crear_cola(struct pagina *pagina);
struct elementocola *crear_elementocola(int dato);
int insertar_en_orden(struct cola *cola, struct elementocola *frente, struct elementocola *por_insertar);
int creacion_e_insercion_enorden(struct pagina *pagina, int dato);
int eliminar_elementocola(struct cola *cola, struct elementocola *ecola, int posicion, int iterador);
struct elementocola *buscar_elementocola(struct cola *cola, int clave);
struct pagina* buscar_pagina_con_padre(struct pagina *pagina, int clave, struct pagina *padre_actual);
struct pagina* buscar_posicion_insercion(struct pagina *pagina, int clave);
int contiene_clave(struct pagina *pagina, int clave);
int partir_sinohay_padre(struct pagina *posicion);
int partir_sihay_padre(struct pagina *padre, struct pagina *posicion);
int encontrar_espacio_enabuelo(struct pagina **raiz, struct pagina *padre);
int insertar_en_pagina(struct pagina **raiz, struct pagina *posicion, int dato);
int insertar_en_arbol_b(struct pagina **raiz, int dato);
void imprimir_arbol_b(struct pagina *pagina, int nivel);
int arbol_altura4(struct pagina **raiz);
int arbol_altura5(struct pagina **raiz);
void liberar_elementocola(struct elementocola *ecola);
void liberar_cola(struct cola *cola);
void liberar_pagina(struct pagina *pagina);
void liberar_arbol_b(struct pagina **raiz);


// Sin argumentos muestra un árbol de ejemplo; con argumentos inserta las claves indicadas
int main(int argc, char *argv[])
{
    struct pagina *raiz = NULL;

    if (argc == 1)
        arbol_altura5(&raiz);

    for (int i = 1; i < argc; i++) {
        char *fin;
        long clave = strtol(argv[i], &fin, 10);
        if (fin == argv[i] || *fin != '\0') {
            fprintf(stderr, "'%s' no es un número entero\n", argv[i]);
            liberar_arbol_b(&raiz);
            return 1;
        }
        if (!insertar_en_arbol_b(&raiz, (int)clave))
            printf("La clave %ld ya existe\n", clave);
    }

    imprimir_arbol_b(raiz, 0);
    liberar_arbol_b(&raiz);
    return 0;
}

struct pagina *crear_pagina()   // Crea una nueva pagina e inicializa sus valores en 0 y NULL
{
    struct pagina *nueva = (struct pagina *)malloc(sizeof(struct pagina));
    if(!nueva)
        return NULL;

    nueva->magnitud = 0;
    nueva->cola = NULL;
    return nueva;
}

int crear_cola(struct pagina *pagina)   // Crea una nueva cola dentro de una página e inicializa sus valores en NULL
{
    struct cola *nueva_cola = (struct cola *)malloc(sizeof(struct cola));
    if(!nueva_cola)
        return 0;

    nueva_cola->frente = NULL;
    nueva_cola->final = NULL;
    pagina->cola = nueva_cola;
    return 1;
}

struct elementocola *crear_elementocola(int dato)   // Crea un elementocola con el dato proporcionado por el usuario y establece sus apuntadores en NULL
{
    struct elementocola *ecola = (struct elementocola *)malloc(sizeof(struct elementocola));
    if(!ecola)
        return NULL;

    ecola->clave = dato;
    ecola->anterior = NULL;
    ecola->siguiente = NULL;
    ecola->izquierda = NULL;
    ecola->derecha = NULL;
    return ecola; 
}

//Inserta en orden un elementocola, simplemente pasandole la cola y el elemento de enfrente, esto facilita las inserciones en las hojas
int insertar_en_orden(struct cola *cola, struct elementocola *frente, struct elementocola *por_insertar) {
    if (!cola->frente) {
        cola->frente = por_insertar;
        cola->final = por_insertar;
        return 1;
    } else if (por_insertar->clave < frente->clave) {
        por_insertar->siguiente = frente;
        frente->anterior = por_insertar;
        cola->frente = por_insertar;
        return 1;
    } else {
        struct elementocola *actual = frente;
        while (actual->siguiente != NULL && por_insertar->clave > actual->siguiente->clave) {
            actual = actual->siguiente;
        }
        if (actual->siguiente == NULL) {
            actual->siguiente = por_insertar;
            por_insertar->anterior = actual;
            cola->final = por_insertar;
        } else {
            por_insertar->siguiente = actual->siguiente;
            actual->siguiente->anterior = por_insertar;
            actual->siguiente = por_insertar;
            por_insertar->anterior = actual;
        }
        return 1;
    }
    return 0;
}

int creacion_e_insercion_enorden(struct pagina *pagina, int dato)   // Crea un elementocola con el dato que proporciona el usuario y lo inserta, esto con la finalidad de reducir lineas de codigo :)
{
    struct elementocola *ecola = crear_elementocola(dato);
    insertar_en_orden(pagina->cola, pagina->cola->frente, ecola);
    return 1;
}

//Lo que hace esta funcion es eliminar un elementocola por posicion, ya que no sé que clave tiene, pero puedo eliminar el primero (0), el segundo (1), etc. Esto funciona para cuando se rompe la pagina
//Post it: El iterador debo iniciarlo con 0, para que cuando llegue a la llamada recursiva adecuada elimine el elemento. En posicion debe ponerse justamente eso, la posicion del elemento a eliminar
int eliminar_elementocola(struct cola *cola, struct elementocola *ecola, int posicion, int iterador) {
    if (ecola == NULL) {
        return 0; // La cola está vacía
    }
    if (posicion == 0) {    //Si el elemento a eliminar es el primero
        if (ecola->siguiente) {
            struct elementocola *tmp = ecola;
            cola->frente = ecola->siguiente;
            ecola->siguiente->anterior = NULL;
            free(tmp);
            return 1;
        } else {
            free(ecola);
            cola->frente = NULL;
            cola->final = NULL;
            return 1;
        }
    }
    if (iterador == posicion) { //Cuando ambos coinciden, quiere decir que es el elemento a eliminar
        struct elementocola *aux = ecola;
        if (ecola == cola->final) {
            cola->final = aux->anterior;
            if (aux->anterior != NULL) {
                aux->anterior->siguiente = NULL;
            }
            free(aux);
            return 1;
        } else {
            if (ecola->anterior != NULL) {
                ecola->anterior->siguiente = ecola->siguiente;
            }
            if (ecola->siguiente != NULL) {
                ecola->siguiente->anterior = ecola->anterior;
            }
            free(aux);
            return 1;
        }
    }
    return eliminar_elementocola(cola, ecola->siguiente, posicion, iterador + 1);
}

/**Busca un elemento dentro de una cola, esto me servirá para actualizar apuntadores, ya que
  cuando inserto un elemento se hace de manera ordenada, entonces debo encontrarlo antes
*/
struct elementocola *buscar_elementocola(struct cola *cola, int clave) {
    struct elementocola *actual = cola->frente;
    while (actual != NULL) {
        if (actual->clave == clave)
            return actual;
        actual = actual->siguiente;
    }
    return NULL;
}

/*Sirve para buscar el padre de una página, ya que no tengo un puntero o acceso directo a el, lo que hago es pasarle la raíz
e ir buscando como si fuera la posicion (pagina) en la que se debe insertar, pero en vez de buscar en mi, busco en los hijos de la pagina,
para cuando la encuentre, poder retornarme a mi, que soy el padre*/
struct pagina* buscar_pagina_con_padre(struct pagina *pagina, int clave, struct pagina *padre_actual) {
    if (pagina == NULL) 
        return NULL; 
    
    struct elementocola *actual = pagina->cola->frente; // Recorrer los elementos de la página
    while (actual != NULL) {
        if (actual->clave == clave) {
            return padre_actual; // Encontramos el elemento, retornamos su padre
        } else if (clave < actual->clave) {
            // Si la clave es menor, buscamos en la página izquierda
            if (actual->izquierda != NULL) {
                struct pagina *resultado = buscar_pagina_con_padre(actual->izquierda, clave, pagina);
                if (resultado != NULL) return resultado;
            }
        } else {
            // Si la clave es mayor, buscamos en la página derecha
            if (actual->derecha != NULL) {
                struct pagina *resultado = buscar_pagina_con_padre(actual->derecha, clave, pagina);
                if (resultado != NULL) return resultado;
            }
        }
        actual = actual->siguiente;
    }
    return NULL; 
}

//Esta funcion busca la hoja adecuada para la insercion del elemento y la retorna
struct pagina* buscar_posicion_insercion(struct pagina *pagina, int clave) {
    if (pagina == NULL || pagina->cola == NULL)
        return NULL;

    struct elementocola *actual = pagina->cola->frente;

    // Si la página es una hoja, la retornamos
    if (actual == NULL || actual->izquierda == NULL) {
        return pagina;
    }

    // Busco entre los elementos hasta encontrar la posición correcta para la inserción
    while (actual != NULL) {
        if (clave < actual->clave) {
            // Si la clave es menor que la del nodo actual, movemos a la izquierda
            if (actual->izquierda != NULL) {
                return buscar_posicion_insercion(actual->izquierda, clave);
            } else {
                // Si no hay página izquierda, estamos en una hoja o error de estructura
                return NULL;
            }
        }

        // Si no hay siguiente o la clave debe insertarse antes del siguiente nodo
        if (actual->siguiente == NULL || clave < actual->siguiente->clave) {
            if (actual->derecha != NULL) {
                return buscar_posicion_insercion(actual->derecha, clave);
            } else {
                // Si no hay página derecha, hay un error
                return NULL;
            }
        }
        actual = actual->siguiente;  // nextttt
    }

    // En caso de que todos los nodos sean recorridos sin encontrar una posición adecuada (no debería pasar)
    return NULL;
}

// Busca una clave bajando por una sola rama del árbol, desde la raíz hasta una hoja
int contiene_clave(struct pagina *pagina, int clave)
{
    while (pagina != NULL) {
        struct elementocola *actual = pagina->cola->frente;
        while (actual->siguiente != NULL && clave > actual->clave)
            actual = actual->siguiente;

        if (actual->clave == clave)
            return 1;
        pagina = clave < actual->clave ? actual->izquierda : actual->derecha;
    }
    return 0;
}

// Voy a usar el apuntador de posicion para ubicar donde inserté el ultimo ecola y saber que página se va a romper
/*Lo que hace la siguiente funcion es: 
- Previamente debió verificarse si la posicion de insercion tiene padre, y como no es así, entoces procede a:
- Crea 2 nuevas paginas con colas, a la primera le pasa los primeros 2 elementos de la pagina que se rompe y a la 2nda los ultimos 2,
luego elimina dichos elementos de su cola y hace que el unico elemento que quedó en ella (enmedio) apunte a ellos con *izq y *der */
int partir_sinohay_padre(struct pagina *posicion) // Esto ocurre cuando la pagina debe romperse
{
    struct pagina *newpage1 = crear_pagina();
    if(!newpage1)
        return 0;
    crear_cola(newpage1);
    if(!newpage1->cola)
        return 0;

    struct pagina *newpage2 = crear_pagina();
    if(!newpage2)
        return 0;
    crear_cola(newpage2);
    if(!newpage2->cola)
        return 0;


    creacion_e_insercion_enorden(newpage1, posicion->cola->frente->clave);
    creacion_e_insercion_enorden(newpage1, posicion->cola->frente->siguiente->clave);

    creacion_e_insercion_enorden(newpage2, posicion->cola->final->clave);
    creacion_e_insercion_enorden(newpage2, posicion->cola->final->anterior->clave); 


    //copio solamente los ID, hay que copiar tambien los apuntadores
    newpage1->cola->frente->izquierda = posicion->cola->frente->izquierda;
    newpage1->cola->frente->derecha = posicion->cola->frente->derecha;
    newpage1->cola->final->izquierda = posicion->cola->frente->siguiente->izquierda;
    newpage1->cola->final->derecha = posicion->cola->frente->siguiente->derecha;

    newpage2->cola->frente->izquierda = posicion->cola->final->anterior->izquierda;
    newpage2->cola->frente->derecha = posicion->cola->final->anterior->derecha;
    newpage2->cola->final->izquierda = posicion->cola->final->izquierda;
    newpage2->cola->final->derecha = posicion->cola->final->derecha;


    newpage1->magnitud = 2;
    newpage2->magnitud = 2;

    eliminar_elementocola(posicion->cola, posicion->cola->frente, 4, 0);
    eliminar_elementocola(posicion->cola, posicion->cola->frente, 3, 0);
    eliminar_elementocola(posicion->cola, posicion->cola->frente, 1, 0);
    eliminar_elementocola(posicion->cola, posicion->cola->frente, 0, 0);

    posicion->magnitud = 1;

    posicion->cola->frente->izquierda = newpage1;
    posicion->cola->frente->derecha = newpage2;

    return 1;
}

/*Bueno, en el siguiente caso, como su nombre lo dice, la pagina se rompe pero si hay un padre, entonces se procede a buscarlo,
una vez que se encontró el padre se crea una nueva página, en ella se pasan los ultimos 2 elementos de la página que se rompió, luego
se sube el elemento de enmedio al padre y se eliminan los 3 de la página rota, posteriormente se hace la busqueda del elemento que se acaba
de insertar en el padre, y una vez que lo encontramos se actualizan sus apuntadores, uno a la pagina izquierda (la original) y el de la derecha a la nueva pagina*/
int partir_sihay_padre(struct pagina *padre, struct pagina *posicion)
{
    struct pagina *newpage = crear_pagina();
    if(!newpage)
        return 0;
    crear_cola(newpage);
    if(!newpage->cola)
        return 0;

    struct elementocola *elemento_mediano = posicion->cola->frente->siguiente->siguiente;

    creacion_e_insercion_enorden(newpage, posicion->cola->final->clave);
    creacion_e_insercion_enorden(newpage, posicion->cola->final->anterior->clave);

    newpage->cola->frente->izquierda = elemento_mediano->derecha;
    newpage->cola->frente->derecha = elemento_mediano->siguiente->derecha;

    newpage->cola->final->izquierda = posicion->cola->final->izquierda;
    newpage->cola->final->derecha = posicion->cola->final->derecha;

    newpage->magnitud = 2;

    creacion_e_insercion_enorden(padre, elemento_mediano->clave);
    padre->magnitud += 1;

    // Guardo los datos del elemento de enmedio antes de liberarlo
    int clave_mediana = elemento_mediano->clave;
    struct pagina *hijo_izquierdo = elemento_mediano->izquierda;

    eliminar_elementocola(posicion->cola, posicion->cola->frente, 4, 0);
    eliminar_elementocola(posicion->cola, posicion->cola->frente, 3, 0);
    eliminar_elementocola(posicion->cola, posicion->cola->frente, 2, 0);

    posicion->cola->final->derecha = hijo_izquierdo;
    posicion->magnitud = 2;

    struct elementocola *recien_insertado = buscar_elementocola(padre->cola, clave_mediana);
    if(!recien_insertado)
        return 0;

    recien_insertado->derecha = newpage;
    recien_insertado->izquierda = posicion;

    // Actualizar los apuntadores de los elementos adyacentes al recién insertado
    if (recien_insertado->siguiente)
        recien_insertado->siguiente->izquierda = newpage;

    if (recien_insertado->anterior)
       recien_insertado->anterior->derecha = posicion;

    return 1;
}

/*Esta es una función recursiva que entra en funcionamiento cuando la hoja se rompe, un elemento sube al padre y tambien se rompe,
entonces debe seguir buscandose recursviamente hacia arriba hasta que encuentre una posición donde se pueda quedar almacenado
o hasta que deba crear una nueva raíz.
Esta función, en caso de funcionar correctamente (ojalá), permitirá que el arbol llegué a la altura N o la altura deseada :)*/
int encontrar_espacio_enabuelo(struct pagina **raiz, struct pagina *padre)
{
    struct pagina *abuelo = buscar_pagina_con_padre(*raiz, padre->cola->final->clave, NULL);
    if(!abuelo)
    {
        partir_sinohay_padre(padre);
        return 1;
    }
    
    if (abuelo && abuelo->magnitud < 5)
    {
        partir_sihay_padre(abuelo, padre);
    }

    if (abuelo->magnitud == 5){
        return encontrar_espacio_enabuelo(raiz, abuelo);
    }
    return 1;
    
}
 
/*Bueno, aquí se realizan todas las inserciones y se manejan todos los casos. Aquí se actualizan las magnitudes y se llaman todas las
otras funciones, entonces podriamos decir que aquí pasa la magia y es la mas importante, ya que evalúa todos los casos y sabe que hacer
en cada uno de ellos*/
int insertar_en_pagina(struct pagina **raiz, struct pagina *posicion, int dato)
{
    if (posicion->magnitud < 5)
    {
        creacion_e_insercion_enorden(posicion, dato);
        posicion->magnitud++;
    }

    if(posicion->magnitud == 5)
    {
        struct pagina *padre = buscar_pagina_con_padre(*raiz, dato, NULL);
        if (!padre)
        {
            partir_sinohay_padre(posicion);
            return 1;
        }

        if (padre->magnitud < 5)
        {
            partir_sihay_padre(padre, posicion);
             //No lleva return debido a que despues de la insercion la magnitud se actualiza y debo verificar si la pagina se rompe
        }

        if (padre->magnitud == 5)
        {
            encontrar_espacio_enabuelo(raiz, padre);
            return 1;
        }
    }
    return 1;
}

//Devuelve 0 si la clave ya existe, porque en un índice las claves son únicas
//Si la raiz no existe, la crea, y en dado caso de que exista, manda a llamar a la otra funcion
int insertar_en_arbol_b(struct pagina **raiz, int dato)
{
    if (*raiz == NULL)
    {
        *raiz = crear_pagina();
        crear_cola(*raiz);
        creacion_e_insercion_enorden(*raiz, dato);
        (*raiz)->magnitud++;
        return 1;
    }
    
    if (contiene_clave(*raiz, dato))
        return 0;

    struct pagina *posicion = buscar_posicion_insercion(*raiz, dato);
    if (!posicion)
        return 0;

    return insertar_en_pagina(raiz, posicion, dato);
}

// Imprime el arbol para que se vea bonito y estético
void imprimir_arbol_b(struct pagina *pagina, int nivel) {
    if (pagina == NULL)
        return;

    int i;
    for (i = 0; i < nivel; i++)
        printf("    ");

    printf("[");

    struct elementocola *actual = pagina->cola->frente;
    while (actual != NULL) {
        printf("%d", actual->clave);
        if (actual->siguiente != NULL)
            printf(", ");
        actual = actual->siguiente;
    }

    printf("] (Nivel %d)\n", nivel);

    actual = pagina->cola->frente;
    while (actual != NULL) {
        imprimir_arbol_b(actual->izquierda, nivel + 1);
        actual = actual->siguiente;
    }
    imprimir_arbol_b(pagina->cola->final->derecha, nivel + 1);
}

// Es un arbol del altura 4 prediseñado para que pueda comprobar su funcionamiento
int arbol_altura4(struct pagina **raiz) 
{
    int valores[] = {20, 5, 10, 15, 25, 1, 6, 8, 21, 22, 23, 2, 3, 4, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64};
    int num_valores = sizeof(valores) / sizeof(valores[0]);

    for (int i = 0; i < num_valores; i++) {
        insertar_en_arbol_b(raiz, valores[i]);
    }

    return 1;
}

// Aquí lo mismo, es para comprobar su funcionamiento
int arbol_altura5(struct pagina **raiz) {
    arbol_altura4(raiz);

    int valores[] = {65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 143, 144, 145, 146, 147, 148, 149, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 163, 164, 165, 166, 167, 168, 169, 170, 171, 172};
    int num_valores = sizeof(valores) / sizeof(valores[0]);

    for (int i = 0; i < num_valores; i++) {
        insertar_en_arbol_b(raiz, valores[i]);
    }

    return 1;
}

void liberar_elementocola(struct elementocola *ecola) {
    if (ecola == NULL)
        return;

    liberar_elementocola(ecola->siguiente);
    free(ecola);
}

void liberar_cola(struct cola *cola) {
    if (cola == NULL)
        return;

    liberar_elementocola(cola->frente);
    free(cola);
}

//Libera todas las paginas de la izquierda, y cuando llega al final libera la de la derecha, tambien libera la cola de cada una de ellas, entonces esta es la importante
void liberar_pagina(struct pagina *pagina) {
    if (pagina == NULL)
        return;

    struct elementocola *actual = pagina->cola->frente;
    while (actual != NULL) {
        liberar_pagina(actual->izquierda);
        actual = actual->siguiente;
    }
    liberar_pagina(pagina->cola->final->derecha);

    liberar_cola(pagina->cola);
    free(pagina);
}

void liberar_arbol_b(struct pagina **raiz) {
    if (*raiz == NULL)
        return;

    liberar_pagina(*raiz);
    *raiz = NULL;
}