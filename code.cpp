#pragma once
#ifndef SJTU_BIGINTEGER
#define SJTU_BIGINTEGER

// Integer 1:
// Implement a signed big integer class that only needs to support simple addition and subtraction

// Integer 2:
// Implement a signed big integer class that supports addition, subtraction, multiplication, and division, and overload related operators

// Do not use any header files other than the following
#include <complex>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>
#include <utility>
#include <string>

// Do not use "using namespace std;"

namespace sjtu {
class int2048 {
  std::vector<long long> digits;
  int sign; // 1 for positive, -1 for negative, 0 for zero
  static const long long BASE = 1000000000;
  static const int BASE_DIGITS = 9;

  void trim();
  int compare_abs(const int2048 &) const;
  static void fft(std::vector<std::complex<double>> &a, bool invert);
  int2048 &mul_long(long long v);
  friend std::pair<int2048, int2048> div_abs(int2048 a, const int2048 &b);

public:
  // Constructors
  int2048();
  int2048(long long);
  int2048(const std::string &);
  int2048(const int2048 &);

  // The parameter types of the following functions are for reference only, you can choose to use constant references or not
  // If needed, you can add other required functions yourself
  // ===================================
  // Integer1
  // ===================================

  // Read a big integer
  void read(const std::string &);
  // Output the stored big integer, no need for newline
  void print();

  // Add a big integer
  int2048 &add(const int2048 &);
  // Return the sum of two big integers
  friend int2048 add(int2048, const int2048 &);

  // Subtract a big integer
  int2048 &minus(const int2048 &);
  // Return the difference of two big integers
  friend int2048 minus(int2048, const int2048 &);

  // ===================================
  // Integer2
  // ===================================

  int2048 operator+() const;
  int2048 operator-() const;

  int2048 &operator=(const int2048 &);

  int2048 &operator+=(const int2048 &);
  friend int2048 operator+(int2048, const int2048 &);

  int2048 &operator-=(const int2048 &);
  friend int2048 operator-(int2048, const int2048 &);

  int2048 &operator*=(const int2048 &);
  friend int2048 operator*(int2048, const int2048 &);

  int2048 &operator/=(const int2048 &);
  friend int2048 operator/(int2048, const int2048 &);

  int2048 &operator%=(const int2048 &);
  friend int2048 operator%(int2048, const int2048 &);

  friend std::istream &operator>>(std::istream &, int2048 &);
  friend std::ostream &operator<<(std::ostream &, const int2048 &);

  friend bool operator==(const int2048 &, const int2048 &);
  friend bool operator!=(const int2048 &, const int2048 &);
  friend bool operator<(const int2048 &, const int2048 &);
  friend bool operator>(const int2048 &, const int2048 &);
  friend bool operator<=(const int2048 &, const int2048 &);
  friend bool operator>=(const int2048 &, const int2048 &);
};

int2048 add(int2048, const int2048 &);
int2048 minus(int2048, const int2048 &);
} // namespace sjtu

#endif

namespace sjtu {

int2048::int2048() : sign(0) {}

int2048::int2048(long long v) {
  if (v == 0) {
    sign = 0;
  } else {
    if (v > 0)
      sign = 1;
    else {
      sign = -1;
      v = -v;
    }
    while (v > 0) {
      digits.push_back(v % BASE);
      v /= BASE;
    }
  }
}

int2048::int2048(const std::string &s) { read(s); }

int2048::int2048(const int2048 &other) : digits(other.digits), sign(other.sign) {}

void int2048::read(const std::string &s) {
  digits.clear();
  if (s.empty() || s == "0") {
    sign = 0;
    return;
  }
  int start = 0;
  if (s[0] == '-') {
    sign = -1;
    start = 1;
  } else {
    sign = 1;
    if (s[0] == '+')
      start = 1;
  }
  for (int i = s.size() - 1; i >= start; i -= BASE_DIGITS) {
    long long x = 0;
    long long p = 1;
    for (int j = 0; j < BASE_DIGITS && i - j >= start; j++) {
      x += (s[i - j] - '0') * p;
      p *= 10;
    }
    digits.push_back(x);
  }
  trim();
}

void int2048::print() {
  if (sign == 0) {
    std::printf("0");
    return;
  }
  if (sign == -1)
    std::printf("-");
  std::printf("%lld", digits.back());
  for (int i = (int)digits.size() - 2; i >= 0; i--) {
    std::printf("%09lld", digits[i]);
  }
}

void int2048::trim() {
  while (!digits.empty() && digits.back() == 0)
    digits.pop_back();
  if (digits.empty())
    sign = 0;
}

int int2048::compare_abs(const int2048 &other) const {
  if (digits.size() != other.digits.size())
    return digits.size() < other.digits.size() ? -1 : 1;
  for (int i = (int)digits.size() - 1; i >= 0; i--) {
    if (digits[i] != other.digits[i])
      return digits[i] < other.digits[i] ? -1 : 1;
  }
  return 0;
}

int2048 &int2048::operator=(const int2048 &other) {
  if (this == &other)
    return *this;
  digits = other.digits;
  sign = other.sign;
  return *this;
}

int2048 &int2048::add(const int2048 &other) {
  if (other.sign == 0)
    return *this;
  if (sign == 0) {
    *this = other;
    return *this;
  }
  if (sign == other.sign) {
    int n = std::max(digits.size(), other.digits.size());
    long long carry = 0;
    for (int i = 0; i < n || carry; i++) {
      if (i == digits.size())
        digits.push_back(0);
      long long cur = digits[i] + carry + (i < other.digits.size() ? other.digits[i] : 0);
      digits[i] = cur % BASE;
      carry = cur / BASE;
    }
    return *this;
  }
  // Different signs: a + b = a - (-b)
  int cmp = compare_abs(other);
  if (cmp == 0) {
    sign = 0;
    digits.clear();
    return *this;
  }
  if (cmp > 0) {
    // |a| > |b|, result sign is sign of a
    long long borrow = 0;
    for (int i = 0; i < digits.size(); i++) {
      long long sub = (i < other.digits.size() ? other.digits[i] : 0) + borrow;
      if (digits[i] < sub) {
        digits[i] = digits[i] + BASE - sub;
        borrow = 1;
      } else {
        digits[i] -= sub;
        borrow = 0;
      }
    }
    trim();
    return *this;
  } else {
    // |a| < |b|, result sign is sign of b
    int2048 res = other;
    long long borrow = 0;
    for (int i = 0; i < res.digits.size(); i++) {
      long long sub = (i < digits.size() ? digits[i] : 0) + borrow;
      if (res.digits[i] < sub) {
        res.digits[i] = res.digits[i] + BASE - sub;
        borrow = 1;
      } else {
        res.digits[i] -= sub;
        borrow = 0;
      }
    }
    res.trim();
    *this = res;
    return *this;
  }
}

int2048 add(int2048 a, const int2048 &b) {
  a.add(b);
  return a;
}

int2048 &int2048::minus(const int2048 &other) {
  if (other.sign == 0)
    return *this;
  if (sign == 0) {
    *this = other;
    sign = -other.sign;
    return *this;
  }
  if (sign != other.sign) {
    // a - b = a + (-b), signs will be same
    int n = std::max(digits.size(), other.digits.size());
    long long carry = 0;
    for (int i = 0; i < n || carry; i++) {
      if (i == digits.size())
        digits.push_back(0);
      long long cur = digits[i] + carry + (i < other.digits.size() ? other.digits[i] : 0);
      digits[i] = cur % BASE;
      carry = cur / BASE;
    }
    return *this;
  }
  // Same signs: a - b
  int cmp = compare_abs(other);
  if (cmp == 0) {
    sign = 0;
    digits.clear();
    return *this;
  }
  if (cmp > 0) {
    // |a| > |b|, result sign is sign of a
    long long borrow = 0;
    for (int i = 0; i < digits.size(); i++) {
      long long sub = (i < other.digits.size() ? other.digits[i] : 0) + borrow;
      if (digits[i] < sub) {
        digits[i] = digits[i] + BASE - sub;
        borrow = 1;
      } else {
        digits[i] -= sub;
        borrow = 0;
      }
    }
    trim();
    return *this;
  } else {
    // |a| < |b|, result sign is -sign of a
    int2048 res = other;
    long long borrow = 0;
    for (int i = 0; i < res.digits.size(); i++) {
      long long sub = (i < digits.size() ? digits[i] : 0) + borrow;
      if (res.digits[i] < sub) {
        res.digits[i] = res.digits[i] + BASE - sub;
        borrow = 1;
      } else {
        res.digits[i] -= sub;
        borrow = 0;
      }
    }
    res.trim();
    res.sign = -sign;
    *this = res;
    return *this;
  }
}

int2048 minus(int2048 a, const int2048 &b) {
  a.minus(b);
  return a;
}

int2048 int2048::operator+() const { return *this; }
int2048 int2048::operator-() const {
  int2048 res = *this;
  if (res.sign != 0)
    res.sign = -res.sign;
  return res;
}

int2048 &int2048::operator+=(const int2048 &other) { return add(other); }
int2048 operator+(int2048 a, const int2048 &b) { return a += b; }

int2048 &int2048::operator-=(const int2048 &other) { return minus(other); }
int2048 operator-(int2048 a, const int2048 &b) { return a -= b; }

void int2048::fft(std::vector<std::complex<double>> &a, bool invert) {
  int n = a.size();
  for (int i = 1, j = 0; i < n; i++) {
    int bit = n >> 1;
    for (; j & bit; bit >>= 1)
      j ^= bit;
    j ^= bit;
    if (i < j)
      std::swap(a[i], a[j]);
  }
  for (int len = 2; len <= n; len <<= 1) {
    double ang = 2 * std::acos(-1.0) / len * (invert ? -1 : 1);
    std::complex<double> wlen(cos(ang), sin(ang));
    for (int i = 0; i < n; i += len) {
      std::complex<double> w(1);
      for (int j = 0; j < len / 2; j++) {
        std::complex<double> u = a[i + j], v = a[i + j + len / 2] * w;
        a[i + j] = u + v;
        a[i + j + len / 2] = u - v;
        w *= wlen;
      }
    }
  }
  if (invert) {
    for (std::complex<double> &x : a)
      x /= n;
  }
}

int2048 &int2048::mul_long(long long v) {
  if (v == 0) {
    sign = 0;
    digits.clear();
    return *this;
  }
  if (v < 0) {
    sign = -sign;
    v = -v;
  }
  long long carry = 0;
  for (int i = 0; i < digits.size() || carry; i++) {
    if (i == digits.size())
      digits.push_back(0);
    long long cur = digits[i] * v + carry;
    digits[i] = cur % BASE;
    carry = cur / BASE;
  }
  trim();
  return *this;
}

std::pair<int2048, int2048> div_abs(int2048 a, const int2048 &b) {
  if (a.compare_abs(b) < 0)
    return {int2048(0), a};
  int2048 q, r;
  q.digits.resize(a.digits.size());
  q.sign = 1;
  for (int i = (int)a.digits.size() - 1; i >= 0; i--) {
    r.mul_long(int2048::BASE);
    r.add(a.digits[i]);
    long long low = 0, high = int2048::BASE - 1, best = 0;
    while (low <= high) {
      long long mid = low + (high - low) / 2;
      int2048 tmp = b;
      tmp.sign = 1;
      tmp.mul_long(mid);
      if (r.compare_abs(tmp) >= 0) {
        best = mid;
        low = mid + 1;
      } else {
        high = mid - 1;
      }
    }
    q.digits[i] = best;
    int2048 tmp = b;
    tmp.sign = 1;
    tmp.mul_long(best);
    r.minus(tmp);
  }
  q.trim();
  r.trim();
  return {q, r};
}

int2048 &int2048::operator*=(const int2048 &other) {
  if (sign == 0 || other.sign == 0) {
    sign = 0;
    digits.clear();
    return *this;
  }
  int res_sign = sign * other.sign;
  
  // Use FFT for large numbers
  if (digits.size() + other.digits.size() > 100) {
    const int FFT_BASE = 1000;
    const int FFT_BASE_DIGITS = 3;
    auto to_fft_base = [&](const int2048 &num) {
      std::vector<double> res;
      for (long long d : num.digits) {
        for (int i = 0; i < 3; i++) {
          res.push_back(d % FFT_BASE);
          d /= FFT_BASE;
        }
      }
      while (!res.empty() && res.back() == 0) res.pop_back();
      return res;
    };

    std::vector<double> fa_d = to_fft_base(*this);
    std::vector<double> fb_d = to_fft_base(other);
    
    int n = 1;
    while (n < fa_d.size() + fb_d.size()) n <<= 1;
    std::vector<std::complex<double>> fa(n), fb(n);
    for (int i = 0; i < fa_d.size(); i++) fa[i] = fa_d[i];
    for (int i = 0; i < fb_d.size(); i++) fb[i] = fb_d[i];
    
    fft(fa, false);
    fft(fb, false);
    for (int i = 0; i < n; i++) fa[i] *= fb[i];
    fft(fa, true);
    
    std::vector<long long> res_digits;
    long long carry = 0;
    for (int i = 0; i < n || carry; i++) {
      long long cur = carry + (i < n ? (long long)(fa[i].real() + 0.5) : 0);
      res_digits.push_back(cur % FFT_BASE);
      carry = cur / FFT_BASE;
    }
    
    // Convert back to BASE 10^9
    digits.clear();
    for (int i = 0; i < res_digits.size(); i += 3) {
      long long val = 0;
      long long p = 1;
      for (int j = 0; j < 3 && i + j < res_digits.size(); j++) {
        val += res_digits[i + j] * p;
        p *= FFT_BASE;
      }
      digits.push_back(val);
    }
  } else {
    // Standard multiplication
    std::vector<long long> res_digits(digits.size() + other.digits.size(), 0);
    for (int i = 0; i < digits.size(); i++) {
      long long carry = 0;
      for (int j = 0; j < other.digits.size() || carry; j++) {
        long long cur = res_digits[i + j] +
                        digits[i] * (j < other.digits.size() ? other.digits[j] : 0) + carry;
        res_digits[i + j] = cur % BASE;
        carry = cur / BASE;
      }
    }
    digits = res_digits;
  }
  sign = res_sign;
  trim();
  return *this;
}
int2048 operator*(int2048 a, const int2048 &b) { return a *= b; }

bool operator==(const int2048 &a, const int2048 &b) {
  return a.sign == b.sign && a.digits == b.digits;
}
bool operator!=(const int2048 &a, const int2048 &b) { return !(a == b); }
bool operator<(const int2048 &a, const int2048 &b) {
  if (a.sign != b.sign)
    return a.sign < b.sign;
  if (a.sign == 0)
    return false;
  if (a.sign == 1)
    return a.compare_abs(b) < 0;
  return a.compare_abs(b) > 0;
}
bool operator>(const int2048 &a, const int2048 &b) { return b < a; }
bool operator<=(const int2048 &a, const int2048 &b) { return !(a > b); }
bool operator>=(const int2048 &a, const int2048 &b) { return !(a < b); }

std::istream &operator>>(std::istream &is, int2048 &a) {
  std::string s;
  if (is >> s)
    a.read(s);
  return is;
}
std::ostream &operator<<(std::ostream &os, const int2048 &a) {
  if (a.sign == 0) {
    os << "0";
    return os;
  }
  if (a.sign == -1)
    os << "-";
  os << a.digits.back();
  for (int i = (int)a.digits.size() - 2; i >= 0; i--) {
    os.width(9);
    os.fill('0');
    os << a.digits[i];
  }
  return os;
}

int2048 &int2048::operator/=(const int2048 &other) {
  int s1 = sign, s2 = other.sign;
  auto res = div_abs(*this, other);
  int2048 q = res.first, r = res.second;
  if (s1 == 0) {
    *this = 0;
  } else if (s1 * s2 > 0) {
    *this = q;
  } else {
    if (r.sign == 0) {
      *this = q;
      sign = -1;
    } else {
      *this = q;
      add(1);
      sign = -1;
    }
  }
  return *this;
}
int2048 operator/(int2048 a, const int2048 &b) { return a /= b; }

int2048 &int2048::operator%=(const int2048 &other) {
  int2048 q = *this / other;
  *this -= q * other;
  return *this;
}
int2048 operator%(int2048 a, const int2048 &b) { return a %= b; }


} // namespace sjtu
