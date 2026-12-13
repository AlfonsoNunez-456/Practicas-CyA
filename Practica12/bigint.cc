/**
 * Universidad de La Laguna
 * Grado en Ingeniería Informática
 * Computabilidad y Algoritmia 
 * Curso 2026/2027
 * Práctica 12: Algoritmos Divide y Vencerás. Multiplicación de enteros grandes
 * @file bigint.cc
 * @brief Implementación de la clase BigInt y el algoritmo de Karatsuba (ahora la base es 10^9)
 * @author Alfonso Reyes Núñez Fernández, alu0101784809@ull.edu.es
 * @date 10/12/2026
 */

#include "bigint.h"

#include <algorithm>
#include <cctype>
#include <stdexcept>
#include <utility>
#include <vector>

BigInt::BigInt(unsigned long long n) {
  do {
    digits_.push_back(static_cast<char>(n % 10));
    n /= 10;
  } while (n > 0);
}

BigInt::BigInt(const std::string& s) {
  if (s.empty()) {
    throw std::invalid_argument("Cadena vacía no válida para BigInt");
  }
  digits_.reserve(s.size());
  for (int i = static_cast<int>(s.size()) - 1; i >= 0; --i) {
    if (!std::isdigit(static_cast<unsigned char>(s[i]))) {
      throw std::invalid_argument("Carácter no numérico en BigInt");
    }
    digits_.push_back(static_cast<char>(s[i] - '0'));
  }
  StripLeadingZeros();
}

BigInt::BigInt(const char* s) : BigInt(std::string(s)) {}

BigInt BigInt::FromRawReversed(std::string raw) {
  BigInt res;
  if (raw.empty()) {
    res.digits_ = std::string(1, 0);
  } else {
    res.digits_ = std::move(raw);
    res.StripLeadingZeros();
  }
  return res;
}

void BigInt::StripLeadingZeros() {
  while (digits_.size() > 1 && digits_.back() == 0) {
    digits_.pop_back();
  }
}

std::pair<BigInt, BigInt> BigInt::SplitAt(size_t pos) const {
  if (pos >= digits_.size()) {
    return {BigInt(), *this};
  }
  BigInt low = FromRawReversed(digits_.substr(0, pos));
  BigInt high = FromRawReversed(digits_.substr(pos));
  return {high, low};
}

BigInt BigInt::ShiftLeftBase10(size_t shift) const {
  if (IsZero() || shift == 0) {
    return *this;
  }
  std::string shifted(shift, 0);
  shifted.append(digits_);
  return FromRawReversed(std::move(shifted));
}

bool operator==(const BigInt& a, const BigInt& b) {
  return a.digits_ == b.digits_;
}

bool operator!=(const BigInt& a, const BigInt& b) {
  return !(a == b);
}

bool operator<(const BigInt& a, const BigInt& b) {
  if (a.digits_.size() != b.digits_.size()) {
    return a.digits_.size() < b.digits_.size();
  }
  for (int i = static_cast<int>(a.digits_.size()) - 1; i >= 0; --i) {
    if (a.digits_[i] != b.digits_[i]) {
      return a.digits_[i] < b.digits_[i];
    }
  }
  return false;
}

bool operator>(const BigInt& a, const BigInt& b) {
  return b < a;
}

bool operator<=(const BigInt& a, const BigInt& b) {
  return !(a > b);
}

bool operator>=(const BigInt& a, const BigInt& b) {
  return !(a < b);
}

BigInt& BigInt::operator+=(const BigInt& rhs) {
  const size_t n = digits_.size();
  const size_t m = rhs.digits_.size();
  if (m > n) {
    digits_.append(m - n, 0);
  }
  int carry = 0;
  for (size_t i = 0; i < digits_.size(); ++i) {
    const int sum = digits_[i] + (i < m ? rhs.digits_[i] : 0) + carry;
    carry = sum / 10;
    digits_[i] = static_cast<char>(sum % 10);
  }
  if (carry > 0) {
    digits_.push_back(static_cast<char>(carry));
  }
  return *this;
}

BigInt operator+(const BigInt& lhs, const BigInt& rhs) {
  BigInt temp(lhs);
  temp += rhs;
  return temp;
}

BigInt& BigInt::operator-=(const BigInt& rhs) {
  if (*this < rhs) {
    throw std::underflow_error("Resultado negativo no soportado en BigInt");
  }
  const size_t n = digits_.size();
  const size_t m = rhs.digits_.size();
  int borrow = 0;
  for (size_t i = 0; i < n; ++i) {
    int sub = digits_[i] - (i < m ? rhs.digits_[i] : 0) + borrow;
    if (sub < 0) {
      sub += 10;
      borrow = -1;
    } else {
      borrow = 0;
    }
    digits_[i] = static_cast<char>(sub);
  }
  StripLeadingZeros();
  return *this;
}

BigInt operator-(const BigInt& lhs, const BigInt& rhs) {
  BigInt temp(lhs);
  temp -= rhs;
  return temp;
}

BigInt& BigInt::operator*=(const BigInt& rhs) {
  if (IsZero() || rhs.IsZero()) {
    *this = BigInt();
    return *this;
  }
  const size_t n = digits_.size();
  const size_t m = rhs.digits_.size();
  std::vector<int> products(n + m, 0);

  for (size_t i = 0; i < n; ++i) {
    for (size_t j = 0; j < m; ++j) {
      products[i + j] += digits_[i] * rhs.digits_[j];
    }
  }

  digits_.resize(n + m);
  int carry = 0;
  for (size_t i = 0; i < n + m; ++i) {
    const int sum = products[i] + carry;
    carry = sum / 10;
    digits_[i] = static_cast<char>(sum % 10);
  }
  StripLeadingZeros();
  return *this;
}

BigInt operator*(const BigInt& lhs, const BigInt& rhs) {
  BigInt temp(lhs);
  temp *= rhs;
  return temp;
}

std::ostream& operator<<(std::ostream& out, const BigInt& a) {
  for (int i = static_cast<int>(a.digits_.size()) - 1; i >= 0; --i) {
    out << static_cast<char>(a.digits_[i] + '0');
  }
  return out;
}

std::istream& operator>>(std::istream& in, BigInt& a) {
  std::string s;
  if (in >> s) {
    a = BigInt(s);
  }
  return in;
}

BigInt KaratsubaMultiply(const BigInt& x, const BigInt& y, size_t threshold) {
  if (x.IsZero() || y.IsZero()) {
    return BigInt();
  }

  const size_t max_len = std::max(x.Length(), y.Length());
  if (max_len <= threshold || max_len <= 1) {
    return x * y;
  }

  const size_t half = max_len / 2;

  const std::pair<BigInt, BigInt> split_x = x.SplitAt(half);
  const std::pair<BigInt, BigInt> split_y = y.SplitAt(half);
  const BigInt& x1 = split_x.first;
  const BigInt& x0 = split_x.second;
  const BigInt& y1 = split_y.first;
  const BigInt& y0 = split_y.second;

  const BigInt z2 = KaratsubaMultiply(x1, y1, threshold);
  const BigInt z0 = KaratsubaMultiply(x0, y0, threshold);
  const BigInt z1 = KaratsubaMultiply(x1 + x0, y1 + y0, threshold) - z2 - z0;

  return z2.ShiftLeftBase10(2 * half) + z1.ShiftLeftBase10(half) + z0;
}