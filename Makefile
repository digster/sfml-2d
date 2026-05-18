# =============================================================================
#  Makefile  --  Build / run / debug / test the SFML 2D template (macOS).
#
#  Quick start:
#     brew install sfml      # one-time, installs SFML 3.x
#     make run               # build + launch the window
#     make test              # run the dependency-free unit tests
#     make help              # list every target
#
#  NOTE: recipe lines below are indented with TABS (required by make).
# =============================================================================

# ---- Toolchain & flags ------------------------------------------------------
CXX      := clang++
CXXSTD   := -std=c++17                     # SFML 3 requires C++17
WARN     := -Wall -Wextra -Wpedantic

# Auto-detect the Homebrew prefix:
#   Apple Silicon -> /opt/homebrew   |   Intel -> /usr/local
BREW     := $(shell brew --prefix 2>/dev/null || echo /opt/homebrew)

INCLUDES := -I$(BREW)/include -Isrc
LIBS     := -L$(BREW)/lib -lsfml-graphics -lsfml-window -lsfml-system
# rpath = where the FINISHED binary looks for the SFML dylibs at runtime.
# Omit this and the program compiles but crashes on launch.
RPATH    := -Wl,-rpath,$(BREW)/lib

# OPT is overridden by the `debug` / `release` targets below.
OPT      := -O2

CXXFLAGS  = $(CXXSTD) $(WARN) $(INCLUDES) $(OPT)
LDFLAGS  := $(LIBS) $(RPATH)

# ---- Paths ------------------------------------------------------------------
SRC_DIR   := src
BUILD_DIR := build
BIN_DIR   := bin
BIN       := $(BIN_DIR)/sfml-2d
TEST_BIN  := $(BIN_DIR)/test_draw

SRCS := $(wildcard $(SRC_DIR)/*.cpp)
OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRCS))

.DEFAULT_GOAL := build
.PHONY: build run debug release test clean help check-sfml

# ---- Build ------------------------------------------------------------------
build: check-sfml $(BIN) ## Compile the app (default target)

$(BIN): $(OBJS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)
	@echo "Built $@"

# Compile each src/*.cpp -> build/*.o (recompiles if any header changes).
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp $(wildcard $(SRC_DIR)/*.hpp)
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# ---- Run / debug / release --------------------------------------------------
run: build ## Build, then run the app
	./$(BIN)

debug: OPT := -O0 -g                       ## Debug build, launch under lldb
debug: clean build
	lldb ./$(BIN)

release: OPT := -O2 -DNDEBUG               ## Optimized build (asserts off)
release: clean build

# ---- Tests ------------------------------------------------------------------
# Only Draw.cpp is needed (no window code); links SFML for the shape types.
test: check-sfml ## Build & run the no-dependency unit tests
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXSTD) $(WARN) $(INCLUDES) -O0 \
	  tests/test_draw.cpp $(SRC_DIR)/Draw.cpp -o $(TEST_BIN) $(LDFLAGS)
	./$(TEST_BIN)

# ---- Housekeeping -----------------------------------------------------------
clean: ## Remove all build artifacts
	rm -rf $(BUILD_DIR) $(BIN_DIR)

check-sfml: ## Fail early with a hint if SFML isn't installed
	@test -f "$(BREW)/include/SFML/Graphics.hpp" || { \
	  echo "ERROR: SFML headers not found under $(BREW)/include/SFML"; \
	  echo "       Install with:  brew install sfml"; \
	  exit 1; }

help: ## Show this help
	@grep -E '^[a-zA-Z_-]+:.*?## .*$$' $(MAKEFILE_LIST) \
	  | awk 'BEGIN{FS=":.*?## "}{printf "  \033[36m%-9s\033[0m %s\n",$$1,$$2}'
