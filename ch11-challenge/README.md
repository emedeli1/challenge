# Paintball. Behaviour trees desde datos. Desafío

Un campo de *paintball* visto desde arriba. Dos equipos de cuatro jugadores se disputan la zona del centro: un equipo suma un punto cada tick que está **solo** dentro de ella. Gana quien llega a 30 segundos o, a los 3 minutos, quien tiene más puntos. Dos impactos de pintura y estás fuera: vuelves a tu base a los 4 segundos.

Los ocho jugadores deciden con un **behaviour tree**, pero ahora el árbol **no está escrito en código**, nodo a nodo: es una **tabla**, una fila por nodo, y el motor la lee y construye con ella un array de nodos. Para cambiar cómo juega un equipo se cambia su tabla; el código de los nodos no se toca. El panel de la derecha dibuja el árbol del jugador seleccionado y colorea lo que respondió cada nodo la última vez que pensó.

Es el proyecto del entrenamiento con los cambios del Desafío: cada ejercicio tiene un solo fichero, `src/ejercicios/ejNN.cpp`, con lo que cambia el enunciado. Pasa aquí vuestro código del papel **tal cual**, ejecuta sus pruebas, y corrige y depura lo que falle explicando cada cambio con su comentario `// FIX`.

**El motor es una librería.** Tienes todos los `.hpp`: la estructura del motor, sus componentes y sus métodos. Del código (`.cpp`) tienes algunas partes como ejemplo, y el resto ya está compilado en `lib/libarena.a`. Cada función de un ejercicio está sola en su propio fichero del motor. Así, si enlazas tu versión, el juego y las pruebas usan la tuya en lugar de la de la librería.

## Qué necesitas
- `g++` 15 o posterior y `make`.
- Raylib 6. En Manjaro: `sudo pacman -S raylib`.

## Cómo se usa
```
make                       Compila el juego para depuración (en build/debug/)
make release               Compila el juego optimizado (en build/release/)
make run                   Lanza el juego (semilla 2026)
make run SEED=1234         Lanza el juego con otra semilla: otra partida
make run CON=ej01          Lanza el juego con tu versión de un ejercicio
make run CON="ej01 ej02"    Lo mismo, con varios ejercicios a la vez
make trace                 Lanza el juego sin ventana, con todos decidiendo con su
                           árbol, y tras 3600 ticks muestra una huella del estado.
                           Ejecútalo dos veces: sale lo mismo
make trace-equipo          La misma traza con vuestro código: todos los ejercicios
                           que usa el juego. Si sale la misma huella, el juego
                           funciona con vuestro código
make ej01 … make ej10      Un ejercicio: sus pruebas P1 y P2
make dist                  Crea un paquete distribuible del juego (en dist/)
make clean                 Borra lo compilado (build/) y los paquetes (dist/)
```

**Tú eres el azul 1**, si quieres: flechas o `WASD` para andar · `J` dispara al rival más cercano que ves. Al empezar, decide su árbol; en cuanto pulsas una tecla, lo controlas tú. `I` se lo devuelve a su árbol.

**Experimentar:** `1`-`8` eligen jugador (1-4 azules, 5-8 rojos) · `P` le cambia la personalidad · `-` y `+` lo hacen pensar más lento o más rápido · `F` enseña el árbol entero · `T` cambia el árbol del equipo rojo · `R` otra partida · `ESPACIO` pausa · `N` avanza un tick · `F11` pantalla completa · `F12` captura de pantalla.

> Prueba esto: pulsa `T`. El rojo pasa de jugar cada uno a lo suyo a jugar con la escuadra. Cambia la tabla de un equipo y cambia cómo juega, sin tocar el código de los nodos. Juega varias partidas con `R`: ¿qué equipo gana?

> Y esto: selecciona un jugador azul y pausa (`ESPACIO`) justo cuando un compañero acaba de ver a un rival. Mira «*blackboard* de su escuadra». ¿Qué ha cambiado en el árbol del jugador que no ve a ese rival?

> Y esto otro: selecciona un jugador, pausa y avanza con `N`. Mira «su pulso» en el panel. ¿Cuándo vale 0? ¿Qué le pasa al ancho cuando el jugador anda, o cuando lo pintan?

## Los ejercicios
Cada ejercicio es un fichero de `src/ejercicios/` (`ej01.cpp`, `ej02.cpp`…) que explica al principio qué completar o qué corregir. Escribe tu código en **❂❂ Your code ❂❂** o corrige donde diga **❂❂ Corrige aquí ❂❂**.

- `make ejNN` prueba el ejercicio. Tiene dos pruebas: **P1**, lo que suele pasar, y **P2**, los límites (lo más pequeño, lo más grande, lo que empata, cuando no hay ninguno…). Cada prueba enseña cada comprobación con ✅ o ❌ y, si falla, qué se esperaba y qué da tu código.
- `make run CON=ejNN` juega con tu versión de un ejercicio, si el juego usa esa función.
- `make trace-equipo` comprueba que el juego entero funciona con vuestro código: los ejercicios que usa el juego (1, 2, 5, 6, 7, 9 y 10).

- **El desvío del disparo es un pulso, no un sorteo.** Nadie apunta perfecto, pero aquí no hay dados: el desvío sale del **reloj** (un vaivén que dura 48 ticks y pasa por el centro) y de **cómo está el jugador**: su `spread`, y uno más por estar tocado y otro por ir andando. Mismo jugador, mismo estado y mismo tick, mismo disparo. Así se puede aprender, calcular y repetir, y un jugador de la partida no cambia lo que hace otro. Está explicado en el bloque 5 de la guía, y el código es `src/sys/ai_sway.cpp`.

## Cómo está hecho: un ECS
Las partes del motor y de este juego, con sus entidades, componentes y sistemas. Entre corchetes, el ejercicio de cada fichero:

```
src/
├── main.cpp            El bucle del juego: lee el teclado, actualiza un tick y lo dibuja
├── ejercicios/         ej01.cpp … ej10.cpp: TU CÓDIGO, un fichero por ejercicio
│   └── pruebas/        Las pruebas de cada ejercicio (no hace falta tocarlas)
├── cmp/                cmp_mask.hpp: CmpMask, los bits de componentes, y las etiquetas
│                       entity.hpp: la entidad y sus componentes
├── man/                EntityManager: guarda las entidades y las recorre
│   ├── entity_ref.hpp          EntityRef: hueco y generación
│   ├── man_entity_ref.cpp      ref y get
│   ├── man_entity_new.cpp      new_entity
│   └── man_entity_destroy.cpp  destroy_entity                           [7]
├── ai/                 agent.hpp: lo que percibe un jugador, su perfil y su orden
│   ├── bt.hpp          El behaviour tree: la tabla, los nodos y la memoria
│   ├── bt_build.cpp    build_bt: de la tabla al árbol                   [1]
│   ├── bt_run.cpp      Ejecutar un nodo: un switch sobre su tipo        [2]
│   ├── bt_reset.cpp, bt_rows.cpp   Recorrer los hijos por sus números
│   ├── bt_parallel.cpp, bt_priority.cpp, bt_selector.cpp    [3: Selector]
│   ├── bt_repeat.cpp, bt_while.cpp, bt_until.cpp            [4: HASTA]
│   ├── bt_sequence.cpp, bt_inverter.cpp, bt_children.cpp    Los demás nodos
│   ├── squad.hpp       La *blackboard* de la escuadra y sus avisos
│   ├── squad_report.cpp, squad_forget.cpp                   [5: report]
│   ├── squad_best.cpp, squad_mark.cpp                       [6: best_for]
│   ├── squad_gone.cpp  Olvidar a los rivales que ya no están [7]
│   ├── players.cpp     Las preguntas, las acciones y las personalidades
│   └── trees.cpp       Las tablas de los dos árboles
├── sys/                Los sistemas, uno por fichero. Son funciones de la escena
│   ├── ai.cpp          El sistema de IA: el tick de cada jugador
│   ├── ai_perceive.cpp, ai_perceive_squad.cpp   Lo que sabe un jugador cuando piensa
│   ├── ai_sight.cpp    ¿Ve ese punto? ¿Hay un muro?
│   ├── ai_act.cpp, ai_shoot.cpp   Cumplir la orden; disparar
│   ├── ai_sway.cpp     El pulso: cuántos grados se desvía su puntería ahora
│   ├── balls.cpp, balls_fly.cpp, balls_hit.cpp   Las bolas vuelan y pintan [10: balls_hit]
│   └── input, physics, rules, render (el único que usa Raylib)
├── scn/                SceneGame: crea las entidades y llama a los sistemas en orden.
│   │                   level.hpp: muros, zona, bases. rules.hpp: los números
│   └── balls.hpp, balls_alloc.cpp, balls_in_use.cpp   El *pool* de bolas [9]
└── utils/              Vec2, Box y Xorshift32 (números con semilla: solo reparten los
                        perfiles, antes de empezar la partida)
lib/
└── libarena.a          Las partes del motor que ya están compiladas. Se compilaron con
                        los .hpp de src/: no cambies los campos de sus struct ni los
                        números de rules.hpp, o tu código y la librería leerán bytes
                        distintos
.vscode/                El depurador (gdb) en VS Code: launch.json y tasks.json
```

La lógica avanza en ticks enteros y nunca usa el tiempo real (`GetFrameTime()`): con la misma semilla y las mismas teclas, la partida es siempre la misma.

## Depurar con gdb en VS Code
Instala gdb (`sudo pacman -S gdb` o `sudo apt install gdb`) y, en VS Code, la extensión C/C++ de Microsoft. Abre la carpeta del proyecto: `.vscode/` ya tiene la configuración. Con el fichero de un ejercicio abierto en el editor, pon un *breakpoint* (clic a la izquierda del número de línea) y pulsa F5:

```
Las pruebas del fichero abierto    Sus pruebas, P1 y P2 (make prueba CASO=...)
El juego con el fichero abierto    El juego con tu versión (make juego CASO=...)
```

## Créditos
- [Raylib](https://www.raylib.com/), de Ramon Santamaria y colaboradores. Licencia zlib/libpng.
- (c) 2026 Francisco J. Gallego-Durán, (@FranGallegoBR, @ProfesorRetroman). Universidad de Alicante.
- Desarrollo asistido por Claudio (Claude Sonnet 5.5, de Anthropic).
