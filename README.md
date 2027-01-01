# Árbol B y simulador de multiprocesos

<img src="docs/banner.svg" width="100%" alt="Árbol B: inserción de una clave y división de la página.">

<p>
<img src="docs/tec/c.svg" height="36" alt="C">
</p>

[![Pruebas](https://github.com/Aless0307/arbol-b-multiprocesos/actions/workflows/pruebas.yml/badge.svg)](https://github.com/Aless0307/arbol-b-multiprocesos/actions/workflows/pruebas.yml)

## Descripción

Dos programas en C sobre estructuras de datos, sin librerías externas: la inserción en un árbol B y un simulador que reparte procesos entre los núcleos de un procesador.

## Árbol B

Los árboles B se utilizan en los índices de las bases de datos. En esta implementación cada página almacena hasta cuatro claves. Al insertar la quinta, la página se divide en dos y la clave central asciende al nivel superior.

```console
$ ./arbol_b 10 20 5 6 12 30 7 17
[10] (Nivel 0)
    [5, 6, 7] (Nivel 1)
    [12, 17, 20, 30] (Nivel 1)
```

Sin argumentos construye un árbol de ejemplo de cinco niveles. Las claves repetidas se rechazan.

## Simulador de multiprocesos

Cada proceso tiene una duración aleatoria. Un distribuidor los asigna a tres núcleos, con un máximo de tres procesos por núcleo, y entrega el siguiente cuando se libera un lugar. Al terminar, compara la duración de la simulación con la que tendría la ejecución de un proceso a la vez.

```console
$ ./multiprocesos 11 1
...
[ 16 s] Núcleo 3: proceso 6 terminado
[ 18 s] Núcleo 3: proceso 3 terminado

Tiempo de ejecución: 18 segundos
Tiempo con un proceso a la vez: 110 segundos
```

El segundo argumento es la semilla; con el mismo valor se repiten las duraciones.

## Aspectos técnicos

| Programa          | Estructuras                                                                                  |
| :---------------- | :------------------------------------------------------------------------------------------- |
| `arbol_b.c`       | Páginas enlazadas; las claves de cada página forman una lista doblemente enlazada y ordenada |
| `multiprocesos.c` | Una cola para el distribuidor y otra para cada núcleo                                        |

## Compilación

Requiere `gcc` y `make`.

```bash
make
```

## Pruebas

```bash
make prueba
```

Insertan 3000 claves en orden ascendente, descendente y aleatorio, y comprueban las propiedades del árbol: claves ordenadas, entre dos y cuatro claves por página y todas las hojas en el mismo nivel. Se compilan con AddressSanitizer para detectar errores de memoria.

## Limitaciones

El árbol no permite eliminar claves. El simulador avanza de segundo en segundo todos los procesos asignados y no representa el cambio de contexto.

## Autor

Alessandro Atilano Hernández · 2025 · [GitHub](https://github.com/Aless0307)
