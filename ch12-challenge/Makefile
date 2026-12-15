# Torneo de luchadores. Utilidad, personalidad y humanidad. Desafío.
#
#  make                 Compila el juego (para depuración, build/debug/)
#  make release         Compila el juego optimizado (build/release/)
#  make run             Lanza el juego (otra semilla: SEED=1234; si no, 2026)
#  make run CON=ej03    Lanza el juego con tu versión de un ejercicio. Varios:
#                       make run CON="ej03 ej04"
#  make trace           Lanza el juego, sin ventana, y muestra la huella tras TRACE ticks
#  make trace-equipo    La misma traza con vuestro código: todos los ejercicios que usa el
#                       juego. Si sale la misma huella, el juego funciona con vuestro
#                       código
#  make ej01 ... ej12   Un ejercicio: sus pruebas P1 y P2
#  make luchador        Tu luchador (luchador.txt y src/ai/mi_luchador.cpp) contra
#                       «Siempre al ataque», con vuestro código. RIVAL=Cauto: contra otro
#  make dist            Crea un paquete distribuible del juego (en dist/)
#  make clean           Borra lo compilado (build/) y los paquetes (dist/)
#
# Cada .cpp de src/ se compila a su propio .o (build/<config>/obj/, con las carpetas
# de src/) y después se enlaza todo: los .o, la librería lib/libarena.a (el resto del
# motor, ya compilado; sus .hpp están en src/) y Raylib. Si enlazas un .cpp con una
# función que también está en la librería, se usa la tuya: así funcionan CON y las
# pruebas de cada ejercicio.
#
CXX      ?= g++
STD      := -std=c++26
WARN     := -Wall -Wextra -pedantic -Wconversion
CONFIG   ?= debug
ifeq ($(CONFIG),release)
CXXFLAGS ?= -O2 -DNDEBUG
LDFLAGS  ?= -static-libstdc++ -static-libgcc    # runs where there is no g++ 15
else
CXXFLAGS ?= -O0 -g
endif
RAYINC   := $(shell pkg-config --cflags raylib 2>/dev/null)
RAYLIB   := $(shell pkg-config --libs raylib 2>/dev/null || echo -lraylib)
SEED     ?= 2026
TRACE    ?= 7200
VERSION  ?= 1.0
CON      ?=

OUT  := build/$(CONFIG)
OBJ  := $(OUT)/obj
BIN  := $(OUT)/bin
LIB  := $(wildcard lib/libarena.a)
GAME := $(filter-out src/main.cpp src/luchador.cpp src/ejercicios/%,$(wildcard src/*.cpp src/*/*.cpp))
OBJS := $(GAME:src/%.cpp=$(OBJ)/%.o)
HDRS := $(wildcard src/*/*.hpp src/*/*/*.hpp)

# The exercises that the game uses: the code of the team (make trace-equipo)
TEAM := ej01 ej03 ej04 ej05 ej08 ej09 ej10 ej11 ej12

.PHONY: all release run trace trace-equipo dist clean prueba juego luchador

all: $(BIN)/arena

release:
	$(MAKE) CONFIG=release

# One translation unit -> one object file
$(OBJ)/%.o: src/%.cpp $(HDRS)
	@mkdir -p $(dir $@)
	$(CXX) $(STD) $(WARN) $(CXXFLAGS) -Isrc $(RAYINC) -c $< -o $@

# The game. The rpath lets it find a libraylib.so placed next to it, in lib/ (dist)
$(BIN)/arena: $(OBJ)/main.o $(OBJS) $(LIB)
	@mkdir -p $(BIN)
	$(CXX) $(LDFLAGS) $^ -o $@ $(RAYLIB) -Wl,-rpath,'$$ORIGIN/lib'

# The engine as an archive. A program is linked with its own .o first, and then with
# the archives: the linker only takes from them what is still missing. So the .cpp of
# a case replaces the functions of the engine that it has
ENGINE  := $(OUT)/libengine.a
ARCHIVE := -Wl,--start-group $(ENGINE) $(LIB) -Wl,--end-group
$(ENGINE): $(OBJS)
	@mkdir -p $(dir $@)
	@rm -f $@ && ar rcs $@ $^

# The game with the cases of CON: linked again every time, in its own folder
CON_BIN := $(OUT)/con/arena
.PHONY: $(CON_BIN)
$(CON_BIN): $(OBJ)/main.o $(CON:%=$(OBJ)/ejercicios/%.o) $(ENGINE) $(LIB)
	@mkdir -p $(dir $@)
	$(CXX) $(LDFLAGS) $(OBJ)/main.o $(CON:%=$(OBJ)/ejercicios/%.o) $(ARCHIVE) \
	   -o $@ $(RAYLIB) -Wl,-rpath,'$$ORIGIN/lib'

ifeq ($(strip $(CON)),)
run: $(BIN)/arena
	./$(BIN)/arena $(SEED)
trace: $(BIN)/arena
	./$(BIN)/arena --trace $(TRACE) $(SEED)
else
run: $(CON_BIN)
	./$(CON_BIN) $(SEED)
trace: $(CON_BIN)
	./$(CON_BIN) --trace $(TRACE) $(SEED)
endif

# Your fighter against another, with your code: the exercises that the game uses and the
# file luchador.txt. RIVAL=Cauto plays against that style (with utility)
LUCHADOR := $(OUT)/con/luchador
$(LUCHADOR): $(OBJ)/luchador.o $(TEAM:%=$(OBJ)/ejercicios/%.o) $(ENGINE) $(LIB)
	@mkdir -p $(dir $@)
	$(CXX) $(LDFLAGS) $(OBJ)/luchador.o $(TEAM:%=$(OBJ)/ejercicios/%.o) $(ARCHIVE) \
	   -o $@ $(RAYLIB) -Wl,-rpath,'$$ORIGIN/../lib'
RIVAL ?= ataque
luchador: $(LUCHADOR)
	./$(LUCHADOR) luchador.txt $(RIVAL)

trace-equipo: $(BIN)/arena
	@$(MAKE) -s $(CON_BIN) CON="$(TEAM)"
	@a=$$(./$(BIN)/arena --trace $(TRACE) $(SEED) | tail -1); \
	 b=$$(./$(CON_BIN) --trace $(TRACE) $(SEED) | tail -1); \
	 echo "El motor:       $$a"; echo "Vuestro código: $$b"; \
	 if [ "$$a" = "$$b" ]; then \
	    echo "✅ La misma partida: el juego funciona con vuestro código"; \
	 else \
	    echo "❌ Otra partida: algún ejercicio de los que usa el juego hace otra cosa"; \
	 fi

# The package: the optimised game, the Raylib it uses and the licences
PKG := dist/luchadores-$(VERSION)-linux-x86_64
dist:
	$(MAKE) CONFIG=release
	rm -rf $(PKG) && mkdir -p $(PKG)/lib
	cp build/release/bin/arena README.md $(PKG)/
	cp -L $$(ldd build/release/bin/arena | awk '/libraylib/ { print $$3 }') $(PKG)/lib/
	-cp /usr/share/licenses/raylib/LICENSE $(PKG)/LICENSE-raylib
	tar -czf $(PKG).tar.gz -C dist $(notdir $(PKG))
	@echo "$(PKG).tar.gz: unpack it anywhere and run ./arena"

# The tests of one exercise: its program (pruebas/pNN.cpp), the file of the exercise
# (ejNN.cpp) and the engine. The one that is a type (ej07.hpp) is included by its test,
# so it is not linked
$(BIN)/p%: $(OBJ)/ejercicios/pruebas/p%.o $(OBJ)/ejercicios/ej%.o $(ENGINE) $(LIB)
	@mkdir -p $(BIN)
	$(CXX) $(LDFLAGS) $(filter %.o,$^) $(ARCHIVE) -o $@ $(RAYLIB)
$(BIN)/p07: $(BIN)/%: $(OBJ)/ejercicios/pruebas/%.o $(ENGINE) $(LIB)
	@mkdir -p $(BIN)
	$(CXX) $(LDFLAGS) $(filter %.o,$^) $(ARCHIVE) -o $@ $(RAYLIB)

# An exercise: its tests, P1 and P2. The engine first, once, even with make -j ej01 ej02
EXERCISES := ej01 ej02 ej03 ej04 ej05 ej06 ej07 ej08 ej09 ej10 ej11 ej12
.PHONY: $(EXERCISES)
$(EXERCISES): ej%: $(ENGINE)
	@$(MAKE) -s $(BIN)/p$* && ./$(BIN)/p$*

# For the debugger of VS Code (.vscode/), with the file open in the editor, CASO (an
# exercise, ej01; or its test, p01): make prueba builds its tests as bin/prueba, and make
# juego the game with it, as con/arena
CASO ?=
ID   := $(patsubst ej%,%,$(patsubst p%,%,$(CASO)))
prueba:
	@test -f src/ejercicios/pruebas/p$(ID).cpp || { echo "❌ Abre en el editor \
	el fichero de un ejercicio (ej01.cpp…), y vuelve a empezar"; exit 1; }
	@$(MAKE) -s $(BIN)/p$(ID)
	@cp $(BIN)/p$(ID) $(BIN)/prueba
juego:
	@test -f src/ejercicios/ej$(ID).cpp || { echo "❌ Abre en el editor el \
	fichero .cpp de un ejercicio (ej01.cpp…), y vuelve a empezar"; exit 1; }
	@$(MAKE) -s $(CON_BIN) CON=ej$(ID)

clean:
	rm -rf build dist
