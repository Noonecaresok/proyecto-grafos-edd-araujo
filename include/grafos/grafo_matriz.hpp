#ifndef GRAFO_MATRIZ_HPP
#define GRAFO_MATRIZ_HPP

#include <iostream>
#include <limits>
#include <stdexcept>
#include "arreglo_dinamico.hpp"
#include "lista_enlazada.hpp"

template <typename T, typename P = double>
class GrafoMatriz {
private:
    ArregloDinamico<T> vertices;
    ArregloDinamico<ArregloDinamico<bool>> existe_arista;
    ArregloDinamico<ArregloDinamico<P>> pesos;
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

    // Auxiliar para detectar ciclos en grafo dirigido (0 = no visitado, 1 = en proceso, 2 = terminado)
    bool dfsCicloDirigido(int u, ArregloDinamico<int>& estado) const {
        estado[u] = 1;
        int n = vertices.getTamano();
        for (int v = 0; v < n; v++) {
            if (existe_arista[u][v]) {
                if (estado[v] == 1) {
                    return true;
                }
                if (estado[v] == 0 && dfsCicloDirigido(v, estado)) {
                    return true;
                }
            }
        }
        estado[u] = 2;
        return false;
    }

    // Auxiliar para detectar ciclos en grafo no dirigido
    bool dfsCicloNoDirigido(int u, int padre, ArregloDinamico<bool>& visitado) const {
        visitado[u] = true;
        int n = vertices.getTamano();
        for (int v = 0; v < n; v++) {
            if (existe_arista[u][v]) {
                if (u == v) {
                    return true; // Auto-bucle
                }
                if (!visitado[v]) {
                    if (dfsCicloNoDirigido(v, u, visitado)) {
                        return true;
                    }
                } else if (v != padre) {
                    return true;
                }
            }
        }
        return false;
    }

    // Ejecuta Dijkstra desde idx_origen y llena dist y previo
    void ejecutarDijkstra(int idx_origen, ArregloDinamico<P>& dist, ArregloDinamico<int>& previo) const {
        int n = vertices.getTamano();
        const P INF = (std::numeric_limits<P>::max)();

        dist = ArregloDinamico<P>(n, INF);
        previo = ArregloDinamico<int>(n, -1);
        ArregloDinamico<bool> visitado(n, false);

        dist[idx_origen] = P(0);

        for (int paso = 0; paso < n; paso++) {
            int u = -1;
            P mejor_dist = INF;

            for (int i = 0; i < n; i++) {
                if (!visitado[i] && dist[i] < mejor_dist) {
                    mejor_dist = dist[i];
                    u = i;
                }
            }

            if (u == -1) {
                break; // No quedan vertices alcanzables
            }

            visitado[u] = true;

            for (int v = 0; v < n; v++) {
                if (existe_arista[u][v] && !visitado[v]) {
                    P peso_uv = pesos[u][v];
                    if (peso_uv < P(0)) {
                        throw std::invalid_argument("Dijkstra no admite aristas con peso negativo.");
                    }
                    // Prevencion de overflow antes de sumar
                    if (dist[u] > INF - peso_uv) {
                        throw std::overflow_error("Desbordamiento numerico al calcular distancia minima.");
                    }
                    P nueva_dist = dist[u] + peso_uv;
                    if (nueva_dist < dist[v]) {
                        dist[v] = nueva_dist;
                        previo[v] = u;
                    }
                }
            }
        }
    }

public:
    GrafoMatriz(bool dirigido = false)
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

        int n = vertices.getTamano();
        vertices.agregar(vertice);

        for (int i = 0; i < n; i++) {
            existe_arista[i].agregar(false);
            pesos[i].agregar(P());
        }

        ArregloDinamico<bool> nueva_fila_existe(n + 1, false);
        ArregloDinamico<P> nueva_fila_pesos(n + 1, P());

        existe_arista.agregar(nueva_fila_existe);
        pesos.agregar(nueva_fila_pesos);
    }

    void eliminarVertice(const T& vertice) {
        int idx = obtenerIndiceValido(vertice);
        int n = vertices.getTamano();

        for (int i = 0; i < n; i++) {
            if (existe_arista[idx][i]) {
                total_aristas--;
            }
            if (es_dirigido && i != idx && existe_arista[i][idx]) {
                total_aristas--;
            }
        }

        for (int i = 0; i < n; i++) {
            existe_arista[i].eliminarEn(idx);
            pesos[i].eliminarEn(idx);
        }

        existe_arista.eliminarEn(idx);
        pesos.eliminarEn(idx);
        vertices.eliminarEn(idx);
    }

    void agregarArista(const T& origen, const T& destino, const P& peso = P(1)) {
        int u = obtenerIndiceValido(origen);
        int v = obtenerIndiceValido(destino);

        if (!existe_arista[u][v]) {
            total_aristas++;
        }

        existe_arista[u][v] = true;
        pesos[u][v] = peso;

        if (!es_dirigido && u != v) {
            existe_arista[v][u] = true;
            pesos[v][u] = peso;
        }
    }

    void eliminarArista(const T& origen, const T& destino) {
        int u = obtenerIndiceValido(origen);
        int v = obtenerIndiceValido(destino);

        if (!existe_arista[u][v]) {
            throw std::invalid_argument("La arista que intenta eliminar no existe.");
        }

        existe_arista[u][v] = false;
        pesos[u][v] = P();
        total_aristas--;

        if (!es_dirigido && u != v) {
            existe_arista[v][u] = false;
            pesos[v][u] = P();
        }
    }

    bool existeArista(const T& origen, const T& destino) const {
        int u = obtenerIndiceValido(origen);
        int v = obtenerIndiceValido(destino);
        return existe_arista[u][v];
    }

    P obtenerPeso(const T& origen, const T& destino) const {
        int u = obtenerIndiceValido(origen);
        int v = obtenerIndiceValido(destino);
        if (!existe_arista[u][v]) {
            throw std::invalid_argument("No existe arista entre los vertices indicados.");
        }
        return pesos[u][v];
    }

    ListaEnlazada<T> obtenerVecinos(const T& vertice) const {
        int u = obtenerIndiceValido(vertice);
        ListaEnlazada<T> vecinos;
        for (int v = 0; v < vertices.getTamano(); v++) {
            if (existe_arista[u][v]) {
                vecinos.agregarFinal(vertices[v]);
            }
        }
        return vecinos;
    }

    int gradoSalida(const T& vertice) const {
        int u = obtenerIndiceValido(vertice);
        int grado = 0;
        for (int v = 0; v < vertices.getTamano(); v++) {
            if (existe_arista[u][v]) {
                grado++;
            }
        }
        return grado;
    }

    int gradoEntrada(const T& vertice) const {
        int v = obtenerIndiceValido(vertice);
        int grado = 0;
        for (int u = 0; u < vertices.getTamano(); u++) {
            if (existe_arista[u][v]) {
                grado++;
            }
        }
        return grado;
    }

    // Recorrido en Anchura (BFS)
    ListaEnlazada<T> recorridoBFS(const T& inicio) const {
        int idx_inicio = obtenerIndiceValido(inicio);
        int n = vertices.getTamano();

        ArregloDinamico<bool> visitado(n, false);
        ListaEnlazada<int> cola;
        ListaEnlazada<T> resultado;

        visitado[idx_inicio] = true;
        cola.agregarFinal(idx_inicio);

        while (!cola.estaVacia()) {
            int u = cola.sacarInicio();
            resultado.agregarFinal(vertices[u]);

            for (int v = 0; v < n; v++) {
                if (existe_arista[u][v] && !visitado[v]) {
                    visitado[v] = true;
                    cola.agregarFinal(v);
                }
            }
        }

        return resultado;
    }

    // Recorrido en Profundidad (DFS iterativo usando pila)
    ListaEnlazada<T> recorridoDFS(const T& inicio) const {
        int idx_inicio = obtenerIndiceValido(inicio);
        int n = vertices.getTamano();

        ArregloDinamico<bool> visitado(n, false);
        ListaEnlazada<int> pila;
        ListaEnlazada<T> resultado;

        pila.agregarInicio(idx_inicio);

        while (!pila.estaVacia()) {
            int u = pila.sacarInicio();
            if (!visitado[u]) {
                visitado[u] = true;
                resultado.agregarFinal(vertices[u]);

                for (int v = n - 1; v >= 0; v--) {
                    if (existe_arista[u][v] && !visitado[v]) {
                        pila.agregarInicio(v);
                    }
                }
            }
        }

        return resultado;
    }

    // Devuelve la secuencia de vertices del camino mas corto entre origen y destino (vacio si no hay camino)
    ListaEnlazada<T> caminoMasCorto(const T& origen, const T& destino) const {
        int idx_origen = obtenerIndiceValido(origen);
        int idx_destino = obtenerIndiceValido(destino);

        ArregloDinamico<P> dist;
        ArregloDinamico<int> previo;
        ejecutarDijkstra(idx_origen, dist, previo);

        ListaEnlazada<T> ruta;
        const P INF = (std::numeric_limits<P>::max)();

        if (dist[idx_destino] == INF) {
            return ruta; // No existe camino entre origen y destino
        }

        int actual = idx_destino;
        while (actual != -1) {
            ruta.agregarInicio(vertices[actual]);
            actual = previo[actual];
        }

        return ruta;
    }

    // Devuelve el costo total del camino mas corto entre origen y destino
    P distanciaMinima(const T& origen, const T& destino) const {
        int idx_origen = obtenerIndiceValido(origen);
        int idx_destino = obtenerIndiceValido(destino);

        ArregloDinamico<P> dist;
        ArregloDinamico<int> previo;
        ejecutarDijkstra(idx_origen, dist, previo);

        const P INF = (std::numeric_limits<P>::max)();
        if (dist[idx_destino] == INF) {
            throw std::runtime_error("No existe un camino entre los vertices indicados.");
        }

        return dist[idx_destino];
    }

    // Verifica si todos los vertices son alcanzables (en dirigidos verifica conexidad debil)
    bool esConexo() const {
        int n = vertices.getTamano();
        if (n <= 1) {
            return true;
        }

        ArregloDinamico<bool> visitado(n, false);
        ListaEnlazada<int> cola;

        visitado[0] = true;
        cola.agregarFinal(0);
        int alcanzados = 1;

        while (!cola.estaVacia()) {
            int u = cola.sacarInicio();
            for (int v = 0; v < n; v++) {
                bool conectado = existe_arista[u][v] || (!es_dirigido ? false : existe_arista[v][u]);
                if (conectado && !visitado[v]) {
                    visitado[v] = true;
                    cola.agregarFinal(v);
                    alcanzados++;
                }
            }
        }

        return alcanzados == n;
    }

    // Detecta si existe al menos un ciclo en el grafo
    bool tieneCiclo() const {
        int n = vertices.getTamano();
        if (n == 0) {
            return false;
        }

        if (es_dirigido) {
            ArregloDinamico<int> estado(n, 0);
            for (int i = 0; i < n; i++) {
                if (estado[i] == 0 && dfsCicloDirigido(i, estado)) {
                    return true;
                }
            }
        } else {
            ArregloDinamico<bool> visitado(n, false);
            for (int i = 0; i < n; i++) {
                if (!visitado[i] && dfsCicloNoDirigido(i, -1, visitado)) {
                    return true;
                }
            }
        }

        return false;
    }

    void limpiar() {
        vertices.limpiar();
        existe_arista.limpiar();
        pesos.limpiar();
        total_aristas = 0;
    }

    void imprimirMatriz() const {
        int n = vertices.getTamano();
        std::cout << "\t";
        for (int j = 0; j < n; j++) {
            std::cout << vertices[j] << "\t";
        }
        std::cout << "\n";

        for (int i = 0; i < n; i++) {
            std::cout << vertices[i] << "\t";
            for (int j = 0; j < n; j++) {
                if (existe_arista[i][j]) {
                    std::cout << pesos[i][j] << "\t";
                } else {
                    std::cout << "-\t";
                }
            }
            std::cout << "\n";
        }
    }
};

#endif