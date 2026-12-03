/**
 * Universidad de La Laguna
 * Grado en Ingeniería Informática
 * Computabilidad y Algoritmia 
 * Curso 2026/2027
 * Práctica 11: Algoritmos Voraces. Cambio de Monedas
 * @file monedas.cc
 * @brief Implementación de la clase GestorCambio y de las estructuras empleadas
 * @author Alfonso Reyes Núñez Fernández, alu0101784809@ull.edu.es
 * @date 03/12/2026
 */

#include "monedas.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

namespace cambio_monedas {

ConfiguracionCli ConfiguracionCli::Parsear(int argc, char* argv[]) {
  ConfiguracionCli config;
  bool importe_leido = false;

  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "-h" || arg == "--help") {
      config.mostrar_ayuda = true;
      return config;
    } else if (arg == "-e") {
      config.formato_elaborado = true;
    } else if (arg == "-b") {
      config.incluir_billetes = true;
    } else if (arg == "-o") {
      config.algoritmo_eficiente = true;
    } else {
      size_t pos = 0;
      try {
        config.importe_euros = std::stod(arg, &pos);
      } catch (const std::exception&) {
        throw std::invalid_argument("Argumento no reconocido: " + arg);
      }
      if (pos != arg.size() || config.importe_euros < 0.0) {
        throw std::invalid_argument("Importe no válido: " + arg);
      }
      importe_leido = true;
    }
  }

  if (!importe_leido) {
    throw std::invalid_argument("Falta indicar el importe.");
  }
  return config;
}

void ConfiguracionCli::MostrarAyuda(const std::string& nombre_programa, std::ostream& salida) {
  salida << "Uso: " << nombre_programa << " [-h] [-e] [-b] [-o] <cantidad>\n\n"
         << "Calcula el cambio óptimo en monedas (y opcionalmente billetes) "
            "de la Eurozona\n"
         << "mediante un algoritmo voraz (Greedy).\n\n"
         << "Argumentos:\n"
         << "  <cantidad>   Importe en euros (número real no negativo, ej. "
            "7.43)\n\n"
         << "Opciones:\n"
         << "  -h           Muestra este mensaje de ayuda y finaliza\n"
         << "  -e           Devuelve el resultado agrupando denominaciones "
            "repetidas\n"
         << "  -b           Incluye billetes (5€, 10€, 20€, 50€, 100€, 200€, "
            "500€)\n"
         << "  -o           Usa el algoritmo voraz alternativo con "
            "complejidad O(m)\n\n"
         << "Ejemplos:\n"
         << "  " << nombre_programa << " 7.43\n"
         << "  " << nombre_programa << " -e 5.34\n"
         << "  " << nombre_programa << " -e -b 425.34\n"
         << "  " << nombre_programa << " -e -o 5.34\n";
}

GestorCambio::GestorCambio(bool incluir_billetes)
    : con_billetes_(incluir_billetes) {
  InicializarCandidatos();
}

void GestorCambio::InicializarCandidatos() {
  candidatos_.clear();
  if (con_billetes_) {
    candidatos_.insert(candidatos_.end(),
                       {{50000, "500€"},
                        {20000, "200€"},
                        {10000, "100€"},
                        {5000, "50€"},
                        {2000, "20€"},
                        {1000, "10€"},
                        {500, "5€"}});
  }
  candidatos_.insert(candidatos_.end(), {{200, "2€"},
                                         {100, "1€"},
                                         {50, "50¢"},
                                         {20, "20¢"},
                                         {10, "10¢"},
                                         {5, "5¢"},
                                         {2, "2¢"},
                                         {1, "1¢"}});
}

int GestorCambio::EurosACentimos(double euros) {
  return static_cast<int>(std::lround(euros * 100.0));
}

std::list<Denominacion> GestorCambio::EjecutarVorazBasico(int objetivo_centimos) const {
  std::list<Denominacion> solucion;
  int acumulado = 0;
  size_t idx_candidato = 0;

  while (acumulado < objetivo_centimos && idx_candidato < candidatos_.size()) {
    const Denominacion& actual = candidatos_[idx_candidato];
    if (acumulado + actual.valor_centimos <= objetivo_centimos) {
      solucion.push_back(actual);
      acumulado += actual.valor_centimos;
    } else {
      ++idx_candidato;
    }
  }
  return solucion;
}

std::list<ElementoSolucion> GestorCambio::EjecutarVorazEficiente(int objetivo_centimos) const {
  std::list<ElementoSolucion> solucion;
  int restante = objetivo_centimos;

  for (const auto& candidato : candidatos_) {
    if (restante == 0) break;

    int unidades = restante / candidato.valor_centimos;
    if (unidades > 0) {
      solucion.push_back({candidato.etiqueta, unidades});
      restante %= candidato.valor_centimos;
    }
  }
  return solucion;
}

std::list<ElementoSolucion> GestorCambio::Agrupar(const std::list<Denominacion>& plana) {
  std::list<ElementoSolucion> agrupada;
  for (const auto& item : plana) {
    if (!agrupada.empty() && agrupada.back().etiqueta == item.etiqueta) {
      agrupada.back().cantidad++;
    } else {
      agrupada.push_back({item.etiqueta, 1});
    }
  }
  return agrupada;
}

std::list<Denominacion> GestorCambio::Desagrupar(const std::list<ElementoSolucion>& agrupada) {
  std::list<Denominacion> plana;
  for (const auto& elem : agrupada) {
    for (int i = 0; i < elem.cantidad; ++i) {
      plana.push_back({0, elem.etiqueta});
    }
  }
  return plana;
}

void GestorCambio::CalcularYMostrar(double importe_euros, bool formato_elaborado, bool usar_eficiente) const {
  int centimos = EurosACentimos(importe_euros);
  int total_piezas = 0;

  std::cout << "Solución: ";

  if (formato_elaborado) {
    std::list<ElementoSolucion> resultado =
        usar_eficiente ? EjecutarVorazEficiente(centimos)
                       : Agrupar(EjecutarVorazBasico(centimos));

    bool primero = true;
    for (const auto& elem : resultado) {
      if (!primero) std::cout << ", ";
      if (elem.cantidad > 1) {
        std::cout << elem.cantidad << "×" << elem.etiqueta;
      } else {
        std::cout << elem.etiqueta;
      }
      total_piezas += elem.cantidad;
      primero = false;
    }
  } else {
    std::list<Denominacion> resultado =
        usar_eficiente ? Desagrupar(EjecutarVorazEficiente(centimos))
                       : EjecutarVorazBasico(centimos);

    bool primero = true;
    for (const auto& item : resultado) {
      if (!primero) std::cout << ", ";
      std::cout << item.etiqueta;
      primero = false;
    }
    total_piezas = static_cast<int>(resultado.size());
  }

  std::cout << "\n";
  if (con_billetes_) {
    std::cout << "Total billetes o monedas: " << total_piezas << "\n";
  } else {
    std::cout << "Total monedas: " << total_piezas << "\n";
  }
}

}  // namespace cambio_monedas