#include <iostream>
#include <sstream>

#include "Fraction.h"

namespace {

int total_tests = 0;
int failed_tests = 0;

void Check(bool condition, const std::string& description) {
  ++total_tests;
  if (condition) {
    std::cout << "[PASS] " << description << '\n';
  } else {
    ++failed_tests;
    std::cout << "[FAIL] " << description << '\n';
  }
}

void TestConstruccion() {
  Fraction a(1, 2);
  Fraction b(5);
  Check(a == Fraction(1, 2), "Construccion: a == 1/2");
  Check(b == Fraction(5, 1), "Construccion: b == 5/1");
}

void TestSuma() {
  Fraction a(1, 2);
  Fraction b(1, 3);
  Fraction c = a + b;
  Check(c == Fraction(5, 6), "Suma: 1/2 + 1/3 == 5/6");

  Fraction d(1, 2);
  d += Fraction(1, 3);
  Check(d == Fraction(5, 6), "Suma con operator+=: a += b == 5/6");
}

void TestResta() {
  Fraction a(3, 4);
  Fraction b(1, 4);
  Fraction c = a - b;
  Check(c == Fraction(1, 2), "Resta: 3/4 - 1/4 == 1/2");
}

void TestMultiplicacion() {
  Fraction a(2, 3);
  Fraction b(3, 5);
  Fraction c = a * b;
  Check(c == Fraction(2, 5), "Multiplicacion: 2/3 * 3/5 == 2/5");
}

void TestDivision() {
  Fraction a(2, 3);
  Fraction b(4, 5);
  Fraction c = a / b;
  Check(c == Fraction(5, 6), "Division: 2/3 / 4/5 == 5/6");
}

void TestComparacion() {
  Fraction a(1, 2);
  Fraction b(2, 4);
  Fraction c(3, 4);
  Check(a == b, "Comparacion: 1/2 == 2/4");
  Check(a < c, "Comparacion: 1/2 < 3/4");
  Check(c > a, "Comparacion: 3/4 > 1/2");
  Check(a != c, "Comparacion: 1/2 != 3/4");
  Check(a <= b, "Comparacion: 1/2 <= 2/4");
  Check(c >= a, "Comparacion: 3/4 >= 1/2");
}

void TestSalida() {
  Fraction a(3, 4);
  std::ostringstream oss;
  oss << a;
  Check(oss.str() == "3/4", "Salida: operator<< produce \"3/4\"");
}

void TestEntradaValida() {
  std::istringstream iss("7/8");
  Fraction f(0, 1);
  iss >> f;
  Check(!iss.fail(), "Entrada valida: la lectura no falla");
  Check(f == Fraction(7, 8), "Entrada valida: f == 7/8");
}

void TestEntradaInvalida() {
  std::istringstream iss("3/0");
  Fraction f(1, 1);
  iss >> f;
  Check(iss.fail(), "Entrada invalida: la lectura falla con 3/0");
  Check(f.den() != 0, "Entrada invalida: f no queda con denominador cero");
  Check(f == Fraction(1, 1), "Entrada invalida: f conserva su valor original");
}

void TestDenominadorCero() {
  bool lanzo_excepcion = false;
  try {
    Fraction invalida(1, 0);
  } catch (const std::invalid_argument&) {
    lanzo_excepcion = true;
  }
  Check(lanzo_excepcion,
        "Construccion invalida: denominador 0 lanza std::invalid_argument");
}

}  // namespace

int main() {
  TestConstruccion();
  TestSuma();
  TestResta();
  TestMultiplicacion();
  TestDivision();
  TestComparacion();
  TestSalida();
  TestEntradaValida();
  TestEntradaInvalida();
  TestDenominadorCero();

  std::cout << '\n' << (total_tests - failed_tests) << "/" << total_tests
            << " pruebas pasaron.\n";

  return failed_tests == 0 ? 0 : 1;
}
