/**
 * Universidad de La Laguna
 * Grado en Ingeniería Informática
 * Computabilidad y Algoritmia 
 * Curso 2026/2027
 * Práctica 11: Algoritmos Voraces. Cambio de Monedas
 * @file monedas_main.cc
 * @brief Programa principal
 * @author Alfonso Reyes Núñez Fernández, alu0101784809@ull.edu.es
 * @date 03/12/2026
 */

#include <exception>
#include <iostream>

#include "monedas.h"

int main(int argc, char* argv[]) {
  try {
    cambio_monedas::ConfiguracionCli config =
        cambio_monedas::ConfiguracionCli::Parsear(argc, argv);

    if (config.mostrar_ayuda) {
      cambio_monedas::ConfiguracionCli::MostrarAyuda(argv[0]);
      return 0;
    }

    cambio_monedas::GestorCambio gestor(config.incluir_billetes);
    gestor.CalcularYMostrar(config.importe_euros, config.formato_elaborado, config.algoritmo_eficiente);
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << "\n\n";
    cambio_monedas::ConfiguracionCli::MostrarAyuda(argv[0], std::cerr);
    return 1;
  }

  return 0;
}