RAY := ../vendor/raylib/src
LIB := $(RAY)/libraylib.a
GAME := build/painted
SRC := $(wildcard src/*.cpp)
OBJ := $(patsubst src/%.cpp,build/%.o,$(SRC)) build/sound.o
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -isystem $(RAY) -I../src -MMD -MP
ifeq ($(shell uname -s),Darwin)
export MACOSX_DEPLOYMENT_TARGET ?= 12.0
LDLIBS := -framework Cocoa -framework CoreVideo -framework OpenGL -framework IOKit
else
LDLIBS := -lGL -lm -lpthread -ldl -lrt -lX11
endif
.PHONY: all run app test capture clean
all: $(GAME)
$(GAME): $(OBJ) $(LIB)
	$(CXX) $^ $(LDLIBS) -o $@
$(LIB):
	$(MAKE) -C $(RAY) PLATFORM=PLATFORM_DESKTOP
build:
	mkdir -p build
build/%.o: src/%.cpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@
build/sound.o: ../src/sound.cpp | build
	$(CXX) $(CXXFLAGS) -c $< -o $@
run: all
	$(GAME)
test: all
	$(GAME) --test
capture: all
	mkdir -p stills
	$(GAME) --capture
app: all
	mkdir -p "../Eisenberg - Ink.app/Contents/MacOS" "../Eisenberg - Ink.app/Contents/Resources/art"
	cp Info.plist "../Eisenberg - Ink.app/Contents/"
	cp art/*.png "../Eisenberg - Ink.app/Contents/Resources/art/"
	cp ../vendor/raylib/LICENSE "../Eisenberg - Ink.app/Contents/Resources/Raylib.txt"
	cp Ink.icns "../Eisenberg - Ink.app/Contents/Resources/"
	cp $(GAME) "../Eisenberg - Ink.app/Contents/MacOS/Ink.new"
	mv "../Eisenberg - Ink.app/Contents/MacOS/Ink.new" "../Eisenberg - Ink.app/Contents/MacOS/Ink"
	codesign --force --sign - "../Eisenberg - Ink.app"
	codesign --verify --strict "../Eisenberg - Ink.app"
clean:
	rm -f $(OBJ) $(OBJ:.o=.d) $(GAME)
-include $(OBJ:.o=.d)
.PHONY: icon
icon: build/icon
	./build/icon
	iconutil -c icns build/Ink.iconset -o Ink.icns
build/icon: tools/icon.cpp $(LIB) | build
	$(CXX) $(CXXFLAGS) $^ $(LDLIBS) -o $@
