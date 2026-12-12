#include <climits>
#include <iostream>
#include <string>
#include "grafos.hpp"

//Tipo de dato personalizado para demostrar que la libreria funciona con cualquier tipo T
struct Ciudad {
    int id;
    std::string nombre;

    bool operator==(const Ciudad& otra) const {
        return id == otra.id;
    }

    friend std::ostream& operator<<(std::ostream& os, const Ciudad& c) {
        os << c.nombre << "(" << c.id << ")";
        return os;
    }
};

template <typename T>
void imprimirLista(const ListaEnlazada<T>& lista) {
    for (int i = 0; i < lista.getTamano(); i++) {
        std::cout << lista.obtener(i);
        if (i + 1 < lista.getTamano()) {
            std::cout << " -> ";
        }
    }
    std::cout << "\n";
}

void probarGrafoMatrizStrings() {
    std::cout << "=== 1. GRAFO MATRIZ DE ADYACENCIA (std::string, dirigido) ===\n";
    GrafoMatriz<std::string, double> g(true);

    g.agregarVertice("Maracaibo");
    g.agregarVertice("Valencia");
    g.agregarVertice("Caracas");
    g.agregarVertice("Merida");

    g.agregarArista("Maracaibo", "Valencia", 550.0);
    g.agregarArista("Valencia", "Caracas", 170.0);
    g.agregarArista("Maracaibo", "Merida", 430.0);
    g.agregarArista("Merida", "Caracas", 680.0);

    g.imprimirMatriz();

    std::cout << "BFS desde Maracaibo: ";
    imprimirLista(g.recorridoBFS("Maracaibo"));

    std::cout << "DFS desde Maracaibo: ";
    imprimirLista(g.recorridoDFS("Maracaibo"));

    std::cout << "Camino mas corto Maracaibo -> Caracas: ";
    imprimirLista(g.caminoMasCorto("Maracaibo", "Caracas"));
    std::cout << "Distancia minima: " << g.distanciaMinima("Maracaibo", "Caracas") << " km\n\n";
}

void probarGrafoListaStruct() {
    std::cout << "=== 2. GRAFO LISTA DE ADYACENCIA (struct Ciudad, no dirigido) ===\n";
    GrafoLista<Ciudad, int> g(false);

    Ciudad c1{1, "A"};
    Ciudad c2{2, "B"};
    Ciudad c3{3, "C"};
    Ciudad c4{4, "D"};

    g.agregarVertice(c1);
    g.agregarVertice(c2);
    g.agregarVertice(c3);
    g.agregarVertice(c4);

    g.agregarArista(c1, c2, 4);
    g.agregarArista(c1, c3, 2);
    g.agregarArista(c3, c2, 1);
    g.agregarArista(c2, c4, 5);
    g.agregarArista(c3, c4, 8);

    g.imprimirLista();

    std::cout << "Es conexo: " << (g.esConexo() ? "Si" : "No") << "\n";
    std::cout << "Tiene ciclo: " << (g.tieneCiclo() ? "Si" : "No") << "\n";
    std::cout << "Camino mas corto A(1) -> D(4): ";
    imprimirLista(g.caminoMasCorto(c1, c4));
    std::cout << "Costo minimo: " << g.distanciaMinima(c1, c4) << "\n\n";
}

void probarResistenciaFallos() {
    std::cout << "3. PRUEBAS DE RESISTENCIA A FALLOS Y MEMORIA \n";

    //A. Out of index en ArregloDinamico y ListaEnlazada
    try {
        ArregloDinamico<int> arr;
        arr.agregar(10);
        std::cout << arr[5] << "\n";
    } catch (const std::out_of_range& e) {
        std::cout << "[OK] Out of index capturado en ArregloDinamico: " << e.what() << "\n";
    }

    try {
        ListaEnlazada<int> lista;
        lista.sacarInicio();
    } catch (const std::out_of_range& e) {
        std::cout << "[OK] Extraccion en lista vacia capturada: " << e.what() << "\n";
    }

    // B. Vertice inexistente / duplicado
    try {
        GrafoMatriz<int, int> g;
        g.agregarVertice(1);
        g.agregarVertice(1);
    } catch (const std::invalid_argument& e) {
        std::cout << "[OK] Vertice duplicado capturado: " << e.what() << "\n";
    }

    try {
        GrafoLista<int, int> g;
        g.agregarVertice(1);
        g.caminoMasCorto(1, 99);
    } catch (const std::invalid_argument& e) {
        std::cout << "[OK] Vertice inexistente capturado: " << e.what() << "\n";
    }

    // C. Overflow numerico en Dijkstra
    try {
        GrafoMatriz<int, int> g(true);
        g.agregarVertice(1);
        g.agregarVertice(2);
        g.agregarVertice(3);
        g.agregarArista(1, 2, INT_MAX - 5);
        g.agregarArista(2, 3, 20);
        g.distanciaMinima(1, 3);
    } catch (const std::overflow_error& e) {
        std::cout << "[OK] Overflow en camino mas corto capturado: " << e.what() << "\n";
    }

    // D. Prueba de copia profunda (sin double free ni memory leaks)
    GrafoLista<std::string, int> original;
    original.agregarVertice("X");
    original.agregarVertice("Y");
    original.agregarArista("X", "Y", 10);

    GrafoLista<std::string, int> copia = original;
    copia.eliminarVertice("Y");
    std::cout << "[OK] Copia profunda segura (original vertices="
              << original.cantidadVertices() << ", copia vertices="
              << copia.cantidadVertices() << ")\n\n";
}

int main() {
    probarGrafoMatrizStrings();
    probarGrafoListaStruct();
    probarResistenciaFallos();
    std::cout << "Todas las pruebas finalizaron correctamente.\n";
    return 0;
}