# Torneo de luchadores. Utilidad, personalidad y humanidad. Desafío

Un duelo de plataformas, de uno contra uno. Cada luchador tiene tres vidas y un daño en %: cuanto más daño, más lejos lo lanza un golpe, y si sale del escenario pierde una vida. Golpea (cerca y fuerte), dispara una bola (lejos y débil), salta dos veces y se cura con el objeto que aparece de vez en cuando. Gana quien deja al otro sin vidas o, a los 2 minutos, quien tiene más vidas.

Los dos luchadores deciden con un **behaviour tree** que es una tabla, y un nodo nuevo, **Utility**, **puntúa** sus opciones y elige la mejor. Cada luchador tiene un **perfil** (sus pesos, su velocidad, cada cuánto piensa y cuánto tarda en reaccionar), un nivel de CPU del 1 al 9 y un cansancio que le hace pensar y reaccionar más tarde. El panel de la derecha dibuja el árbol del luchador seleccionado, la puntuación de cada opción y la decisión que está esperando a cumplir.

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
make run CON=ej03          Lanza el juego con tu versión de un ejercicio
make run CON="ej03 ej04"    Lo mismo, con varios ejercicios a la vez
make trace                 Lanza el juego sin ventana, con los dos luchadores decidiendo
                           con su árbol, y tras 7200 ticks muestra una huella del estado.
                           Ejecútalo dos veces: sale lo mismo
make trace-equipo          La misma traza con vuestro código: todos los ejercicios
                           que usa el juego. Si sale la misma huella, el juego
                           funciona con vuestro código
make ej01 … make ej12      Un ejercicio: sus pruebas, P1 y P2
make luchador              Tu luchador contra «Siempre al ataque» (con vuestro código)
make luchador RIVAL=Cauto  Lo mismo, contra el estilo Cauto con utilidad
make dist                  Crea un paquete distribuible del juego (en dist/)
make clean                 Borra lo compilado (build/) y los paquetes (dist/)
```

**Tú eres el azul**, si quieres: flechas o `A` y `D` para andar · `W` salta · `J` golpea · `K` dispara. Al empezar, decide su árbol; en cuanto pulsas una tecla, lo controlas tú. `I` se lo devuelve a su árbol.

**Experimentar:** `1` y `2` eligen luchador · `L` le cambia el nivel de CPU · `-` y `+` lo hacen pensar más lento o más rápido · `O` y `P` cambian el estilo del azul y del rojo · `T` pone al rojo el árbol «Siempre al ataque» · `M` pone al rojo tu luchador · `F` enseña el árbol entero · `R` otra partida · `ESPACIO` pausa · `N` avanza un tick · `F11` pantalla completa · `F12` captura de pantalla.

> Prueba esto: elige un luchador y pausa (`ESPACIO`) justo cuando decide algo nuevo. Mira el panel: ¿qué puntuación tiene cada opción?, ¿qué ha decidido y cuántos ticks faltan para que lo haga? Pulsa `L` varias veces y mira cómo cambian cada cuánto piensa (P) y cuánto tarda en reaccionar (R).

> Y esto: pulsa `P` hasta que el rojo sea el estilo Cauto, y `T`. ¿Qué pasa cuando el rojo deja de pesar sus opciones y solo ataca? Juega varias partidas con `R`.

## Los ejercicios
Cada ejercicio es un fichero de `src/ejercicios/` (`ej01.cpp`, `ej02.cpp`…) que explica al principio qué hay que hacer. Según el ejercicio, escribes unas líneas, completas las que faltan, reescribes código que ya funciona o construyes el código con las líneas del enunciado. Lo que escribas va en **❂❂ Your code ❂❂**, o en el código marcado con **❂❂ Rewrite ❂❂**. Borra las líneas que solo están para que compile.

- `make ejNN` prueba el ejercicio. Tiene dos pruebas: **P1**, lo que suele pasar, y **P2**, los límites (lo más pequeño, lo más grande, lo que empata, cuando no hay ninguno…). Cada prueba enseña cada comprobación con ✅ o ❌ y, si falla, qué se esperaba y qué da tu código.
- `make run CON=ejNN` juega con tu versión de un ejercicio, si el juego usa esa función.
- `make trace-equipo` comprueba que el juego entero funciona con vuestro código: los ejercicios que usa el juego (1, 3, 4, 5, 8, 9, 10, 11 y 12).

## Tu luchador
Un paso más allá de los ejercicios, para quien quiera practicar y aprender más sobre IA. El fichero `luchador.txt` tiene el perfil de tu luchador (cargado con **vuestros** `split_fields` y `parse_profile`) y `src/ai/mi_luchador.cpp`, su árbol (una tabla, como las de `src/ai/trees.cpp`). Empieza igual que «Siempre al ataque».

`make luchador` lo enfrenta a «Siempre al ataque» en 200 partidas, por los dos lados de cada semilla, con vuestro código para todo lo que habéis programado. Dice cuántas gana y a qué dedica el tiempo. Si algo de vuestro código no funciona, `luchador.txt` no se carga, o se carga mal: es una forma más de comprobarlo.

Algunas ideas, para explorar a tu manera: cambia los pesos de `luchador.txt`; pon el peso de una opción a 0 y mira qué pierde; escribe un árbol con un nodo Utility; añade una opción nueva a `ai/utility_scores.cpp`; prueba otras curvas.

## Cómo está hecho: un ECS
Las partes del motor y de este juego, con sus entidades, componentes y sistemas. Entre corchetes, el ejercicio que sustituye a cada fichero:

```
src/
├── main.cpp            El bucle del juego: lee el teclado, actualiza un tick y lo dibuja
├── luchador.cpp        Tu luchador contra otro, sin ventana (make luchador)
├── ejercicios/         ej01.cpp … ej12.cpp: TU CÓDIGO, un fichero por ejercicio
│   └── pruebas/        Las pruebas de cada ejercicio (no hace falta tocarlas)
├── cmp/                cmp_mask.hpp: CmpMask, los bits de componentes
│                       entity.hpp: la entidad y sus componentes
├── man/                EntityManager: guarda las entidades y las recorre
├── ai/                 agent.hpp: lo que percibe un luchador, su perfil y su orden
│   ├── bt.hpp          El behaviour tree: la tabla, los nodos y la memoria
│   ├── bt_utility.cpp  El nodo Utility: puntuar las opciones y elegir          [4]
│   ├── utility.hpp     Curvas, consideraciones y puntuaciones
│   ├── utility_curve.cpp    Una curva: de un número a un valor                    [1]
│   ├── utility_input.cpp, utility_score.cpp   Lo que mira una consideración y la puntuación
│   ├── utility_choose.cpp   Elegir con histéresis                                [3]
│   ├── utility_scores.cpp   Las puntuaciones de cada opción, como datos
│   ├── profile.hpp     Los perfiles: de un texto a un luchador
│   ├── profile_parse.cpp    De una línea a un perfil                              [5]
│   ├── profile_fields.cpp   Los campos de una línea                               [8]
│   ├── profile_load.cpp     De un texto a todos los perfiles
│   ├── profile_vary.cpp     Variar un perfil con una semilla                      [9]
│   ├── profile_level.cpp    El perfil de un nivel de CPU                          [12]
│   ├── humanity.hpp    Cansancio, ánimo y nivel
│   ├── humanity_fatigue.cpp Cuánto cansa lo que hace un luchador                  [11]
│   ├── humanity_tired.cpp, humanity_mood.cpp   El perfil cansado y el ánimo
│   ├── players.cpp     Las preguntas y las acciones de las hojas
│   ├── trees.cpp       Las tablas de los dos árboles
│   └── mi_luchador.cpp Tu árbol
├── sys/                Los sistemas, uno por fichero. Son funciones de la escena
│   ├── ai.cpp          El sistema de IA: el tick de cada luchador
│   ├── ai_perceive.cpp, ai_act.cpp   Lo que sabe un luchador; cumplir la orden
│   ├── ai_schedule.cpp Una decisión nueva espera R ticks
│   ├── fighters.cpp, fighters_hit.cpp   Golpes, disparos y lanzamientos
│   ├── physics.cpp     Gravedad, andar, aterrizar
│   ├── orbs.cpp, orbs_fly.cpp, orbs_hit.cpp   Las bolas
│   └── input, rules, render (el único que usa Raylib)
├── scn/                SceneGame: crea las entidades y llama a los sistemas en orden.
│   │                   level.hpp: el escenario. rules.hpp: los números
│   ├── orbs.hpp        El pool de bolas
│   └── item_plan.cpp   Cuándo y dónde sale cada objeto que cura                   [10]
└── utils/              Vec2, Box y Xorshift32 (números con semilla)
luchador.txt            El perfil de tu luchador
lib/
└── libarena.a          Las partes del motor que ya están compiladas. Se compilaron con
                        los .hpp de src/: no cambies los campos de sus struct ni los
                        números de rules.hpp, o tu código y la librería leerán bytes
                        distintos
.vscode/                El depurador (gdb) en VS Code: launch.json y tasks.json
```

La lógica avanza en ticks enteros y nunca usa el tiempo real (`GetFrameTime()`): con la misma semilla y las mismas teclas, la partida es siempre la misma. Durante la partida no hay azar: la semilla solo decide, antes de empezar, cuánto varía cada luchador y cuándo y dónde salen los objetos.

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
