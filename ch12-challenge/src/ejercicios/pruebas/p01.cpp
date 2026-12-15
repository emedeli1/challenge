// Pruebas del ejercicio 1: una curva sin tramo (curve_value)
#include <ejercicios/pruebas/prueba.hpp>

int main() {
   Prueba t{ "Ejercicio 1: una curva sin tramo" };
   using enum CurveKind;

   t.p(1, "lo normal");
   {
      Curve const up{ Linear, 0, 0, 100, 100 };
      t.expect("lineal, de 0 a 100: en el principio", curve_value(up, 0), 0);
      t.expect("... en la mitad", curve_value(up, 50), 50);
      t.expect("... en el final", curve_value(up, 100), 100);
      t.expect("... en una cuarta parte", curve_value(up, 25), 25);
      Curve const down{ Linear, 80, 100, 420, 0 };
      t.expect("lineal que baja: en x0 vale y0", curve_value(down, 80), 100);
      t.expect("... en la mitad del camino", curve_value(down, 250), 50);
      t.expect("... en x1 vale y1", curve_value(down, 420), 0);
      Curve const bend{ Quadratic, 0, 0, 100, 100 };
      t.expect("cuadrática: a la mitad del camino vale una cuarta parte"
             , curve_value(bend, 50), 25);
      t.expect("... al 10%, un 1%", curve_value(bend, 10), 1);
      Curve const step{ Step, 40, 0, 0, 100 };
      t.expect("escalón: antes de x0, y0", curve_value(step, 39), 0);
      t.expect("... en x0, y1", curve_value(step, 40), 100);
      t.expect("... después, y1", curve_value(step, 500), 100);
   }

   t.p(2, "los límites");
   {
      Curve const up{ Linear, 10, 20, 30, 80 };
      t.expect("antes de x0, la curva es plana: y0", curve_value(up, -5), 20);
      t.expect("... después de x1, también: y1", curve_value(up, 99), 80);
      Curve const flat{ Linear, 50, 10, 50, 90 };
      t.expect("sin tramo (x0 igual que x1) es un escalón: antes de x0, y0"
             , curve_value(flat, 49), 10);
      t.expect("... en x0, y1", curve_value(flat, 50), 90);
      t.expect("... después de x0, y1", curve_value(flat, 60), 90);
      Curve const qflat{ Quadratic, 7, 33, 7, 99 };
      t.expect("la cuadrática sin tramo también: antes de x0, y0", curve_value(qflat, 6), 33);
      t.expect("... y desde x0, y1", curve_value(qflat, 7), 99);
      Curve const third{ Linear, 0, 100, 3, 0 };
      t.expect("con enteros, de izquierda a derecha: 100 + (-100 * 1) / 3 = 67"
             , curve_value(third, 1), 67);
      Curve const qdown{ Quadratic, 0, 100, 10, 0 };
      t.expect("cuadrática que baja: 100 + (-100 * 5 * 5) / 100 = 75"
             , curve_value(qdown, 5), 75);
      Curve const step{ Step, 40, 5, 999, 77 };
      t.expect("el escalón no usa x1: antes, y0", curve_value(step, 39), 5);
      t.expect("... y desde x0, y1", curve_value(step, 40), 77);
   }
}
