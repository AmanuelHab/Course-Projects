CXX := g++
CXXFLAGS := -std=c++20 -g -Wall -Wextra
SFML_DIR := C:/Users/amanu/SFML
INCLUDES := -I$(SFML_DIR)/include
LDFLAGS := -L$(SFML_DIR)/lib
LIBS := -lsfml-graphics-s -lsfml-window-s -lsfml-system-s -lfreetype -lopengl32 -lwinmm -lgdi32
DEFINES := -DSFML_STATIC

TARGET := main.exe
SRCS := main.cpp
HEADERS := board.h

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(DEFINES) $(INCLUDES) $(SRCS) -o $(TARGET) $(LDFLAGS) $(LIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	cmd /c "if exist $(TARGET) del /Q $(TARGET)"
