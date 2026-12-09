CXX      := clang++
CXXFLAGS := -std=c++17 -O0 -Wall -Wextra -Isrc
AR       := ar
ARFLAGS  := rcs

SRC_DIR  := src
BUILD    := build
LIB      := $(BUILD)/libmath.a

SRCS     := $(wildcard $(SRC_DIR)/*.cpp)
OBJS     := $(patsubst $(SRC_DIR)/%.cpp,$(BUILD)/%.o,$(SRCS))
DEPS     := $(OBJS:.o=.d)

HDRS     := $(wildcard $(SRC_DIR)/*.hpp)

.PHONY: all clean

all: $(LIB)

$(LIB): $(OBJS)
	@mkdir -p $(@D)
	$(AR) $(ARFLAGS) $@ $^

$(BUILD)/%.o: $(SRC_DIR)/%.cpp $(HDRS)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

clean:
	rm -rf $(BUILD)

-include $(DEPS)
