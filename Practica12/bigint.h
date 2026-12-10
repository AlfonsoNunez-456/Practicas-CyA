/**
 * Universidad de La Laguna
 * Grado en Ingeniería Informática
 * Computabilidad y Algoritmia 
 * Curso 2026/2027
 * Práctica 12: Algoritmos Divide y Vencerás. Multiplicación de enteros grandes
 * @file bigint.h
 * @brief Declaración de la clase BigInt y el algoritmo de Karatsuba
 * @author Alfonso Reyes Núñez Fernández, alu0101784809@ull.edu.es
 * @date 10/12/2026
 */

#ifndef MULTBIGINT_BIGINT_H_
#define MULTBIGINT_BIGINT_H_

#include <cstddef>
#include <iostream>
#include <string>
#include <utility>

/**
 * @brief Representa un número entero positivo
 */
class BigInt {
 public:
  /**
   * @brief Construye un BigInt a partir de un entero sin signo
   * @param n Valor numérico inicial (por defecto 0)
   */
  explicit BigInt(unsigned long long n = 0);

  /**
   * @brief Construye un BigInt a partir de una cadena de dígitos decimales
   * @param s Cadena en formato decimal estándar (más significativo primero)
   */
  explicit BigInt(const std::string& s);

  /**
   * @brief Construye un BigInt a partir de una cadena estilo C
   * @param s Puntero a cadena terminada en nulo con dígitos decimales
   */
  explicit BigInt(const char* s);

  BigInt(const BigInt& other) = default;
  BigInt& operator=(const BigInt& other) = default;
  BigInt(BigInt&& other) noexcept = default;
  BigInt& operator=(BigInt&& other) noexcept = default;
  ~BigInt() = default;

  /**
   * @brief Devuelve la cantidad de dígitos del número
   * @return Número de dígitos en base 10
   */
  size_t Length() const { return digits_.size(); }

  /**
   * @brief Comprueba si el valor almacenado es igual a cero
   * @return true si el número es 0, false en caso contrario
   */
  bool IsZero() const { return digits_.size() == 1 && digits_[0] == 0; }

  /**
   * @brief Divide el número en dos partes en la posición indicada.
   * Utiliza operaciones directas de std::string para obtener eficiencia
   * Cumple la relación: this = high * 10^pos + low
   * @param pos Índice de corte contado desde el dígito menos significativo
   * @return Par {parte_alta, parte_baja}
   */
  std::pair<BigInt, BigInt> SplitAt(size_t pos) const;

  /**
   * @brief Multiplica el número por una potencia de 10 
   * @param shift Número de posiciones a desplazar hacia la izquierda
   * @return Nuevo BigInt desplazado
   */
  BigInt ShiftLeftBase10(size_t shift) const;

  friend bool operator==(const BigInt& a, const BigInt& b);
  friend bool operator!=(const BigInt& a, const BigInt& b);
  friend bool operator<(const BigInt& a, const BigInt& b);
  friend bool operator>(const BigInt& a, const BigInt& b);
  friend bool operator<=(const BigInt& a, const BigInt& b);
  friend bool operator>=(const BigInt& a, const BigInt& b);

  BigInt& operator+=(const BigInt& rhs);
  friend BigInt operator+(const BigInt& lhs, const BigInt& rhs);

  BigInt& operator-=(const BigInt& rhs);
  friend BigInt operator-(const BigInt& lhs, const BigInt& rhs);

  /**
   * @brief Multiplica este número por otro mediante el algoritmo clásico
   * @param rhs Factor multiplicador
   * @return Referencia al objeto actual tras la multiplicación
   */
  BigInt& operator*=(const BigInt& rhs);

  /**
   * @brief Multiplica dos BigInt usando el algoritmo clásico
   * @param lhs Primer operando
   * @param rhs Segundo operando
   * @return Producto de ambos operandos
   */
  friend BigInt operator*(const BigInt& lhs, const BigInt& rhs);

  /**
   * @brief Inserta la representación decimal del BigInt en un flujo de salida
   * @param out Flujo de salida
   * @param a Número a imprimir
   * @return Referencia al flujo de salida
   */
  friend std::ostream& operator<<(std::ostream& out, const BigInt& a);

  /**
   * @brief Extrae un BigInt desde un flujo de entrada
   * @param in Flujo de entrada
   * @param a Objeto BigInt donde se almacenará el número leído
   * @return Referencia al flujo de entrada
   */
  friend std::istream& operator>>(std::istream& in, BigInt& a);

 private:
  void StripLeadingZeros();
  static BigInt FromRawReversed(std::string raw);
  std::string digits_;
};

/**
 * @brief Multiplica dos BigInt aplicando el algoritmo Divide y Vencerás de Karatsuba 
 * @param x Primer operando positivo
 * @param y Segundo operando positivo
 * @param threshold Cota de dígitos para conmutar a multiplicación clásica
 * @return Producto x * y
 */
BigInt KaratsubaMultiply(const BigInt& x, const BigInt& y, size_t threshold = 1);

#endif  // MULTBIGINT_BIGINT_H_