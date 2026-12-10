# Brick Breaker (18 - Casse-briques) Makefile
# Built with MSYS2 UCRT64 g++ and SFML 3.x

UCRT_ROOT := C:/msys64/ucrt64
CXX       := $(UCRT_ROOT)/bin/g++.exe
CXXFLAGS  := -std=c++17 -O2 -Wall -Wextra -I$(UCRT_ROOT)/include -Isrc
LDFLAGS   := -L$(UCRT_ROOT)/lib
LIBS      := -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system

BIN_DIR   := bin
TARGET    := $(BIN_DIR)/brick_breaker.exe
SRCS      := src/main.cpp \
             src/Localization.cpp \
             src/UI.cpp \
             src/SoundManager.cpp \
             src/LevelLoader.cpp \
             src/Entities.cpp \
             src/Game.cpp
OBJS      := $(SRCS:.cpp=.o)

.PHONY: all clean test

all: $(TARGET)

$(TARGET): $(OBJS)
	@if not exist "$(BIN_DIR)" mkdir "$(BIN_DIR)"
	$(CXX) $(OBJS) -o $(TARGET) $(LDFLAGS) $(LIBS)

src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

test: $(TARGET)
	./$(TARGET) --self-test

clean:
	del /Q src\*.o bin\brick_breaker.exe 2>nul || true
