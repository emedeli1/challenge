// Pruebas del ejercicio 7: a la inversa, una lista que crece (mine::NameList)
#include <ejercicios/pruebas/prueba.hpp>
#include <ejercicios/ej07.hpp>

int main() {
   Prueba t{ "Ejercicio 7: a la inversa, una lista que crece" };

   t.p(1, "lo normal");
   {
      mine::NameList list;
      t.expect("una lista nueva está vacía", list.size(), std::size_t{ 0 });
      t.expect("... y no tiene a nadie", list.contains("Ana"), false);
      t.expect_true("añadir «Ana»", list.add("Ana"));
      t.expect_true("añadir «Luis»", list.add("Luis"));
      t.expect("hay 2 nombres", list.size(), std::size_t{ 2 });
      t.expect("«Ana» está", list.contains("Ana"), true);
      t.expect("«Luis» está", list.contains("Luis"), true);
      t.expect("«Zoe» no está", list.contains("Zoe"), false);
   }

   t.p(2, "los límites");
   {
      mine::NameList list;
      for (std::string_view n : { "a", "b", "c", "d" }) { (void)list.add(n); }
      t.expect_true("añadir un quinto: ya no hay límite", list.add("e"));
      t.expect("... la lista tiene 5", list.size(), std::size_t{ 5 });
      t.expect("... y el quinto está", list.contains("e"), true);
      bool all{ true };
      for (int i{}; i < 20; i += 1) { all = all && list.add("x"); }
      t.expect_true("se pueden añadir 20 más", all);
      t.expect("... la lista tiene 25", list.size(), std::size_t{ 25 });
   }
   {
      mine::NameList list;
      t.expect("un nombre de 16 letras no cabe en un Name: false"
             , list.add("ABCDEFGHIJKLMNOP"), false);
      t.expect("... y no ocupa un sitio", list.size(), std::size_t{ 0 });
      t.expect_true("el siguiente que sí cabe ocupa el primer sitio", list.add("Ana"));
      t.expect("... la lista tiene 1", list.size(), std::size_t{ 1 });
   }
   {
      mine::NameList list;
      std::string line{ "Rápido" };
      (void)list.add(line);
      line = "XXXXXX";                          // the text it came from changes
      t.expect("la lista guarda las letras, no mira el texto: «Rápido» sigue"
             , list.contains("Rápido"), true);
      t.expect("... y el texto nuevo no está", list.contains("XXXXXX"), false);
      t.expect("buscar es exacto: un prefijo no vale", list.contains("Ráp"), false);
      t.expect("... ni una letra de más", list.contains("Rápidos"), false);
   }
}
