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
#include <iomanip>
#include <stdexcept>
#include <utility>
#include <vector>

namespace {

constexpr uint32_t kPow10[10] = {
    1U,         10U,        100U,        1000U,        10000U,
    100000U,    1000000U,   10000000U,   100000000U,   1000000000U};

}  // namespace

BigInt::BigInt(uint64_t n) {
  do {
    blocks_.push_back(static_cast<uint32_t>(n % kBase));
    n /= kBase;
  } while (n > 0);
}

BigInt::BigInt(const std::string& s) {
  if (s.empty()) {
    throw std::invalid_argument("Cadena vacía no válida para BigInt");
  }
  for (unsigned char ch : s) {
    if (!std::isdigit(ch)) {
      throw std::invalid_argument("Carácter no numérico en BigInt");
    }
  }

  blocks_.reserve((s.size() + kBaseDigits - 1) / kBaseDigits);
  for (int end = static_cast<int>(s.size()); end > 0; end -= static_cast<int>(kBaseDigits)) {
    const int start = std::max(0, end - static_cast<int>(kBaseDigits));
    uint32_t block = 0;
    for (int i = start; i < end; ++i) {
      block = block * 10U + static_cast<uint32_t>(s[i] - '0');
    }
    blocks_.push_back(block);
  }
  StripLeadingZeros();
}

BigInt::BigInt(const char* s) : BigInt(std::string(s)) {}

BigInt BigInt::FromBlocks(std::vector<uint32_t> blocks) {
  BigInt res;
  if (blocks.empty()) {
    res.blocks_ = {0U};
  } else {
    res.blocks_ = std::move(blocks);
    res.StripLeadingZeros();
  }
  return res;
}

void BigInt::StripLeadingZeros() {
  while (blocks_.size() > 1 && blocks_.back() == 0U) {
    blocks_.pop_back();
  }
}

size_t BigInt::Length() const {
  if (IsZero()) {
    return 1;
  }
  size_t digits = (blocks_.size() - 1) * kBaseDigits;
  uint32_t top = blocks_.back();
  while (top > 0) {
    ++digits;
    top /= 10U;
  }
  return digits;
}

std::pair<BigInt, BigInt> BigInt::SplitAt(size_t pos) const {
  if (pos == 0) {
    return {*this, BigInt()};
  }
  if (pos >= Length()) {
    return {BigInt(), *this};
  }

  const size_t block_idx = pos / kBaseDigits;
  const size_t rem = pos % kBaseDigits;

  if (rem == 0) {
    std::vector<uint32_t> low_blocks(blocks_.begin(), blocks_.begin() + block_idx);
    std::vector<uint32_t> high_blocks(blocks_.begin() + block_idx, blocks_.end());
    return {FromBlocks(std::move(high_blocks)), FromBlocks(std::move(low_blocks))};
  }

  const uint32_t div = kPow10[rem];
  const uint32_t mul = kPow10[kBaseDigits - rem];

  std::vector<uint32_t> low_blocks(blocks_.begin(), blocks_.begin() + block_idx + 1);
  low_blocks[block_idx] %= div;

  std::vector<uint32_t> high_blocks;
  high_blocks.reserve(blocks_.size() - block_idx);
  for (size_t i = block_idx; i < blocks_.size(); ++i) {
    uint32_t val = blocks_[i] / div;
    if (i + 1 < blocks_.size()) {
      val += (blocks_[i + 1] % div) * mul;
    }
    high_blocks.push_back(val);
  }

  return {FromBlocks(std::move(high_blocks)), FromBlocks(std::move(low_blocks))};
}

BigInt BigInt::ShiftLeftBase10(size_t shift) const {
  if (IsZero() || shift == 0) {
    return *this;
  }

  const size_t block_shift = shift / kBaseDigits;
  const size_t rem = shift % kBaseDigits;

  std::vector<uint32_t> result(block_shift, 0U);
  if (rem == 0) {
    result.insert(result.end(), blocks_.begin(), blocks_.end());
    return FromBlocks(std::move(result));
  }

  const uint32_t mul = kPow10[rem];
  const uint32_t div = kPow10[kBaseDigits - rem];
  uint32_t carry = 0;

  result.reserve(block_shift + blocks_.size() + 1);
  for (uint32_t block : blocks_) {
    const uint64_t val = static_cast<uint64_t>(block) * mul + carry;
    result.push_back(static_cast<uint32_t>(val % kBase));
    carry = static_cast<uint32_t>(val / kBase);
    (void)div;
  }
  if (carry > 0) {
    result.push_back(carry);
  }

  return FromBlocks(std::move(result));
}

bool operator==(const BigInt& a, const BigInt& b) {
  return a.blocks_ == b.blocks_;
}

bool operator!=(const BigInt& a, const BigInt& b) {
  return !(a == b);
}

bool operator<(const BigInt& a, const BigInt& b) {
  if (a.blocks_.size() != b.blocks_.size()) {
    return a.blocks_.size() < b.blocks_.size();
  }
  for (int i = static_cast<int>(a.blocks_.size()) - 1; i >= 0; --i) {
    if (a.blocks_[i] != b.blocks_[i]) {
      return a.blocks_[i] < b.blocks_[i];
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
  const size_t n = blocks_.size();
  const size_t m = rhs.blocks_.size();
  if (m > n) {
    blocks_.resize(m, 0U);
  }
  uint64_t carry = 0;
  for (size_t i = 0; i < blocks_.size(); ++i) {
    const uint64_t sum = static_cast<uint64_t>(blocks_[i]) + (i < m ? rhs.blocks_[i] : 0U) + carry;
    blocks_[i] = static_cast<uint32_t>(sum % kBase);
    carry = sum / kBase;
  }
  if (carry > 0) {
    blocks_.push_back(static_cast<uint32_t>(carry));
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
  const size_t n = blocks_.size();
  const size_t m = rhs.blocks_.size();
  int64_t borrow = 0;
  for (size_t i = 0; i < n; ++i) {
    int64_t sub = static_cast<int64_t>(blocks_[i]) - (i < m ? static_cast<int64_t>(rhs.blocks_[i]) : 0) + borrow;
    if (sub < 0) {
      sub += kBase;
      borrow = -1;
    } else {
      borrow = 0;
    }
    blocks_[i] = static_cast<uint32_t>(sub);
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
  const size_t n = blocks_.size();
  const size_t m = rhs.blocks_.size();
  std::vector<uint64_t> products(n + m, 0ULL);

  for (size_t i = 0; i < n; ++i) {
    uint64_t carry = 0;
    const uint64_t a_i = blocks_[i];
    for (size_t j = 0; j < m; ++j) {
      const uint64_t cur = products[i + j] + a_i * rhs.blocks_[j] + carry;
      products[i + j] = cur % kBase;
      carry = cur / kBase;
    }
    products[i + m] += carry;
  }

  blocks_.resize(n + m);
  uint64_t carry = 0;
  for (size_t i = 0; i < n + m; ++i) {
    const uint64_t cur = products[i] + carry;
    blocks_[i] = static_cast<uint32_t>(cur % kBase);
    carry = cur / kBase;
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
  const int top = static_cast<int>(a.blocks_.size()) - 1;
  out << a.blocks_[top];

  const char prev_fill = out.fill('0');
  for (int i = top - 1; i >= 0; --i) {
    out << std::setw(static_cast<int>(BigInt::kBaseDigits)) << a.blocks_[i];
  }
  out.fill(prev_fill);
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

  const size_t effective_threshold = std::max(threshold, BigInt::kBaseDigits);
  const size_t max_len = std::max(x.Length(), y.Length());
  if (max_len <= effective_threshold) {
    return x * y;
  }

  size_t half = max_len / 2;
  if (half >= BigInt::kBaseDigits) {
    half = (half / BigInt::kBaseDigits) * BigInt::kBaseDigits;
  }

  const std::pair<BigInt, BigInt> split_x = x.SplitAt(half);
  const std::pair<BigInt, BigInt> split_y = y.SplitAt(half);
  const BigInt& x1 = split_x.first;
  const BigInt& x0 = split_x.second;
  const BigInt& y1 = split_y.first;
  const BigInt& y0 = split_y.second;

  const BigInt z2 = KaratsubaMultiply(x1, y1, effective_threshold);
  const BigInt z0 = KaratsubaMultiply(x0, y0, effective_threshold);
  const BigInt z1 = KaratsubaMultiply(x1 + x0, y1 + y0, effective_threshold) - z2 - z0;

  return z2.ShiftLeftBase10(2 * half) + z1.ShiftLeftBase10(half) + z0;
}