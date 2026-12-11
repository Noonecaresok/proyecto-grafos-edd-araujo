#ifndef ARREGLO_DINAMICO_HPP
#define ARREGLO_DINAMICO_HPP

#include <climits>
#include <stdexcept>

template <typename T>
class ArregloDinamico {
private:
    T* datos;
    int tamano;
    int capacidad;

    void redimensionar(int nueva_capacidad) {
        if (nueva_capacidad <= 0) {
            throw std::invalid_argument("La capacidad debe ser mayor a 0.");
        }
        T* nuevos_datos = new T[nueva_capacidad];
        for (int i = 0; i < tamano; i++) {
            nuevos_datos[i] = datos[i];
        }
        delete[] datos;
        datos = nuevos_datos;
        capacidad = nueva_capacidad;
    }

public:
    ArregloDinamico() : datos(nullptr), tamano(0), capacidad(0) {}

    ArregloDinamico(int tamano_inicial, const T& valor_por_defecto = T())
        : datos(nullptr), tamano(0), capacidad(0) {
        if (tamano_inicial < 0) {
            throw std::invalid_argument("El tamano inicial no puede ser negativo.");
        }
        if (tamano_inicial > 0) {
            datos = new T[tamano_inicial];
            for (int i = 0; i < tamano_inicial; i++) {
                datos[i] = valor_por_defecto;
            }
            tamano = tamano_inicial;
            capacidad = tamano_inicial;
        }
    }

    ~ArregloDinamico() {
        delete[] datos;
    }

    // Constructor de copia (evita doble liberacion de memoria al copiar)
    ArregloDinamico(const ArregloDinamico& otro)
        : datos(nullptr), tamano(otro.tamano), capacidad(otro.capacidad) {
        if (capacidad > 0) {
            datos = new T[capacidad];
            for (int i = 0; i < tamano; i++) {
                datos[i] = otro.datos[i];
            }
        }
    }

    // Operador de asignacion (evita fugas de memoria al igualar dos arreglos)
    ArregloDinamico& operator=(const ArregloDinamico& otro) {
        if (this == &otro) {
            return *this;
        }
        T* nuevos_datos = nullptr;
        if (otro.capacidad > 0) {
            nuevos_datos = new T[otro.capacidad];
            for (int i = 0; i < otro.tamano; i++) {
                nuevos_datos[i] = otro.datos[i];
            }
        }
        delete[] datos;
        datos = nuevos_datos;
        tamano = otro.tamano;
        capacidad = otro.capacidad;
        return *this;
    }

    void agregar(const T& valor) {
        if (tamano == capacidad) {
            if (capacidad > INT_MAX / 2) {
                throw std::overflow_error("Desbordamiento de capacidad en ArregloDinamico.");
            }
            int nueva_cap = (capacidad == 0) ? 4 : capacidad * 2;
            redimensionar(nueva_cap);
        }
        datos[tamano] = valor;
        tamano++;
    }

    void eliminarEn(int indice) {
        if (indice < 0 || indice >= tamano) {
            throw std::out_of_range("Indice fuera de rango al eliminar.");
        }
        for (int i = indice; i < tamano - 1; i++) {
            datos[i] = datos[i + 1];
        }
        tamano--;
    }

    T& obtener(int indice) {
        if (indice < 0 || indice >= tamano) {
            throw std::out_of_range("Indice fuera de rango en ArregloDinamico.");
        }
        return datos[indice];
    }

    const T& obtener(int indice) const {
        if (indice < 0 || indice >= tamano) {
            throw std::out_of_range("Indice fuera de rango en ArregloDinamico.");
        }
        return datos[indice];
    }

    T& operator[](int indice) {
        return obtener(indice);
    }

    const T& operator[](int indice) const {
        return obtener(indice);
    }

    int getTamano() const {
        return tamano;
    }

    bool estaVacio() const {
        return tamano == 0;
    }

    void limpiar() {
        tamano = 0;
    }
};

#endif