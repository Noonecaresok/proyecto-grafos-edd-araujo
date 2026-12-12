# Librería de Grafos Genérica en C++17

Proyecto de **Estructura Dinámica de Datos** (C++17) desarrollado por **David Araujo**.  
Librería genérica de tipo *incluir y usar* (`header-only`) que implementa grafos dirigidos y no dirigidos mediante **Matriz de Adyacencia** (`GrafoMatriz<T, P>`) y **Lista de Adyacencia** (`GrafoLista<T, P>`), construida sobre estructuras dinámicas propias con validación de límites y memoria.

## Características principales

* **Genérica (`template <typename T, typename P = double>`):** Soporta vértices de cualquier tipo (`int`, `std::string`, `struct`, clases personalizadas con `operator==`) y pesos numéricos (`int`, `float`, `double`).
* **Incluir y usar:** Basta con incluir `"grafos.hpp"` para disponer de toda la librería sin dependencias externas ni contenedores inseguros.
* **Representaciones duales:**
  * `GrafoMatriz<T, P>`: Matriz de adyacencia dinámica.
  * `GrafoLista<T, P>`: Lista de adyacencia basada en listas enlazadas.
* **Operaciones y algoritmos:**
  * Inserción y eliminación de vértices y aristas, consulta de vecinos, grado de entrada/salida e impresión formateada.
  * Recorridos **BFS** (anchura) y **DFS** (profundidad).
  * Verificación de conexidad (`esConexo`) y detección de ciclos (`tieneCiclo`).
  * Cálculo de ruta y costo mínimo entre dos vértices mediante **Dijkstra** (`caminoMasCorto` y `distanciaMinima`).
* **Resistencia a fallos:**
  * Control de índices fuera de rango (`std::out_of_range`) en `ArregloDinamico` y `ListaEnlazada`.
  * Prevención de desbordamiento numérico (`std::overflow_error`) al expandir arreglos o acumular distancias en Dijkstra.
  * Validación de vértices duplicados, vértices/aristas inexistentes y pesos negativos (`std::invalid_argument`).
  * Gestión segura de memoria dinámica mediante destructores, constructores de copia profunda y operadores de asignación (`operator=`).

## Estructura del proyecto

```text
.
├── README.md
├── include/
│   ├── grafos.hpp                  # Encabezado principal (incluir y usar)
│   └── grafos/
│       ├── arreglo_dinamico.hpp    # Plantilla de arreglo dinámico con bounds checking
│       ├── lista_enlazada.hpp      # Plantilla de lista enlazada genérica
│       ├── grafo_matriz.hpp        # Implementación mediante Matriz de Adyacencia
│       └── grafo_lista.hpp         # Implementación mediante Lista de Adyacencia
├── examples/
│   └── demo_grafos.cpp             # Programa de demostración y pruebas de resistencia
└── bin/                            # Carpeta de ejecutables compilados
```

## Ejemplo de uso rápido

```cpp
#include <iostream>
#include <string>
#include "grafos.hpp"

int main() {
    GrafoLista<std::string, int> red(true); // true = dirigido

    red.agregarVertice("A");
    red.agregarVertice("B");
    red.agregarVertice("C");

    red.agregarArista("A", "B", 4);
    red.agregarArista("B", "C", 3);
    red.agregarArista("A", "C", 10);

    auto ruta = red.caminoMasCorto("A", "C");
    std::cout << "Costo minimo: " << red.distanciaMinima("A", "C") << "\n"; // 7
    return 0;
}
```

## Compilación y ejecución de pruebas

Desde la raíz del repositorio:

```bash
g++ -std=c++17 -Wall -Wextra -I include examples/demo_grafos.cpp -o bin/demo_grafos.exe
./bin/demo_grafos.exe
```