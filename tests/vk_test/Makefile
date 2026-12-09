# tests/vk_test/Makefile
SHELL := /bin/bash

# ============================================================
# Caminhos — sobe dois níveis para achar a raiz
# ============================================================

ROOT     := ../..
ROOT_LIB := $(ROOT)/build/libmath.a
ROOT_SRC := $(ROOT)/src

CXX      := clang++
CXXFLAGS := -std=c++20 -O2 -Wall -Wextra -I$(ROOT_SRC)

SLANGC   := slangc
SLANGC_FLAGS := -target spirv -fvk-use-entrypoint-name

BUILD    := build
TARGET   := $(BUILD)/vk_test

# ============================================================
# Detecção de Vulkan + GLFW
# ============================================================

VULKAN_CFLAGS := $(shell pkg-config --cflags vulkan 2>/dev/null)
VULKAN_LIBS   := $(shell pkg-config --libs vulkan 2>/dev/null)
GLFW_CFLAGS   := $(shell pkg-config --cflags glfw3 2>/dev/null)
GLFW_LIBS     := $(shell pkg-config --libs glfw3 2>/dev/null)

ifeq ($(VULKAN_LIBS),)
    VULKAN_LIBS := -lvulkan
endif
ifeq ($(GLFW_LIBS),)
    GLFW_LIBS := -lglfw
endif

# ============================================================
# Shaders Slang
# ============================================================

SHADER_SRC := shaders/shader.slang
SHADERS    := $(BUILD)/shaders/shader.vert.spv \
              $(BUILD)/shaders/shader.frag.spv

# ============================================================
# Regras
# ============================================================

.PHONY: all clean run check shaders

all: $(TARGET) $(SHADERS)

# Garante que a lib da raiz está compilada
$(ROOT_LIB):
	@echo "[vk_test] compilando lib da raiz..."
	@$(MAKE) -C $(ROOT) all

# Executável
$(TARGET): vk_test.cpp $(ROOT_LIB)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(VULKAN_CFLAGS) $(GLFW_CFLAGS) \
	       vk_test.cpp \
	       $(ROOT_LIB) \
	       $(VULKAN_LIBS) $(GLFW_LIBS) -o $@

# Shaders Slang → SPIR-V
$(BUILD)/shaders/shader.vert.spv: $(SHADER_SRC)
	@mkdir -p $(@D)
	$(SLANGC) $< $(SLANGC_FLAGS) -entry vertexMain   -stage vertex   -o $@
	@if command -v spirv-val >/dev/null 2>&1; then \
	    spirv-val --target-env vulkan1.2 $@ >/dev/null && echo "  [OK] $@"; \
	fi

$(BUILD)/shaders/shader.frag.spv: $(SHADER_SRC)
	@mkdir -p $(@D)
	$(SLANGC) $< $(SLANGC_FLAGS) -entry fragmentMain -stage fragment -o $@
	@if command -v spirv-val >/dev/null 2>&1; then \
	    spirv-val --target-env vulkan1.2 $@ >/dev/null && echo "  [OK] $@"; \
	fi

shaders: $(SHADERS)

run: all
	cd $(BUILD) && ./vk_test

clean:
	rm -rf $(BUILD)

# ============================================================
# Diagnóstico
# ============================================================

check:
	@echo "=== Vulkan ==="
	@pkg-config --exists vulkan && echo "  pkg-config: vulkan OK" || echo "  pkg-config: vulkan AUSENTE"
	@echo ""
	@echo "=== GLFW ==="
	@pkg-config --exists glfw3 && echo "  pkg-config: glfw3 OK" || echo "  pkg-config: glfw3 AUSENTE"
	@echo ""
	@echo "=== Slang ==="
	@if command -v slangc >/dev/null 2>&1; then \
	    echo "  slangc em: $$(command -v slangc)"; \
	    echo "  versão: $$(dpkg -l slang-compiler 2>/dev/null | awk '/^ii/ {print $$3}')"; \
	else \
	    echo "  slangc NÃO encontrado"; \
	fi
	@echo ""
	@echo "=== spirv-val ==="
	@command -v spirv-val >/dev/null 2>&1 && echo "  spirv-val OK" || echo "  spirv-val AUSENTE"
	@echo ""
	@echo "=== lib da raiz ==="
	@if [ -f $(ROOT_LIB) ]; then \
	    echo "  $(ROOT_LIB) existe"; \
	else \
	    echo "  $(ROOT_LIB) ainda não foi compilada"; \
	    echo "  rode 'make -C $(ROOT) all' primeiro"; \
	fi
