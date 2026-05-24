CC := clang
CXX := clang++
FC := gfortran

CFLAGS := -std=c17 -g -O0 -Wall -Wextra -pedantic
CXXFLAGS := -std=c++17 -g -O0 -Wall -Wextra -pedantic
SDKROOT := $(shell xcrun --show-sdk-path)
FFLAGS := -g -O0 -Wall -Wextra -isysroot $(SDKROOT)
FLDFLAGS := -Wl,-syslibroot,$(SDKROOT)

BIN_DIR := bin
OBJ_DIR := obj
DEP_DIR := dep
SRC_DIR := src

FORTRAN_SRC := $(wildcard $(SRC_DIR)/fortran/*.f90)
C_SRC := $(wildcard $(SRC_DIR)/c/*.c)
CPP_SRC := $(wildcard $(SRC_DIR)/cpp/*.cpp)

FORTRAN_OBJ := $(patsubst $(SRC_DIR)/fortran/%.f90,$(OBJ_DIR)/fortran/%.o,$(FORTRAN_SRC))
C_OBJ := $(patsubst $(SRC_DIR)/c/%.c,$(OBJ_DIR)/c/%.o,$(C_SRC))
CPP_OBJ := $(patsubst $(SRC_DIR)/cpp/%.cpp,$(OBJ_DIR)/cpp/%.o,$(CPP_SRC))
C_DEP := $(patsubst $(SRC_DIR)/c/%.c,$(DEP_DIR)/c/%.d,$(C_SRC))
CPP_DEP := $(patsubst $(SRC_DIR)/cpp/%.cpp,$(DEP_DIR)/cpp/%.d,$(CPP_SRC))

FORTRAN_APP := $(BIN_DIR)/fortran_app
C_APP := $(BIN_DIR)/c_app
CPP_APP := $(BIN_DIR)/cpp_app

SRC ?=
SRC_EXT := $(suffix $(SRC))
SRC_NAME := $(notdir $(basename $(SRC)))
SRC_BIN := $(BIN_DIR)/$(SRC_NAME)

.PHONY: all fortran c cpp build-src run-src run-fortran run-c run-cpp clean info

all: fortran c cpp

info:
	@echo "Targets:"
	@echo "  make fortran     # Build Fortran executable"
	@echo "  make c           # Build C executable"
	@echo "  make cpp         # Build C++ executable"
	@echo "  make all         # Build all executables"
	@echo "  make build-src SRC=src/cpp/hello.cpp  # Build one source by extension"
	@echo "  make run-src SRC=src/cpp/hello.cpp    # Build and run one source file"
	@echo "  make run-fortran # Run Fortran executable"
	@echo "  make run-c       # Run C executable"
	@echo "  make run-cpp     # Run C++ executable"
	@echo "  make clean       # Remove build artifacts"

fortran: $(FORTRAN_APP)

c: $(C_APP)

cpp: $(CPP_APP)

build-src:
	@if [ -z "$(SRC)" ]; then \
		echo "Use: make build-src SRC=src/cpp/archivo.cpp"; \
		exit 1; \
	fi
	@if [ ! -f "$(SRC)" ]; then \
		echo "Source file not found: $(SRC)"; \
		exit 1; \
	fi
	mkdir -p $(BIN_DIR)
	@case "$(SRC_EXT)" in \
		.c) \
			echo "Compiling C: $(SRC) -> $(SRC_BIN)"; \
			$(CC) $(CFLAGS) "$(SRC)" -o "$(SRC_BIN)" ;; \
		.cpp|.cc|.cxx) \
			echo "Compiling C++: $(SRC) -> $(SRC_BIN)"; \
			$(CXX) $(CXXFLAGS) "$(SRC)" -o "$(SRC_BIN)" ;; \
		.f90|.f95|.f03|.f08) \
			echo "Compiling Fortran: $(SRC) -> $(SRC_BIN)"; \
			$(FC) $(FFLAGS) $(FLDFLAGS) "$(SRC)" -o "$(SRC_BIN)" ;; \
		*) \
			echo "Unsupported extension: $(SRC_EXT)"; \
			echo "Supported: .c .cpp .cc .cxx .f90 .f95 .f03 .f08"; \
			exit 1 ;; \
	esac

run-src: build-src
	./$(SRC_BIN)

$(FORTRAN_APP): $(FORTRAN_OBJ)
	mkdir -p $(BIN_DIR)
	$(FC) $(FFLAGS) $(FLDFLAGS) -o $@ $^

$(C_APP): $(C_OBJ)
	mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^

$(CPP_APP): $(CPP_OBJ)
	mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) -o $@ $^

$(OBJ_DIR)/fortran/%.o: $(SRC_DIR)/fortran/%.f90
	mkdir -p $(OBJ_DIR)/fortran
	$(FC) $(FFLAGS) -c $< -o $@

$(OBJ_DIR)/c/%.o: $(SRC_DIR)/c/%.c $(DEP_DIR)/c/%.d
	mkdir -p $(OBJ_DIR)/c
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/cpp/%.o: $(SRC_DIR)/cpp/%.cpp $(DEP_DIR)/cpp/%.d
	mkdir -p $(OBJ_DIR)/cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(DEP_DIR)/c/%.d: $(SRC_DIR)/c/%.c
	mkdir -p $(DEP_DIR)/c
	$(CC) $(CFLAGS) -MM -MT $(OBJ_DIR)/c/$*.o $< > $@

$(DEP_DIR)/cpp/%.d: $(SRC_DIR)/cpp/%.cpp
	mkdir -p $(DEP_DIR)/cpp
	$(CXX) $(CXXFLAGS) -MM -MT $(OBJ_DIR)/cpp/$*.o $< > $@

ifneq ($(MAKECMDGOALS),clean)
-include $(C_DEP) $(CPP_DEP)
endif

run-fortran: fortran
	./$(FORTRAN_APP)

run-c: c
	./$(C_APP)

run-cpp: cpp
	./$(CPP_APP)

clean:
	rm -rf $(BIN_DIR) $(OBJ_DIR) $(DEP_DIR) myapp main.d src/main
