
# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -std=c++17 -Wall -Wextra -g

# Project directories
OUTPUT = output
SRC = src
INCLUDE = include

# Windows configuration
ifeq ($(OS),Windows_NT)
    MAIN = main.exe
    RM = del /Q /F
    MD = if not exist "$(OUTPUT)" mkdir "$(OUTPUT)"
    EXEC_CMD = $(OUTPUT)\$(MAIN)
else
    MAIN = main
    RM = rm -f
    MD = mkdir -p $(OUTPUT)
    EXEC_CMD = ./$(OUTPUT)/$(MAIN)
endif

# Header include directory
INCLUDES = -I$(INCLUDE)

# Get libcurl compiler and linker flags
CURL_CFLAGS = $(shell pkg-config --cflags libcurl)
CURL_LIBS = $(shell pkg-config --libs libcurl)

# Add libcurl compiler flags
CXXFLAGS += $(CURL_CFLAGS)

# Link libraries
LIBS = $(CURL_LIBS)

# Source files
SOURCES = $(wildcard $(SRC)/*.cpp)

# Object files
OBJECTS = $(patsubst $(SRC)/%.cpp,$(OUTPUT)/%.o,$(SOURCES))

# Dependency files
DEPS = $(OBJECTS:.o=.d)

# Final executable
OUTPUTMAIN = $(OUTPUT)/$(MAIN)


# =========================
# Build rules
# =========================

.PHONY: all clean run

all: $(OUTPUT) $(OUTPUTMAIN)
	@echo Build complete!

# Create output directory
$(OUTPUT):
	$(MD)

# Link object files
$(OUTPUTMAIN): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o $@ $^ $(LIBS)

# Compile source files
$(OUTPUT)/%.o: $(SRC)/%.cpp | $(OUTPUT)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -MMD -MP -c $< -o $@

# Automatically include header dependencies
-include $(DEPS)


# =========================
# Utility rules
# =========================

clean:
ifeq ($(OS),Windows_NT)
	-$(RM) $(OUTPUT)\*.o 2>NUL
	-$(RM) $(OUTPUT)\*.d 2>NUL
	-$(RM) $(OUTPUT)\$(MAIN) 2>NUL
else
	$(RM) $(OUTPUT)/*.o $(OUTPUT)/*.d $(OUTPUT)/$(MAIN)
endif
	@echo Cleanup complete!

run: all
	$(EXEC_CMD)
