# Árbol B y simulador de multiprocesos

<img src="docs/banner.svg" width="100%" alt="Árbol B: inserción de una clave y división de la página.">

<p>
<img src="docs/tec/c.svg" height="36" alt="C">
</p>

## Descripción

Dos implementaciones de estructuras de datos en C, sin librerías externas.

### Inserción en un árbol B

Estructura utilizada en los índices de bases de datos. Cada página almacena hasta cuatro claves; al insertar la quinta, la página se divide y la clave central asciende al nivel superior.

### Simulador de multiprocesos

Distribuye procesos entre los tres núcleos de un procesador mediante colas, de acuerdo con el tiempo de ejecución de cada uno.

## Compilación y uso

```bash
gcc arbol_b.c -o arbol_b && ./arbol_b
gcc multiprocesos.c -o multiprocesos && ./multiprocesos
```

## Autor

Alessandro Atilano Hernández · [GitHub](https://github.com/Aless0307)
