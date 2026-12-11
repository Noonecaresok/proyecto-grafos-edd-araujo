#ifndef LISTA_ENLAZADA_HPP
#define LISTA_ENLAZADA_HPP

#include <stdexcept>

template <typename T>
class ListaEnlazada {
private:
    struct Nodo {
        T dato;
        Nodo* siguiente;
        Nodo(const T& valor) : dato(valor), siguiente(nullptr) {}
    };

    Nodo* cabeza;
    Nodo* cola;
    int tamano;

public:
    ListaEnlazada() : cabeza(nullptr), cola(nullptr), tamano(0) {}

    ~ListaEnlazada() {
        limpiar();
    }

    // Constructor de copia
    ListaEnlazada(const ListaEnlazada& otra)
        : cabeza(nullptr), cola(nullptr), tamano(0) {
        Nodo* actual = otra.cabeza;
        while (actual != nullptr) {
            agregarFinal(actual->dato);
            actual = actual->siguiente;
        }
    }

    // Operador de asignacion
    ListaEnlazada& operator=(const ListaEnlazada& otra) {
        if (this == &otra) {
            return *this;
        }
        limpiar();
        Nodo* actual = otra.cabeza;
        while (actual != nullptr) {
            agregarFinal(actual->dato);
            actual = actual->siguiente;
        }
        return *this;
    }

    void agregarFinal(const T& valor) {
        Nodo* nuevo = new Nodo(valor);
        if (cola == nullptr) {
            cabeza = nuevo;
            cola = nuevo;
        } else {
            cola->siguiente = nuevo;
            cola = nuevo;
        }
        tamano++;
    }

    void agregarInicio(const T& valor) {
        Nodo* nuevo = new Nodo(valor);
        if (cabeza == nullptr) {
            cabeza = nuevo;
            cola = nuevo;
        } else {
            nuevo->siguiente = cabeza;
            cabeza = nuevo;
        }
        tamano++;
    }

    T sacarInicio() {
        if (cabeza == nullptr) {
            throw std::out_of_range("No se puede extraer de una lista vacia.");
        }
        Nodo* temp = cabeza;
        T valor = temp->dato;
        cabeza = cabeza->siguiente;
        if (cabeza == nullptr) {
            cola = nullptr;
        }
        delete temp;
        tamano--;
        return valor;
    }

    const T& frente() const {
        if (cabeza == nullptr) {
            throw std::out_of_range("La lista esta vacia.");
        }
        return cabeza->dato;
    }

    T& obtener(int indice) {
        if (indice < 0 || indice >= tamano) {
            throw std::out_of_range("Indice fuera de rango en ListaEnlazada.");
        }
        Nodo* actual = cabeza;
        for (int i = 0; i < indice; i++) {
            actual = actual->siguiente;
        }
        return actual->dato;
    }

    const T& obtener(int indice) const {
        if (indice < 0 || indice >= tamano) {
            throw std::out_of_range("Indice fuera de rango en ListaEnlazada.");
        }
        Nodo* actual = cabeza;
        for (int i = 0; i < indice; i++) {
            actual = actual->siguiente;
        }
        return actual->dato;
    }

    bool eliminarEn(int indice) {
        if (indice < 0 || indice >= tamano) {
            throw std::out_of_range("Indice fuera de rango al eliminar en ListaEnlazada.");
        }
        Nodo* a_borrar = nullptr;
        if (indice == 0) {
            a_borrar = cabeza;
            cabeza = cabeza->siguiente;
            if (cabeza == nullptr) {
                cola = nullptr;
            }
        } else {
            Nodo* anterior = cabeza;
            for (int i = 0; i < indice - 1; i++) {
                anterior = anterior->siguiente;
            }
            a_borrar = anterior->siguiente;
            anterior->siguiente = a_borrar->siguiente;
            if (a_borrar == cola) {
                cola = anterior;
            }
        }
        delete a_borrar;
        tamano--;
        return true;
    }

    void limpiar() {
        Nodo* actual = cabeza;
        while (actual != nullptr) {
            Nodo* siguiente = actual->siguiente;
            delete actual;
            actual = siguiente;
        }
        cabeza = nullptr;
        cola = nullptr;
        tamano = 0;
    }

    int getTamano() const {
        return tamano;
    }

    bool estaVacia() const {
        return tamano == 0;
    }
};

#endif