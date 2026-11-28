CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS ?= -Ibackend/include
LDLIBS ?= -lsqlite3
ifeq ($(OS),Windows_NT)
  LDLIBS += -lws2_32
endif
BUILD := build
SRC := backend/src/engine.cpp backend/src/storage.cpp

.PHONY: all test frontend-test clean run
all: $(BUILD)/bus_dispatch

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/bus_dispatch: $(SRC) backend/src/server.cpp backend/src/main.cpp backend/include/engine.hpp backend/include/structures.hpp backend/include/server.hpp | $(BUILD)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) $(SRC) backend/src/server.cpp backend/src/main.cpp -o $@ $(LDLIBS)

$(BUILD)/test_main: $(SRC) backend/tests/test_main.cpp backend/include/engine.hpp backend/include/structures.hpp | $(BUILD)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) $(SRC) backend/tests/test_main.cpp -o $@ $(LDLIBS)

test: $(BUILD)/test_main
	./$(BUILD)/test_main
	node frontend/tests/map-layout.test.js
	node frontend/tests/navigation-routes.test.js
	node frontend/tests/select-preserve.test.js

frontend-test:
	node frontend/tests/map-layout.test.js
	node frontend/tests/navigation-routes.test.js
	node frontend/tests/select-preserve.test.js

run: $(BUILD)/bus_dispatch
	./$(BUILD)/bus_dispatch

clean:
	rm -f $(BUILD)/bus_dispatch $(BUILD)/test_main $(BUILD)/test_restore.db data/bus_dispatch.db
