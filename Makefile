CXX = g++
CXXFLAGS = -std=c++17 -O2

TARGET = simulator
SRC = main.cpp

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRC)

run:
	./$(TARGET) input.txt

clean:
	rm -f $(TARGET)