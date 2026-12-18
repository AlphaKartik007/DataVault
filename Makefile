
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -MMD -MP

SOURCES = src/main.cpp \
          src/parser.cpp \
          src/database.cpp \
          src/formatter.cpp \
          src/commands/commandHandler.cpp

OBJECTS = $(patsubst src/%.cpp, build/%.o, $(SOURCES))
DEPS = $(OBJECTS:.o=.d)

TARGET = DataVault.exe

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET)

build/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

-include $(DEPS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build $(TARGET)

.PHONY: all run clean
