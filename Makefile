CXX      := g++
CXXFLAGS := -std=c++20 -O2 -Wall -Wextra -Isrc
AR       := ar
ARFLAGS  := rcs

SRC_DIR  := src
BUILD    := build
LIB      := $(BUILD)/libmath.a
TEST     := $(BUILD)/test

SRCS     := $(wildcard $(SRC_DIR)/*.cpp)
OBJS     := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD)/%.o,$(SRCS))
DEPS     := $(OBJS:.o=.d)

HDRS     := $(wildcard $(SRC_DIR)/*.hpp)

.PHONY: all clean test run

all: $(LIB)

$(LIB): $(OBJS)
	@mkdir -p $(@D)
	$(AR) $(ARFLAGS) $@ $^

$(BUILD)/%.o: $(SRC_DIR)/%.cpp $(HDRS)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

$(TEST): main.cpp $(LIB)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) main.cpp -L$(BUILD) -lmath -o $@

test: $(TEST)
	./$(TEST)

run: test

clean:
	rm -rf $(BUILD)

-include $(DEPS)