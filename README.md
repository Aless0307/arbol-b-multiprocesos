# Árbol B y multiprocesos

<img src="docs/banner.svg" width="100%" alt="Árbol B: entra una clave y la página se divide.">

<p>
<img src="docs/tec/c.svg" height="36" alt="C">
</p>

Dos ejercicios de estructuras de datos hechos en C, sin librerías externas.

## Inserción en un árbol B

Es la estructura que usan muchas bases de datos para sus índices. Cada página guarda hasta cuatro claves; cuando entra la quinta, la página se divide y la clave de en medio sube al nivel de arriba.

```bash
gcc AtilanoAlessandro__InsercionEn_ArbolB.c -o arbol
./arbol
```

## Simulador de multiprocesos

Simula cómo se reparten varios procesos entre los tres núcleos de un procesador. Cada proceso tiene su tiempo de ejecución y espera su turno en una cola.

```bash
gcc AtilanoAlessandro_Multiprocesos.c -o multiprocesos
./multiprocesos
```
