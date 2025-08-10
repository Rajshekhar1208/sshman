# Compiler and flags
CXX := g++ -std=c++17
CXXFLAGS := -Wall -Wextra -std=c++17 -Iincludes 

# Source files
SRC := src/cli.cpp src/main.cpp src/encryption.cpp
OBJ := $(SRC:.cpp=.o)
TARGET := sshmanager

# Default target
all: $(TARGET)

# Link object files into final binary
$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $@ -lssl -lcrypto

# Compile .cpp to .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@ 

# Clean build files
clean:
	rm -f $(OBJ) $(TARGET)

