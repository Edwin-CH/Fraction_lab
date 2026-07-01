#ifndef FRACTION_H
#define FRACTION_H

#include <iostream>

// Clase que representa una fraccion racional (numerator / denominator).
// Invariante: denominator != 0. Ademas, la fraccion se mantiene siempre
// normalizada: el denominador es positivo y numerator/denominator estan
// reducidos a su minima expresion (mcd(|numerator|, denominator) == 1).
class Fraction {
 private:
  int numerator;
  int denominator;

  // Reduce la fraccion a su forma normalizada (denominador positivo,
  // fraccion simplificada). Se usa internamente tras cada operacion.
  void Normalize();

 public:
  // Construye numerator/denominator. Lanza std::invalid_argument si
  // denominator == 0.
  Fraction(int numerator, int denominator);

  // Construye una fraccion entera equivalente a numerator/1.
  // explicit evita conversiones implicitas accidentales desde int.
  explicit Fraction(int numerator);

  int num() const;
  int den() const;

  // Operadores compuestos: modifican el objeto izquierdo (*this),
  // por eso se implementan como funciones miembro.
  Fraction& operator+=(const Fraction& other);
  Fraction& operator-=(const Fraction& other);
};

// Operadores aritmeticos: no modifican sus operandos, se implementan
// como funciones no miembro y reutilizan los operadores compuestos.
Fraction operator+(Fraction a, const Fraction& b);
Fraction operator-(Fraction a, const Fraction& b);
Fraction operator*(const Fraction& a, const Fraction& b);
Fraction operator/(const Fraction& a, const Fraction& b);

// Operadores de comparacion.
bool operator==(const Fraction& a, const Fraction& b);
bool operator!=(const Fraction& a, const Fraction& b);
bool operator<(const Fraction& a, const Fraction& b);
bool operator<=(const Fraction& a, const Fraction& b);
bool operator>(const Fraction& a, const Fraction& b);
bool operator>=(const Fraction& a, const Fraction& b);

// Entrada/salida. Se implementan como funciones no miembro porque el
// operando izquierdo (std::ostream / std::istream) no es un Fraction.
std::ostream& operator<<(std::ostream& os, const Fraction& f);
std::istream& operator>>(std::istream& is, Fraction& f);

#endif  // FRACTION_H
