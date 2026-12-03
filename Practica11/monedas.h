/**
 * Universidad de La Laguna
 * Grado en Ingeniería Informática
 * Computabilidad y Algoritmia 
 * Curso 2026/2027
 * Práctica 11: Algoritmos Voraces. Cambio de Monedas
 * @file monedas.h
 * @brief Declaración del namespace cambio_monedas y de la clase GestorCambio
 * @author Alfonso Reyes Núñez Fernández, alu0101784809@ull.edu.es
 * @date 03/12/2026
 */

#ifndef CAMBIO_MONEDAS_MONEDAS_H_
#define CAMBIO_MONEDAS_MONEDAS_H_

#include <iostream>
#include <list>
#include <string>
#include <vector>

namespace cambio_monedas {

/**
 * @brief Representa una moneda o billete 
 */
struct Denominacion {
  int valor_centimos;    /// Valor expresado en céntimos
  std::string etiqueta;  /// Representación textual, por ejemplo "2€"
};

/**
 * @brief Representa un grupo de monedas o billetes idénticos en la solución
 */
struct ElementoSolucion {
  std::string etiqueta;  /// Representación textual del grupo
  int cantidad;          /// Número de unidades del grupo
};

/**
 * @brief Almacena los parámetros de configuración leídos desde la línea de comandos
 */
struct ConfiguracionCli {
  bool mostrar_ayuda = false;        /// Muestra el mensaje de ayuda (-h)
  bool formato_elaborado = false;    /// Agrupa monedas o billetes repetidos (-e)
  bool incluir_billetes = false;     /// Añade billetes de 5€ a 500€ (-b)
  bool algoritmo_eficiente = false;  /// Usa el algoritmo O(m) (-o)
  double importe_euros = 0.0;        /// Cantidad objetivo en euros

  /**
   * @brief Analiza y valida los argumentos de la línea de comandos
   * @param argc Número total de argumentos recibidos
   * @param argv Vector de cadenas con los argumentos
   * @return ConfiguracionCli Estructura con las opciones activadas
   * @throws std::invalid_argument Si algún parámetro es inválido o falta el importe objetivo (cuando no se solicita ayuda)
   */
  static ConfiguracionCli Parsear(int argc, char* argv[]);

  /**
   * @brief Imprime en el flujo indicado la ayuda de uso y descripción de las opciones disponibles
   * @param nombre_programa Nombre del ejecutable (habitualmente argv[0])
   * @param salida Flujo de salida destino (por defecto std::cout)
   */
  static void MostrarAyuda(const std::string& nombre_programa, std::ostream& salida = std::cout);
};

/**
 * @brief Gestiona el conjunto de candidatos y ejecuta los algoritmos voraces para calcular el cambio óptimo de monedas y billetes
 */
class GestorCambio {
 public:
  /**
   * @brief Construye un gestor inicializando las denominaciones disponibles
   * @param incluir_billetes Si es true, incluye billetes de 5€ a 500€ además de las monedas de 1¢ a 2€
   */
  explicit GestorCambio(bool incluir_billetes = false);

  /**
   * @brief Calcula el cambio para un importe dado y lo imprime por salida estándar en el formato solicitado
   * @param importe_euros Cantidad total en euros
   * @param formato_elaborado Si es true, agrupa las monedas o billetes repetidos
   * @param usar_eficiente Si es true, emplea el algoritmo de orden O(m)
   */
  void CalcularYMostrar(double importe_euros, bool formato_elaborado, bool usar_eficiente) const;

 private:
  /**
   * @brief Rellena el vector de candidatos ordenado de mayor a menor valor
   */
  void InicializarCandidatos();

  /**
   * @brief Convierte un importe decimal en euros a céntimos enteros evitando errores de precisión de punto flotante
   * @param euros Cantidad en euros
   * @return int Cantidad equivalente redondeada en céntimos
   */
  static int EurosACentimos(double euros);

  /**
   * @brief Resuelve el cambio mediante el algoritmo voraz estándar
   * @param objetivo_centimos Importe objetivo en céntimos
   * @return std::list<Denominacion> Lista secuencial de las monedas seleccionadas
   */
  std::list<Denominacion> EjecutarVorazBasico(int objetivo_centimos) const;

  /**
   * @brief Resuelve el cambio mediante el algoritmo voraz alternativo con complejidad temporal O(m)
   * @param objetivo_centimos Importe objetivo en céntimos
   * @return std::list<ElementoSolucion> Lista agrupada con las cantidades de cada moneda o billete usado
   */
  std::list<ElementoSolucion> EjecutarVorazEficiente(int objetivo_centimos) const;

  /**
   * @brief Agrupa elementos consecutivos idénticos de un mismo grupo de monedas o billetes
   * @param plana Lista de monedas o billetes del mismo tipo
   * @return std::list<ElementoSolucion> Lista de pares (etiqueta, cantidad)
   */
  static std::list<ElementoSolucion> Agrupar(const std::list<Denominacion>& plana);

  /**
   * @brief Expande una solución agrupada en una lista de monedas y/o billetes individuales
   * @param agrupada Lista de pares (etiqueta, cantidad)
   * @return std::list<Denominacion> Lista sin agrupar
   */
  static std::list<Denominacion> Desagrupar(const std::list<ElementoSolucion>& agrupada);

  std::vector<Denominacion> candidatos_; /// Vector de las monedas/billetes a usar
  bool con_billetes_; /// True si la lista de candidatos incluye billetes
};

}  // namespace cambio_monedas

#endif  // CAMBIO_MONEDAS_MONEDAS_H_