# Practica de laboratorio: Sobrecarga de operadores en C++ — Clase Fraction

## Compilacion y ejecucion

```
make        # compila el proyecto
make run    # compila (si hace falta) y ejecuta las pruebas
make clean  # elimina el binario generado
```

## Preguntas conceptuales

**1. ¿Por que operator+= se implementa naturalmente como funcion miembro?**

Porque `operator+=` modifica el objeto que esta a la izquierda del operador.
La expresion `a += b` se interpreta como `a.operator+=(b)`, es decir, el
objeto `a` es el receptor de la llamada y el que cambia su estado interno.
Ese acceso directo y natural al estado privado del objeto izquierdo es lo
que hace conveniente implementarlo como metodo de la clase.

**2. ¿Por que operator+ puede implementarse como funcion no miembro?**

Porque `operator+` no modifica ninguno de sus dos operandos: crea y
devuelve una fraccion nueva. Al no necesitar privilegios especiales sobre
un objeto en particular (ambos operandos participan de forma simetrica),
no hay razon para atarlo a la clase como metodo. Ademas, implementarlo
como funcion no miembro permite que funcione igual aunque el operando
izquierdo requiera una conversion implicita, algo que un operador miembro
no permite.

**3. ¿Por que operator<< debe implementarse como funcion no miembro?**

Porque el operando izquierdo de `std::cout << f` no es un objeto
`Fraction`, sino un `std::ostream`. Un operador miembro siempre se define
dentro de la clase del operando izquierdo; como `Fraction` no es el
operando izquierdo en esta expresion, `operator<<` no puede ser miembro
de `Fraction` y debe implementarse como funcion libre.

**4. ¿Que significa que un metodo sea const?**

Que el metodo no modifica el estado del objeto sobre el que se invoca.
El compilador impide, dentro de un metodo `const`, cualquier asignacion a
los atributos del objeto (salvo que sean `mutable`) y garantiza que el
metodo puede llamarse tambien sobre objetos y referencias `const`.

**5. ¿Que invariante debe mantener la clase Fraction?**

Que `denominator != 0` en todo momento. En esta implementacion se
mantiene ademas un invariante mas fuerte: la fraccion siempre esta
normalizada (denominador positivo y `numerator`/`denominator` reducidos a
su minima expresion), lo que simplifica la comparacion de fracciones
equivalentes.

**6. ¿Que debe ocurrir si se intenta construir una fraccion con
denominador cero?**

La construccion debe rechazarse. En esta implementacion, el constructor
`Fraction(int numerator, int denominator)` lanza una excepcion
`std::invalid_argument` cuando `denominator == 0`, evitando que se llegue
a crear un objeto en estado invalido.

**7. ¿Por que operator>> no debe modificar el objeto si la entrada es
invalida?**

Porque el objeto pasado por referencia podria estar siendo usado en el
resto del programa, y dejarlo en un estado inconsistente (por ejemplo,
con denominador cero) rompe el invariante de la clase y puede provocar
errores en operaciones posteriores. Por eso `operator>>` primero lee los
datos en variables locales y solo si son validos construye una nueva
`Fraction` y la asigna al objeto; si la entrada es invalida, marca el
flujo con `failbit` y deja el objeto original sin cambios.
