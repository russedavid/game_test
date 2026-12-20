RAYLIB := vendor/raylib/src
LIB := $(RAYLIB)/libraylib.a
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -isystem $(RAYLIB) -MMD -MP
SOURCES := $(wildcard src/*.cpp)
OBJECTS := $(SOURCES:src/%.cpp=build/%.o)
PROGRAM := build/eisenberg
STORY := build/story.o build/story_read.o build/story_bindings.o build/bookmark.o
DESK := tools/story_desk.cpp tools/desk_model.h tools/story_paths.h src/type.h
ifeq ($(shell uname -s),Darwin)
 LDLIBS := -framework Cocoa -framework IOKit -framework OpenGL -framework CoreVideo
else
 LDLIBS := -lGL -lm -lpthread -ldl -lrt -lX11
endif

.PHONY: all run capture passes test clean test-story validate-story atlas desk story-stills
all: $(PROGRAM)
.PHONY: prepare-models
prepare-models:
	@python3 tools/model_exports.py
$(PROGRAM) build/eisenberg-offscreen build/night-rehearsal build/test-play build/story-stills build/test-visibility: | prepare-models
run: $(PROGRAM)
	./$(PROGRAM)
passes: $(PROGRAM)
	./$(PROGRAM) --passes
capture: $(PROGRAM)
	./$(PROGRAM) --capture
.PHONY: test-roofs
test-roofs:
	python3 tests/roofs.py
test: test-story $(PROGRAM)
	./$(PROGRAM) --test
build/test-story: tests/story_tests.cpp tests/night_rules.h tests/continuity.h build/fight.o tools/story_paths.h tools/desk_model.h $(STORY)
	$(CXX) $(filter-out -MMD -MP,$(CXXFLAGS)) -Isrc -Itools $< $(STORY) build/fight.o -o $@
test-story: build/test-story
	./build/test-story
validate-story: build/test-story
	./build/test-story --validate
build/story-atlas: tools/story_atlas.cpp tools/desk_model.h tools/story_paths.h $(STORY)
	$(CXX) $(filter-out -MMD -MP,$(CXXFLAGS)) -Isrc $< $(STORY) -o $@
build/story-routes: tools/story_routes.cpp tools/story_paths.h $(STORY)
	$(CXX) $(filter-out -MMD -MP,$(CXXFLAGS)) -Isrc $< $(STORY) -o $@
build/readthrough: tools/readthrough.cpp tools/story_paths.h $(STORY)
	$(CXX) $(filter-out -MMD -MP,$(CXXFLAGS)) -Isrc $< $(STORY) -o $@
build/story-replays: tools/story_replays.cpp tools/story_paths.h $(STORY)
	$(CXX) $(filter-out -MMD -MP,$(CXXFLAGS)) -Isrc $< $(STORY) -o $@
atlas: build/story-atlas build/story-routes build/readthrough build/story-replays
	./build/story-routes
	./build/story-atlas
	./build/readthrough
	./build/story-replays
build/story-desk: $(DESK) $(STORY) $(LIB)
	$(CXX) $(filter-out -MMD -MP,$(CXXFLAGS)) -Isrc $< $(STORY) $(LIB) $(LDLIBS) -o $@
desk: build/story-desk
	./build/story-desk
build/story-stills: tests/play.cpp tests/incident_walk.h tests/full_evening.h tests/night_walk.h tests/stills.h tools/story_paths.h $(filter-out build/main.o,$(OBJECTS)) $(LIB)
	$(CXX) $(filter-out -MMD -MP,$(CXXFLAGS)) -Wno-unused-function -DSTORY_GALLERY -Isrc -Itools $(filter-out %.h,$^) $(LDLIBS) -o $@
story-stills: build/story-stills
	./build/story-stills
.PHONY: rehearse test-rehearsal rehearsal-still
build/night-rehearsal: tools/night_rehearsal.cpp tools/story_paths.h $(filter-out build/main.o,$(OBJECTS)) $(LIB)
	$(CXX) $(filter-out -MMD -MP,$(CXXFLAGS)) -Isrc -Itools $(filter-out %.h,$^) $(LDLIBS) -o $@
rehearse: build/night-rehearsal
	./build/night-rehearsal
test-rehearsal: build/night-rehearsal
	./build/night-rehearsal --test
rehearsal-still: build/night-rehearsal
	./build/night-rehearsal --picture
.PHONY: practice test-practice test-palette
PRACTICE := build/fight.o build/fight_controls.o build/fight_lane.o build/fight_view.o build/fight_figures.o build/geo.o build/sound.o
build/fight-practice: tools/fight_practice.cpp $(PRACTICE) $(LIB)
	$(CXX) $(filter-out -MMD -MP,$(CXXFLAGS)) -Isrc $^ $(LDLIBS) -o $@
practice: build/fight-practice
	./build/fight-practice
build/test-palette: tests/palette.cpp $(PRACTICE) $(LIB)
	$(CXX) $(filter-out -MMD -MP,$(CXXFLAGS)) -Isrc $^ $(LDLIBS) -o $@
test-palette: build/test-palette
	./build/test-palette
test-practice: build/fight-practice test-palette
	./build/fight-practice --test
.PHONY: portraits guides desk-stills
build/portraits: tools/portraits.cpp $(LIB) | build
	$(CXX) $(filter-out -MMD -MP,$(CXXFLAGS)) $^ $(LDLIBS) -o $@
portraits: $(PROGRAM) build/portraits
	mkdir -p build/cast
	@set -e; for m in hinten grau voss; do \
	  ./$(PROGRAM) --preview-file "$$PWD/assets/models/$$m/$$m.glb" "$$PWD/build/cast/$$m-bust.png" -.22 .085 .302 .364; \
	done
	./build/portraits
GUIDE_PYTHON ?= $(if $(wildcard build/atelier/bin/python),build/atelier/bin/python,python3)
guides:
	$(GUIDE_PYTHON) tools/reading.py
	$(GUIDE_PYTHON) tools/fieldbook.py
desk-stills: build/test-desk
	./build/test-desk --pictures
	mkdir -p Gallery/Story
	@set -e; for pair in 'opening Writer' 'rules Rules' 'edit Edit' 'examples Examples' 'trace Audit' 'time Clock' 'phone DeskPhone' 'witnesses DeskWitnesses'; do \
	  set -- $$pair; cp build/case/desk-$$1.png Gallery/Story/$$2.png; \
	done
$(PROGRAM): $(OBJECTS) $(LIB)
	$(CXX) $^ $(LDLIBS) -o $@
build/silhouettes: tools/silhouettes.cpp $(filter-out build/main.o,$(OBJECTS)) $(LIB)
	$(CXX) $(filter-out -MMD -MP,$(CXXFLAGS)) -Isrc $^ $(LDLIBS) -o $@
build/%.o: src/%.cpp | build $(RAYLIB)/raylib.h
	$(CXX) $(CXXFLAGS) -c $< -o $@
build:
	mkdir -p $@
$(RAYLIB)/raylib.h:
	git clone --depth 1 --branch 5.5 https://github.com/raysan5/raylib.git vendor/raylib
$(LIB): $(RAYLIB)/raylib.h
	$(MAKE) -C $(RAYLIB) PLATFORM=PLATFORM_DESKTOP
clean:
	rm -f build/story-stills build/night-rehearsal build/test-palette build/fight-practice build/portraits build/readthrough build/test-town-instrumented build/test-logic-instrumented build/case/asan/*.o build/case/asan/*.d
	rm -f $(PROGRAM) build/silhouettes $(OBJECTS) $(OBJECTS:.o=.d)
	rm -f build/story-desk build/story-atlas build/story-routes build/test-story build/test-play build/test-desk build/test-visibility build/compare-visibility build/qa/offscreen.o build/eisenberg-offscreen
-include $(OBJECTS:.o=.d)

ifeq ($(shell uname -s),Darwin)
export MACOSX_DEPLOYMENT_TARGET ?= 12.0
APP := Eisenberg.app/Contents
# Test-only CGL backend. Keep its objects out of the normal game, the
# model-inspection tools and the bundled app.
.PHONY: test-play test-offscreen test-desk test-sanitized
# Instrument all C++ translation units together. The vendor C library
# remains the same as in the normal build and the app never links these.
SAN := $(filter-out -O2,$(CXXFLAGS)) -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -Isrc -Itools
SANOBJ := $(filter-out build/case/asan/main.o,$(SOURCES:src/%.cpp=build/case/asan/%.o))
build/case/asan/%.o: src/%.cpp
	mkdir -p build/case/asan
	$(CXX) $(SAN) -c $< -o $@
build/test-town-instrumented: tests/play.cpp tests/incident_walk.h tests/full_evening.h tests/night_walk.h tools/story_paths.h build/qa/offscreen.o $(SANOBJ) $(LIB)
	$(CXX) $(filter-out -MMD -MP,$(SAN)) $(filter-out %.h,$^) $(LDLIBS) -o $@
build/test-logic-instrumented: tests/story_tests.cpp tests/night_rules.h tests/continuity.h tools/desk_model.h tools/story_paths.h $(patsubst build/%.o,build/case/asan/%.o,$(STORY) build/fight.o)
	$(CXX) $(filter-out -MMD -MP,$(SAN)) $(filter-out %.h,$^) -o $@
test-sanitized: build/test-town-instrumented build/test-logic-instrumented
	./build/test-logic-instrumented
	./build/test-town-instrumented
-include $(SANOBJ:.o=.d)
build/test-desk: $(DESK) $(STORY) $(LIB) build/qa/offscreen.o
	$(CXX) $(filter-out -MMD -MP,$(CXXFLAGS)) -DEISENBERG_TEST_INPUT -Isrc $< $(STORY) build/qa/offscreen.o $(LIB) $(LDLIBS) -o $@
test-desk: build/test-desk
	./build/test-desk --test
build/qa/offscreen.o: tests/offscreen.c $(RAYLIB)/rcore.c | build
	mkdir -p build/qa
	$(CC) -O2 -I$(RAYLIB) -DGRAPHICS_API_OPENGL_33 -c $< -o $@
build/test-play: tests/play.cpp tests/incident_walk.h tests/full_evening.h tests/night_walk.h tools/story_paths.h build/qa/offscreen.o $(filter-out build/main.o,$(OBJECTS)) $(LIB)
	$(CXX) $(filter-out -MMD -MP,$(CXXFLAGS)) -Isrc -Itools $(filter-out %.h,$^) $(LDLIBS) -o $@
test-play: build/test-play
	./build/test-play
.PHONY: test-visibility study-visibility
build/compare-visibility: tools/visibility_study.cpp src/shaders.h build/qa/offscreen.o $(filter-out build/main.o,$(OBJECTS)) $(LIB)
	$(CXX) $(filter-out -MMD -MP,$(CXXFLAGS)) -Isrc $(filter-out %.h,$^) $(LDLIBS) -o $@
study-visibility: build/compare-visibility
	./build/compare-visibility
build/test-visibility: tests/visibility.cpp build/qa/offscreen.o $(filter-out build/main.o,$(OBJECTS)) $(LIB)
	$(CXX) $(filter-out -MMD -MP,$(CXXFLAGS)) -Isrc $^ $(LDLIBS) -o $@
test-visibility: test-roofs build/test-visibility
	./build/test-visibility
build/eisenberg-offscreen: build/qa/offscreen.o $(OBJECTS) $(LIB)
	$(CXX) $^ $(LDLIBS) -o $@
test-offscreen: test-story build/eisenberg-offscreen
	./build/eisenberg-offscreen --test
.PHONY: app app-offscreen app-bundle icon install test-app test-installed
test-app:
	python3 tests/package.py
test-installed:
	python3 tests/package.py --installed
app-offscreen: build/eisenberg-offscreen
	$(MAKE) app-bundle ASSET_CHECK_FLAGS=--offscreen
icon: build/icon
	./build/icon
	iconutil -c icns build/Eisenberg.iconset -o assets/Eisenberg.icns
build/icon: tools/icon.cpp $(LIB) | build
	$(CXX) $(CXXFLAGS) $^ $(LDLIBS) -o $@
app-bundle: $(PROGRAM) assets/Info.plist assets/Eisenberg.icns validate-story
	tools/asset check $(ASSET_CHECK_FLAGS)
	mkdir -p $(APP)/MacOS $(APP)/Resources
	cp $(PROGRAM) $(APP)/MacOS/Eisenberg.new
	mv -f $(APP)/MacOS/Eisenberg.new $(APP)/MacOS/Eisenberg
	cp assets/Info.plist $(APP)/Info.plist
	cp assets/Eisenberg.icns $(APP)/Resources/
	cp vendor/raylib/LICENSE $(APP)/Resources/Raylib.txt
	mkdir -p $(APP)/Resources/assets/scenes
	cp assets/scenes/town.txt assets/scenes/rooms.txt $(APP)/Resources/assets/scenes/
	mkdir -p $(APP)/Resources/assets/story
	rsync -rt --checksum --delete --include='*.story' --exclude='*' assets/story/ $(APP)/Resources/assets/story/
	mkdir -p $(APP)/Resources/assets/painting $(APP)/Resources/assets/illustration
	cp assets/painting/*.png $(APP)/Resources/assets/painting/
	cp assets/illustration/residents.png assets/illustration/visitors.png assets/illustration/ridge.png $(APP)/Resources/assets/illustration/
	mkdir -p $(APP)/Resources/assets/illustration/night $(APP)/Resources/assets/illustration/december
	mkdir -p $(APP)/Resources/assets/illustration/people
	cp assets/illustration/people/*.png $(APP)/Resources/assets/illustration/people/
	cp assets/illustration/december/franz.png assets/illustration/december/telefonistin.png assets/illustration/december/print.png assets/illustration/december/contact.png $(APP)/Resources/assets/illustration/december/
	cp assets/illustration/night/*.png $(APP)/Resources/assets/illustration/night/
	cp assets/ART-CREDITS.md $(APP)/Resources/Art-Credits.md
	@set -e; for name in $$(awk 'NF && $$1 !~ /^#/ {print $$1}' assets/scenes/town.txt | sort -u); do \
	    mkdir -p "$(APP)/Resources/assets/models/$$name"; \
	    cp "assets/models/$$name/$$name.glb" "$(APP)/Resources/assets/models/$$name/"; \
	done
	codesign --force --sign - Eisenberg.app
	codesign --verify --strict Eisenberg.app
app: app-bundle
	@tools/install-app --refresh
install: app-bundle
	@tools/install-app
endif
