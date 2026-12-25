VERSION ?= 6.2
R = vendor/raylib-$(VERSION)/src
OUT = build/$(VERSION)
WEB_DIR = $(OUT)/web
MONITOR = -DPLAY_MONITOR src/monitor.c
CARDS = src/briscola.c src/strategy.c src/table.c
WORLD = src/piazza.c src/dialogue.c src/save.c $(CARDS)
SOURCES = $(WORLD) src/intro.c src/piazza_view.c src/console.c src/controls.c src/table_view.c
MODULES = rcore rshapes rtextures rtext
OBJECTS = $(addprefix $(OUT)/,$(addsuffix .o,$(MODULES) rglfw))
FLAGS = -O2 -I$(R) -D_DEFAULT_SOURCE
DESKTOP = -std=c99 $(FLAGS) -DPLATFORM_DESKTOP_GLFW -I$(R)/external/glfw/include
EMCC ?= emcc
WEB_BUILD = $(shell git rev-parse --short=7 HEAD 2>/dev/null || echo local)
ifeq ($(shell uname),Darwin)
LIBS = -framework Cocoa -framework OpenGL -framework IOKit -framework CoreVideo -framework QuartzCore
$(OUT)/rglfw.o: DESKTOP += -x objective-c
else
LIBS = -lGL -lm -lpthread -ldl -lX11
endif

.PHONY: all run dev web web-dev serve serve-dev test test-pwa test-story test-briscola test-boss clean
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

$(OUT)/play-dev: src/main.c $(SOURCES) src/monitor.c $(wildcard src/*.h) $(OBJECTS)
	$(CC) $(DESKTOP) -Wall -Wextra $(MONITOR) $< $(SOURCES) $(OBJECTS) $(LIBS) -o $@

dev: $(OUT)/play-dev
	./$(OUT)/play-dev

web-dev serve-dev: WEB_DIR = $(OUT)/web-dev
web-dev: WEB_FLAGS = $(MONITOR)
web web-dev: $(R)/raylib.h
	@command -v "$(EMCC)" >/dev/null || { \
		echo "Compilatore $(EMCC) assente dal PATH. Su macOS esegui 'brew install emscripten' oppure attiva emsdk_env.sh." >&2; exit 1; }
	@mkdir -p $(WEB_DIR)
	"$(EMCC)" -std=gnu99 $(FLAGS) $(WEB_FLAGS) -DPLAY_BUILD=\"$(WEB_BUILD)\" -DPLATFORM_WEB -DGRAPHICS_API_OPENGL_ES2 src/main.c $(SOURCES) \
		$(addprefix $(R)/,$(addsuffix .c,$(MODULES))) -sUSE_GLFW=3 \
		-sALLOW_MEMORY_GROWTH=1 -o $(WEB_DIR)/game.js
	python3 web/package.py $(WEB_DIR)

serve: web
serve-dev: web-dev
serve serve-dev:
	python3 -m http.server 8000 --directory $(WEB_DIR)

test-briscola:
	@mkdir -p $(OUT)
	$(CC) -std=c99 -Wall -Wextra -pedantic tests/briscola.c src/briscola.c -o $(OUT)/test-briscola
	./$(OUT)/test-briscola
	$(CC) -std=c99 -O2 -Wall -Wextra -pedantic tests/strategy.c src/strategy.c src/briscola.c -o $(OUT)/test-strategy
	./$(OUT)/test-strategy
	$(CC) -std=c99 -Wall -Wextra -pedantic tests/table.c $(CARDS) -o $(OUT)/test-table
	./$(OUT)/test-table

test-boss:
	@mkdir -p $(OUT)
	$(CC) -std=c99 -O2 -Wall -Wextra -pedantic tests/boss.c $(CARDS) -o $(OUT)/test-boss
	./$(OUT)/test-boss

test-story:
	@mkdir -p $(OUT)
	$(CC) -std=c99 -Wall -Wextra -pedantic tests/piazza.c $(WORLD) -lm -o $(OUT)/test-piazza
	./$(OUT)/test-piazza
	$(CC) -std=c99 -Wall -Wextra -pedantic tests/story.c $(WORLD) -lm -o $(OUT)/test-story
	./$(OUT)/test-story

test-pwa:
	python3 tests/pwa.py

test: test-briscola test-story test-pwa $(OBJECTS)
	@mkdir -p $(OUT)
	$(CC) $(DESKTOP) -Wall -Wextra tests/game.c src/game.c src/scene.c $(SOURCES) $(OBJECTS) $(LIBS) -o $(OUT)/test
	./$(OUT)/test

clean:
	rm -rf build
