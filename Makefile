#
# 'make'        build executable file 'main'
# 'make clean'  removes all build artifacts
# 'make run'    build and run the program
#

# Define the C++ compiler to use
CXX = g++

# Define compile-time flags (C++17, warnings, debug symbols)
CXXFLAGS := -std=c++17 -Wall -Wextra -g

# Define directories
OUTPUT := output
SRC    := src
INCLUDE:= include
LIB    := lib

# OS Detection
ifeq ($(OS),Windows_NT)
    MAIN     := main.exe
    RM       := del /q /f
    MD       := mkdir
    # Windows doesn't need './' to execute, and path separators are backslashes
    EXEC_CMD := $(OUTPUT)\$(MAIN)
    FIXPATH  = $(subst /,\,$1)
else
    MAIN     := main
    RM       := rm -f
    MD       := mkdir -p
    EXEC_CMD := ./$(OUTPUT)/$(MAIN)
    FIXPATH  = $1
endif

# Include and Library paths
INCLUDEDIRS := $(shell find $(INCLUDE) -type d 2>/dev/null || echo $(INCLUDE))
INCLUDES    := $(patsubst %,-I%, $(INCLUDEDIRS))

LIBDIRS     := $(shell find $(LIB) -type d 2>/dev/null || echo $(LIB))
# Add -lcurl for network requests. If you use nlohmann/json, it's header-only (no lib needed).
LIBS        := $(patsubst %,-L%, $(LIBDIRS)) -lcurl

# Source and Object files
# Simple wildcard is safer and keeps build logic predictable
SOURCES     := $(wildcard $(SRC)/*.cpp)
# Route object and dependency files to the output directory to keep src/ clean
OBJECTS     := $(patsubst $(SRC)/%.cpp,$(OUTPUT)/%.o,$(SOURCES))
DEPS        := $(OBJECTS:.o=.d)

#
# Build Rules
#

OUTPUTMAIN := $(OUTPUT)/$(MAIN)

all: $(OUTPUT) $(OUTPUTMAIN)
	@echo Build complete!

$(OUTPUT):
	$(MD) $(OUTPUT)

# Link the final executable
$(OUTPUTMAIN): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -o $@ $^ $(LIBS)

# Modern pattern rule: compile .cpp to .o and generate .d dependency files in the output dir
$(OUTPUT)/%.o: $(SRC)/%.cpp | $(OUTPUT)
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c -MMD $< -o $@

# Include auto-generated dependency files (ignore if they don't exist yet)
-include $(DEPS)

#
# Utility Rules
#

.PHONY: clean
clean:
	$(RM) $(call FIXPATH,$(OUTPUTMAIN))
	$(RM) $(call FIXPATH,$(OBJECTS))
	$(RM) $(call FIXPATH,$(DEPS))
	@echo Cleanup complete!

.PHONY: run
run: all
	$(EXEC_CMD)
	@echo Execution finished!