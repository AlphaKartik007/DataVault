
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -MMD -MP
INCLUDES = -Isrc -Isrc/database -Isrc/table -Isrc/commands

TARGET = DataVault.exe

SOURCES = src/main.cpp \
		  src/formatter.cpp\
          src/parser.cpp \
          src/database/database.cpp \
          src/table/table.cpp \
          src/commands/commandHandler.cpp\
		  src/tests/tests.cpp

OBJECTS = $(SOURCES:.cpp=.o)
DEPS = $(OBJECTS:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJECTS) $(DEPS) $(TARGET)

test:$(TARGET)
	./$(TARGET) --test
	

-include $(DEPS)

.PHONY: all run clean test
