VERSION ?= 6.2
R = vendor/raylib-$(VERSION)/src
OUT = build/$(VERSION)
SOURCES = src/game.c src/console.c src/controls.c src/scene.c
MODULES = rcore rshapes rtextures rtext
OBJECTS = $(addprefix $(OUT)/,$(addsuffix .o,$(MODULES) rglfw))
FLAGS = -O2 -I$(R) -D_DEFAULT_SOURCE
DESKTOP = -std=c99 $(FLAGS) -DPLATFORM_DESKTOP_GLFW -I$(R)/external/glfw/include
EMCC ?= emcc
ifeq ($(shell uname),Darwin)
LIBS = -framework Cocoa -framework OpenGL -framework IOKit -framework CoreVideo -framework QuartzCore
$(OUT)/rglfw.o: DESKTOP += -x objective-c
else
LIBS = -lGL -lm -lpthread -ldl -lX11
endif

.PHONY: all run web serve test clean
all: $(OUT)/play

vendor/raylib-6.2/src/raylib.h:
	@mkdir -p build vendor
	curl -fL https://codeload.github.com/raysan5/raylib/tar.gz/refs/tags/6.2 -o build/raylib-6.2.tar.gz
	tar -xzf build/raylib-6.2.tar.gz -C vendor raylib-6.2/src raylib-6.2/LICENSE

$(OUT)/%.o: $(R)/raylib.h $(wildcard $(R)/config.h $(R)/*.c $(R)/platforms/*.c)
	@mkdir -p $(OUT)
	$(CC) $(DESKTOP) -c $(R)/$*.c -o $@

$(OUT)/play: src/main.c $(SOURCES) $(wildcard src/*.h) $(OBJECTS)
	$(CC) $(DESKTOP) -Wall -Wextra $< $(SOURCES) $(OBJECTS) $(LIBS) -o $@

run: all
	./$(OUT)/play

web: $(R)/raylib.h
	@command -v "$(EMCC)" >/dev/null || { \
		echo "Compilatore $(EMCC) assente dal PATH. Su macOS esegui 'brew install emscripten' oppure attiva emsdk_env.sh." >&2; exit 1; }
	@mkdir -p $(OUT)/web
	"$(EMCC)" -std=gnu99 $(FLAGS) -DPLATFORM_WEB -DGRAPHICS_API_OPENGL_ES2 src/main.c $(SOURCES) \
		$(addprefix $(R)/,$(addsuffix .c,$(MODULES))) -sUSE_GLFW=3 \
		-sALLOW_MEMORY_GROWTH=1 -o $(OUT)/web/game.js
	cp web/index.html $(OUT)/web/

serve: web
	python3 -m http.server 8000 --directory $(OUT)/web

test: $(OBJECTS)
	@mkdir -p $(OUT)
	$(CC) $(DESKTOP) -Wall -Wextra tests/game.c $(SOURCES) $(OBJECTS) $(LIBS) -o $(OUT)/test
	./$(OUT)/test

clean:
	rm -rf build
