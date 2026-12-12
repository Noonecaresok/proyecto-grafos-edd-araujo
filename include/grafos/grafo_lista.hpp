#ifndef GRAFO_LISTA_HPP
#define GRAFO_LISTA_HPP

#include <iostream>
#include <limits>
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

    // Auxiliar para detectar ciclos en grafo dirigido (0 = no visitado, 1 = en proceso, 2 = terminado)
    bool dfsCicloDirigido(int u, ArregloDinamico<int>& estado) const {
        estado[u] = 1;
        const ListaEnlazada<Arista>& lista = adyacencias[u];
        for (int i = 0; i < lista.getTamano(); i++) {
            int v = lista.obtener(i).destino;
            if (estado[v] == 1) {
                return true;
            }
            if (estado[v] == 0 && dfsCicloDirigido(v, estado)) {
                return true;
            }
        }
        estado[u] = 2;
        return false;
    }

    // Auxiliar para detectar ciclos en grafo no dirigido
    bool dfsCicloNoDirigido(int u, int padre, ArregloDinamico<bool>& visitado) const {
        visitado[u] = true;
        const ListaEnlazada<Arista>& lista = adyacencias[u];
        for (int i = 0; i < lista.getTamano(); i++) {
            int v = lista.obtener(i).destino;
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

            const ListaEnlazada<Arista>& lista = adyacencias[u];
            for (int i = 0; i < lista.getTamano(); i++) {
                Arista arista = lista.obtener(i);
                int v = arista.destino;
                if (!visitado[v]) {
                    if (arista.peso < P(0)) {
                        throw std::invalid_argument("Dijkstra no admite aristas con peso negativo.");
                    }
                    // Prevencion de overflow antes de sumar
                    if (dist[u] > INF - arista.peso) {
                        throw std::overflow_error("Desbordamiento numerico al calcular distancia minima.");
                    }
                    P nueva_dist = dist[u] + arista.peso;
                    if (nueva_dist < dist[v]) {
                        dist[v] = nueva_dist;
                        previo[v] = u;
                    }
                }
            }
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

        total_aristas -= adyacencias[idx].getTamano();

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

            const ListaEnlazada<Arista>& lista = adyacencias[u];
            for (int i = 0; i < lista.getTamano(); i++) {
                int v = lista.obtener(i).destino;
                if (!visitado[v]) {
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

                const ListaEnlazada<Arista>& lista = adyacencias[u];
                for (int i = lista.getTamano() - 1; i >= 0; i--) {
                    int v = lista.obtener(i).destino;
                    if (!visitado[v]) {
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
                bool conectado = (buscarAristaEnLista(u, v) != -1) ||
                                 (es_dirigido && buscarAristaEnLista(v, u) != -1);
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