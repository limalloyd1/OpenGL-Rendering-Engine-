CXX      := g++
CC       := gcc
TARGET   := game

# Headers (Camera.h, controller.h, gl.h, Model.h, Shader.h, window.h, etc.)
# live in src/include.
# -MMD -MP makes the compiler write a .d file next to each object listing
# every header it included, so editing a header rebuilds what depends on it.
DEPFLAGS := -MMD -MP

# Dear ImGui (SDL2 + OpenGL3 backends). Change this if it lives elsewhere.
IMGUI_DIR  := src/include/imgui
IMGUI_SRCS := $(addprefix $(IMGUI_DIR)/, \
              imgui.cpp imgui_demo.cpp imgui_draw.cpp imgui_tables.cpp imgui_widgets.cpp \
              backends/imgui_impl_sdl2.cpp backends/imgui_impl_opengl3.cpp)

CXXFLAGS := -std=c++17 -Wall -Wextra -g -Isrc/include $(DEPFLAGS) \
            -I$(IMGUI_DIR) -I$(IMGUI_DIR)/backends \
            $(shell pkg-config --cflags sdl2 assimp)
CFLAGS   := -Wall -g -Isrc/include $(DEPFLAGS)

# Libraries: SDL2, SDL2_gfx (for SDL2_gfx_Primitives.h), Assimp, OpenGL
LDFLAGS  := $(shell pkg-config --libs sdl2 assimp) -lSDL2_gfx -lGL -ldl -lm

CPP_SRCS := $(wildcard src/*.cpp) $(IMGUI_SRCS)
C_SRCS   := $(wildcard src/include/*.c)
HEADERS  := $(wildcard src/*.h src/include/*.h)
OBJS     := $(CPP_SRCS:.cpp=.o) $(C_SRCS:.c=.o)
DEPS     := $(OBJS:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $@ $(LDFLAGS)

# $(HEADERS) is an order-only prerequisite: it fails early if a listed
# header is missing, while the .d files handle the real rebuild tracking.
%.o: %.cpp | $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

%.o: %.c | $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(DEPS) $(TARGET)

# Pull in the generated header dependencies (ignored if they don't exist yet)
-include $(DEPS)

.PHONY: all run clean
