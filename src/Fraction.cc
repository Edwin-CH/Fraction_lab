#include "Fraction.h"

#include <cstdlib>
#include <numeric>
#include <stdexcept>

void Fraction::Normalize() {
  // El denominador nunca debe ser negativo: si lo es, se traslada el
  // signo al numerador.
  if (denominator < 0) {
    numerator = -numerator;
    denominator = -denominator;
  }

  if (numerator == 0) {
    denominator = 1;
    return;
  }

  int divisor = std::gcd(std::abs(numerator), denominator);
  numerator /= divisor;
  denominator /= divisor;
}

Fraction::Fraction(int numerator, int denominator)
    : numerator(numerator), denominator(denominator) {
  if (denominator == 0) {
    throw std::invalid_argument("El denominador no puede ser cero");
  }
  Normalize();
}

Fraction::Fraction(int numerator) : numerator(numerator), denominator(1) {}

int Fraction::num() const { return numerator; }
int Fraction::den() const { return denominator; }

Fraction& Fraction::operator+=(const Fraction& other) {
  numerator = numerator * other.denominator + other.numerator * denominator;
  denominator = denominator * other.denominator;
  Normalize();
  return *this;
}

Fraction& Fraction::operator-=(const Fraction& other) {
  numerator = numerator * other.denominator - other.numerator * denominator;
  denominator = denominator * other.denominator;
  Normalize();
  return *this;
}

Fraction operator+(Fraction a, const Fraction& b) {
  a += b;
  return a;
}

Fraction operator-(Fraction a, const Fraction& b) {
  a -= b;
  return a;
}

Fraction operator*(const Fraction& a, const Fraction& b) {
  return Fraction(a.num() * b.num(), a.den() * b.den());
}

Fraction operator/(const Fraction& a, const Fraction& b) {
  if (b.num() == 0) {
    throw std::invalid_argument("No se puede dividir entre una fraccion igual a cero");
  }
  return Fraction(a.num() * b.den(), a.den() * b.num());
}

bool operator==(const Fraction& a, const Fraction& b) {
  // Como ambas fracciones estan siempre normalizadas, comparar
  // numerador y denominador directamente es suficiente.
  return a.num() == b.num() && a.den() == b.den();
}

bool operator!=(const Fraction& a, const Fraction& b) { return !(a == b); }

bool operator<(const Fraction& a, const Fraction& b) {
  // Producto cruzado: a/b < c/d  <=>  a*d < c*b (valido porque b.den()
  // y d.den() son siempre positivos tras Normalize()).
  return a.num() * b.den() < b.num() * a.den();
}

bool operator<=(const Fraction& a, const Fraction& b) {
  return a < b || a == b;
}

bool operator>(const Fraction& a, const Fraction& b) { return b < a; }

bool operator>=(const Fraction& a, const Fraction& b) {
  return b < a || a == b;
}

std::ostream& operator<<(std::ostream& os, const Fraction& f) {
  os << f.num() << '/' << f.den();
  return os;
}

std::istream& operator>>(std::istream& is, Fraction& f) {
  int numerator = 0;
  int denominator = 0;
  char separator = '\0';

  // Se lee primero en variables locales; solo si todo el formato
  // "numerador/denominador" es valido se actualiza f.
  if (!(is >> numerator)) {
    is.setstate(std::ios::failbit);
    return is;
  }

  if (!(is.get(separator)) || separator != '/') {
    is.setstate(std::ios::failbit);
    return is;
  }

  if (!(is >> denominator)) {
    is.setstate(std::ios::failbit);
    return is;
  }

  if (denominator == 0) {
    is.setstate(std::ios::failbit);
    return is;
  }

  f = Fraction(numerator, denominator);
  return is;
}
