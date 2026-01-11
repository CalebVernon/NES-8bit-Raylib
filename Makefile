CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -O2 -Isrc
LIBS = -L"C:/raylib/lib" -lraylib -lopengl32 -lgdi32 -lwinmm

# Add all .c files in src
SRC = $(wildcard src/*.c)

REGIONS = us
TARGETS = $(patsubst %,build/%_pc/supermariobrothers.exe,$(REGIONS))

all: $(TARGETS)

# build rule for each region
build/%_pc/supermariobrothers.exe: $(SRC)
	@echo "Building $@..."
	@mkdir -p build/$*_pc                  # create folder if missing
	$(CC) $(SRC) -o $@ $(CFLAGS) $(LIBS)
	# copy assets folder (MSYS-compatible)
	@rm -rf build/assets
	@cp -r assets build/$*_pc/assets

clean:
	@echo "Cleaning build folder..."
	@rm -rf build
