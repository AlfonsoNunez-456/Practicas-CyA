/**
 * Universidad de La Laguna
 * Grado en Ingeniería Informática
 * Computabilidad y Algoritmia 
 * Curso 2026/2027
 * Práctica 12: Algoritmos Divide y Vencerás. Multiplicación de enteros grandes
 * @file bigint_main.cc
 * @brief Programa principal
 * @author Alfonso Reyes Núñez Fernández, alu0101784809@ull.edu.es
 * @date 10/12/2026
 */

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <unistd.h>

#include "bigint.h"

namespace {

enum class Algorithm { kKaratsuba, kClassic };

struct ProgramOptions {
  Algorithm algorithm = Algorithm::kKaratsuba;
  bool show_time = false;
  size_t threshold = 1;
  bool random_mode = false;
  size_t random_digits = 0;
};

BigInt GenerateRandomBigInt(size_t num_digits, std::mt19937* gen) {
  if (num_digits == 0) {
    return BigInt();
  }
  std::string s;
  s.reserve(num_digits);
  std::uniform_int_distribution<int> first_digit(1, 9);
  std::uniform_int_distribution<int> other_digits(0, 9);

  s.push_back(static_cast<char>('0' + first_digit(*gen)));
  for (size_t i = 1; i < num_digits; ++i) {
    s.push_back(static_cast<char>('0' + other_digits(*gen)));
  }
  return BigInt(s);
}

void PrintUsage(const char* prog_name) {
  std::cerr << "Uso: " << prog_name
            << " [-k | -m] [-t] [-n <cota>] [-r <digitos>] [--help]\n"
            << "  -k            Usa algoritmo de Karatsuba (por defecto)\n"
            << "  -m            Usa multiplicación clásica (operator*)\n"
            << "  -t            Muestra el tiempo de ejecución en la línea "
               "siguiente\n"
            << "  -n <cota>     Umbral de dígitos para Karatsuba híbrido "
               "(por defecto: 1)\n"
            << "  -r <digitos>  Genera dos números aleatorios de <digitos> "
               "cifras\n"
            << "  --help        Muestra esta ayuda\n";
}

bool ParseArguments(int argc, char* argv[], ProgramOptions* options) {
  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    if (arg == "-k") {
      options->algorithm = Algorithm::kKaratsuba;
    } else if (arg == "-m") {
      options->algorithm = Algorithm::kClassic;
    } else if (arg == "-t") {
      options->show_time = true;
    } else if (arg == "-n") {
      if (i + 1 >= argc) {
        std::cerr << "Error: -n requiere un valor entero positivo.\n";
        return false;
      }
      const long val = std::stol(argv[++i]);
      if (val < 1) {
        std::cerr << "Error: la cota debe ser mayor o igual a 1.\n";
        return false;
      }
      options->threshold = static_cast<size_t>(val);
    } else if (arg == "-r") {
      if (i + 1 >= argc) {
        std::cerr << "Error: -r requiere el número de dígitos.\n";
        return false;
      }
      const long val = std::stol(argv[++i]);
      if (val < 1) {
        std::cerr << "Error: el número de dígitos debe ser mayor a 0.\n";
        return false;
      }
      options->random_mode = true;
      options->random_digits = static_cast<size_t>(val);
    } else if (arg == "-h" || arg == "--help") {
      PrintUsage(argv[0]);
      std::exit(0);
    } else {
      std::cerr << "Opción desconocida: " << arg << "\n";
      return false;
    }
  }
  return true;
}

}  // namespace

int main(int argc, char* argv[]) {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  ProgramOptions options;
  if (!ParseArguments(argc, argv, &options)) {
    PrintUsage(argv[0]);
    return 1;
  }

  if (argc == 1 && isatty(fileno(stdin))) {
    std::cerr << "Introduce dos enteros positivos (uno por línea) o ejecuta '" << argv[0] << " --help' para ver las opciones.\n";
    return 1;
  }

  BigInt num1;
  BigInt num2;

  try {
    if (options.random_mode) {
      std::random_device rd;
      std::mt19937 gen(rd());
      num1 = GenerateRandomBigInt(options.random_digits, &gen);
      num2 = GenerateRandomBigInt(options.random_digits, &gen);
    } else {
      if (!(std::cin >> num1 >> num2)) {
        std::cerr << "Error leyendo los dos números desde entrada estándar.\n";
        return 1;
      }
    }
  } catch (const std::exception& e) {
    std::cerr << "Error en formato de entrada: " << e.what() << "\n";
    return 1;
  }

  BigInt result;
  const auto start = std::chrono::high_resolution_clock::now();

  if (options.algorithm == Algorithm::kKaratsuba) {
    result = KaratsubaMultiply(num1, num2, options.threshold);
  } else {
    result = num1 * num2;
  }

  const auto end = std::chrono::high_resolution_clock::now();
  const std::chrono::duration<double, std::milli> elapsed_ms = end - start;

  std::cout << result << "\n";
  if (options.show_time) {
    std::cout << std::fixed << std::setprecision(4) << elapsed_ms.count() << " ms\n";
  }

  return 0;
}