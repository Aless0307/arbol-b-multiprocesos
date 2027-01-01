// Comprueba las propiedades del árbol B después de miles de inserciones en distinto orden
#define main programa_arbol_b
#include "../arbol_b.c"
#undef main
#include <assert.h>

#define TOTAL 3000

static int profundidad_hojas;

// Revisa orden, ocupación de las páginas y que todas las hojas estén al mismo nivel
static int revisar(struct pagina *pagina, int nivel, int minimo, int maximo)
{
    int claves = 0;
    struct elementocola *elemento = pagina->cola->frente;
    int es_hoja = elemento->izquierda == NULL;
    int anterior = minimo;

    for (; elemento != NULL; elemento = elemento->siguiente) {
        assert(elemento->clave > anterior && elemento->clave < maximo);
        assert((elemento->izquierda == NULL) == es_hoja && (elemento->derecha == NULL) == es_hoja);
        if (!es_hoja) {
            claves += revisar(elemento->izquierda, nivel + 1, anterior, elemento->clave);
            if (elemento->siguiente)
                assert(elemento->derecha == elemento->siguiente->izquierda);
            else
                claves += revisar(elemento->derecha, nivel + 1, elemento->clave, maximo);
        }
        anterior = elemento->clave;
    }
    assert(pagina->magnitud <= 4 && (nivel == 0 || pagina->magnitud >= 2));
    if (es_hoja) {
        if (profundidad_hojas < 0)
            profundidad_hojas = nivel;
        assert(profundidad_hojas == nivel);
    }
    return claves + pagina->magnitud;
}

static void probar(const char *nombre, int claves[])
{
    struct pagina *raiz = NULL;
    for (int i = 0; i < TOTAL; i++)
        assert(insertar_en_arbol_b(&raiz, claves[i]));

    profundidad_hojas = -1;
    assert(revisar(raiz, 0, -1, TOTAL) == TOTAL);
    for (int clave = 0; clave < TOTAL; clave++)
        assert(contiene_clave(raiz, clave) && !insertar_en_arbol_b(&raiz, clave));
    assert(!contiene_clave(raiz, -5) && !contiene_clave(raiz, TOTAL));

    printf("OK  %s: %d claves en %d niveles\n", nombre, TOTAL, profundidad_hojas + 1);
    liberar_arbol_b(&raiz);
    assert(raiz == NULL);
}

int main(void)
{
    static int claves[TOTAL];

    for (int i = 0; i < TOTAL; i++)
        claves[i] = i;
    probar("orden ascendente", claves);

    for (int i = 0; i < TOTAL; i++)
        claves[i] = TOTAL - 1 - i;
    probar("orden descendente", claves);

    srand(7);
    for (int i = TOTAL - 1; i > 0; i--) {
        int j = rand() % (i + 1), temporal = claves[i];
        claves[i] = claves[j];
        claves[j] = temporal;
    }
    probar("orden aleatorio", claves);
    return 0;
}
