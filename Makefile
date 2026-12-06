<<<<<<< HEAD
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -g -Iinclude

BUILD_DIR = build
SRC = $(wildcard src/*.cpp)
OBJ = $(patsubst src/%.cpp,$(BUILD_DIR)/%.o,$(SRC))
TARGET = $(BUILD_DIR)/matriculas

$(TARGET): $(OBJ)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(BUILD_DIR)/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@

sistemaMatriculas: $(TARGET)
	./$(TARGET)

clean:
	rm -rf $(BUILD_DIR)

.PHONY: sistemaMatriculas clean
=======
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -g -Iinclude

SRC = $(wildcard src/*.cpp)
OBJ = $(SRC:.cpp=.o)

matriculas: $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) matriculas
>>>>>>> c19b8a35820d440d8a3e69367882faa90e29caff
