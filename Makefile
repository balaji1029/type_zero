CXX := g++
CXXFLAGS := -Wall -Wextra -Werror -std=c++23 -O2
TEST_CXXFLAGS := -Wall -Wextra -Werror -std=c++23 -g

BUILD_DIR := build
SRC_DIR := src
INCLUDE_DIR := include
TEST_DIR := tests


SRC := $(wildcard $(SRC_DIR)/*.cpp)
OBJ := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD_DIR)/%.o,$(SRC))
TARGET := $(BUILD_DIR)/main

TEST_SRC := $(wildcard $(TEST_DIR)/*.cpp)
TEST_OBJ := $(patsubst $(TEST_DIR)/%.cpp,$(BUILD_DIR)/%.test.o,$(TEST_SRC))
TEST_TARGETS := $(patsubst $(TEST_DIR)/%.cpp,$(BUILD_DIR)/%.test,$(TEST_SRC))

.PHONY: all clean run test

all: $(TARGET)

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -I$(INCLUDE_DIR) -c $< -o $@

$(BUILD_DIR)/%.test.o: $(TEST_DIR)/%.cpp | $(BUILD_DIR)
	$(CXX) $(TEST_CXXFLAGS) -I$(INCLUDE_DIR) -I$(TEST_DIR) -c $< -o $@

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.test: $(BUILD_DIR)/%.test.o $(OBJ) | $(BUILD_DIR)
	@echo "Linking test: $@"
	$(CXX) $(TEST_CXXFLAGS) $^ -o $@ $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

test: $(TEST_TARGETS)
	@echo "Running tests..."
	@for test in $(TEST_TARGETS); do \
		echo "Running $$test..."; \
		./$$test || exit 1; \
	done

clean:
	rm -rf $(BUILD_DIR)

