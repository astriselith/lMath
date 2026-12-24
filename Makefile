CXX      := clang++
CXXFLAGS := -std=c++17 -O0 -Wall -Wextra -Isrc
AR       := ar
ARFLAGS  := rcs

SRC_DIR  := src
BUILD    := build
LIB      := $(BUILD)/libmath.a
SHARED   := $(BUILD)/std_math.so

SRCS     := $(wildcard $(SRC_DIR)/*.cpp)
SHARED_OBJS := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD)/shared/%.o,$(SRCS))
OBJS     := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD)/%.o,$(SRCS))
DEPS     := $(OBJS:.o=.d)
SHARED_DEPS := $(SHARED_OBJS:.o=.d)

HDRS     := $(wildcard $(SRC_DIR)/*.hpp)

.PHONY: all clean shared test-shared

all: $(LIB) $(SHARED)
shared: $(SHARED)

test-shared: $(SHARED) tests/shared_smoke.cpp
	$(CXX) $(CXXFLAGS) -I$(SRC_DIR) tests/shared_smoke.cpp -L$(BUILD) -Wl,-rpath,$(abspath $(BUILD)) -l:std_math.so -o $(BUILD)/shared_smoke
	$(BUILD)/shared_smoke

$(LIB): $(OBJS)
	@mkdir -p $(@D)
	$(AR) $(ARFLAGS) $@ $^

$(SHARED): $(SHARED_OBJS)
	$(CXX) -shared -o $@ $^

$(BUILD)/shared/%.o: $(SRC_DIR)/%.cpp $(HDRS)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -fPIC -MMD -MP -c $< -o $@

$(BUILD)/%.o: $(SRC_DIR)/%.cpp $(HDRS)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf $(BUILD)

-include $(DEPS) $(SHARED_DEPS)
