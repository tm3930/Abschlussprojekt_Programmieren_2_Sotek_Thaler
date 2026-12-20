CC = g++ # compiler to use
TARGET = main.exe # name of the exe
CFLAGS =	-std=c++17 -O2 \
			-Wall -Werror \
			-Wno-error=sign-compare -Wno-error=narrowing \
			-I thirdparty/eigen # compiler flags
LDFLAGS = # default linker flags --> empty

SRC_DIR = src
OBJ_DIR = build

SOURCES = $(wildcard $(SRC_DIR)/*.cpp)  # all *.cpp files are compiled that are in the src-folder
OBJECTS = $(patsubst $(SRC_DIR)/%.cpp, $(OBJ_DIR)/%.o, $(SOURCES)) # *.o files have same name and will be put in the build-folder

# To build TARGET we need all OBJECTS i.e. *.o-files
$(OBJ_DIR)/$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@

# To build *.o-files we compile the *.cpp files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CC) $(CFLAGS) -c $< -o $@

# adds commands "all", "run" and "clean"
.PHONY: all run
# all builds everything
all: $(OBJ_DIR)/$(TARGET)

# run runs the final executable
run: $(OBJ_DIR)/$(TARGET)
	.\$(OBJ_DIR)\$(TARGET)
