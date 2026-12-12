#ifndef GRAFO_LISTA_HPP
#define GRAFO_LISTA_HPP

#include <iostream>
#include <stdexcept>
#include "arreglo_dinamico.hpp"
#include "lista_enlazada.hpp"

template <typename T, typename P = double>
class GrafoLista {
private:
    struct Arista {
        int destino;
        P peso;
        Arista(int d = -1, const P& p = P()) : destino(d), peso(p) {}
    };

    ArregloDinamico<T> vertices;
    ArregloDinamico<ListaEnlazada<Arista>> adyacencias;
    bool es_dirigido;
    int total_aristas;

    int buscarIndice(const T& vertice) const {
        for (int i = 0; i < vertices.getTamano(); i++) {
            if (vertices[i] == vertice) {
                return i;
            }
        }
        return -1;
    }

    int obtenerIndiceValido(const T& vertice) const {
        int idx = buscarIndice(vertice);
        if (idx == -1) {
            throw std::invalid_argument("El vertice especificado no existe en el grafo.");
        }
        return idx;
    }

    int buscarAristaEnLista(int u, int v) const {
        const ListaEnlazada<Arista>& lista = adyacencias[u];
        for (int i = 0; i < lista.getTamano(); i++) {
            if (lista.obtener(i).destino == v) {
                return i;
            }
        }
        return -1;
    }

    void eliminarAristaPorIndice(int u, int v) {
        int pos = buscarAristaEnLista(u, v);
        if (pos != -1) {
            adyacencias[u].eliminarEn(pos);
        }
    }

public:
    GrafoLista(bool dirigido = false)
        : es_dirigido(dirigido), total_aristas(0) {}

    bool esDirigido() const {
        return es_dirigido;
    }

    int cantidadVertices() const {
        return vertices.getTamano();
    }

    int cantidadAristas() const {
        return total_aristas;
    }

    bool existeVertice(const T& vertice) const {
        return buscarIndice(vertice) != -1;
    }

    void agregarVertice(const T& vertice) {
        if (existeVertice(vertice)) {
            throw std::invalid_argument("El vertice ya existe en el grafo.");
        }
        vertices.agregar(vertice);
        adyacencias.agregar(ListaEnlazada<Arista>());
    }

    void eliminarVertice(const T& vertice) {
        int idx = obtenerIndiceValido(vertice);
        int n = vertices.getTamano();

        // Descontar aristas salientes de idx
        total_aristas -= adyacencias[idx].getTamano();

        // Eliminar aristas que apuntaban hacia idx y ajustar indices mayores a idx
        for (int i = 0; i < n; i++) {
            if (i == idx) {
                continue;
            }
            ListaEnlazada<Arista>& lista = adyacencias[i];
            for (int j = lista.getTamano() - 1; j >= 0; j--) {
                Arista& arista = lista.obtener(j);
                if (arista.destino == idx) {
                    lista.eliminarEn(j);
                    if (es_dirigido) {
                        total_aristas--;
                    }
                } else if (arista.destino > idx) {
                    arista.destino--;
                }
            }
        }

        adyacencias.eliminarEn(idx);
        vertices.eliminarEn(idx);
    }

    void agregarArista(const T& origen, const T& destino, const P& peso = P(1)) {
        int u = obtenerIndiceValido(origen);
        int v = obtenerIndiceValido(destino);

        int pos = buscarAristaEnLista(u, v);
        if (pos != -1) {
            // Si ya existe, actualizar peso
            adyacencias[u].obtener(pos).peso = peso;
        } else {
            adyacencias[u].agregarFinal(Arista(v, peso));
            total_aristas++;
        }

        if (!es_dirigido && u != v) {
            int pos_inv = buscarAristaEnLista(v, u);
            if (pos_inv != -1) {
                adyacencias[v].obtener(pos_inv).peso = peso;
            } else {
                adyacencias[v].agregarFinal(Arista(u, peso));
            }
        }
    }

    void eliminarArista(const T& origen, const T& destino) {
        int u = obtenerIndiceValido(origen);
        int v = obtenerIndiceValido(destino);

        int pos = buscarAristaEnLista(u, v);
        if (pos == -1) {
            throw std::invalid_argument("La arista que intenta eliminar no existe.");
        }

        adyacencias[u].eliminarEn(pos);
        total_aristas--;

        if (!es_dirigido && u != v) {
            eliminarAristaPorIndice(v, u);
        }
    }

    bool existeArista(const T& origen, const T& destino) const {
        int u = obtenerIndiceValido(origen);
        int v = obtenerIndiceValido(destino);
        return buscarAristaEnLista(u, v) != -1;
    }

    P obtenerPeso(const T& origen, const T& destino) const {
        int u = obtenerIndiceValido(origen);
        int v = obtenerIndiceValido(destino);
        int pos = buscarAristaEnLista(u, v);
        if (pos == -1) {
            throw std::invalid_argument("No existe arista entre los vertices indicados.");
        }
        return adyacencias[u].obtener(pos).peso;
    }

    ListaEnlazada<T> obtenerVecinos(const T& vertice) const {
        int u = obtenerIndiceValido(vertice);
        ListaEnlazada<T> vecinos;
        const ListaEnlazada<Arista>& lista = adyacencias[u];
        for (int i = 0; i < lista.getTamano(); i++) {
            vecinos.agregarFinal(vertices[lista.obtener(i).destino]);
        }
        return vecinos;
    }

    int gradoSalida(const T& vertice) const {
        int u = obtenerIndiceValido(vertice);
        return adyacencias[u].getTamano();
    }

    int gradoEntrada(const T& vertice) const {
        int v = obtenerIndiceValido(vertice);
        int grado = 0;
        for (int u = 0; u < vertices.getTamano(); u++) {
            if (buscarAristaEnLista(u, v) != -1) {
                grado++;
            }
        }
        return grado;
    }

    void limpiar() {
        vertices.limpiar();
        adyacencias.limpiar();
        total_aristas = 0;
    }

    void imprimirLista() const {
        int n = vertices.getTamano();
        for (int i = 0; i < n; i++) {
            std::cout << vertices[i] << " -> ";
            const ListaEnlazada<Arista>& lista = adyacencias[i];
            if (lista.estaVacia()) {
                std::cout << "NULL";
            } else {
                for (int j = 0; j < lista.getTamano(); j++) {
                    Arista a = lista.obtener(j);
                    std::cout << "[" << vertices[a.destino] << " | peso: " << a.peso << "]";
                    if (j + 1 < lista.getTamano()) {
                        std::cout << " -> ";
                    }
                }
            }
            std::cout << "\n";
        }
    }
};

#endif