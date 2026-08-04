CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I./sdl2_local/include
LDFLAGS = -L./sdl2_local/lib64 -L./sdl2_local/lib -Wl,-rpath,$(CURDIR)/sdl2_local/lib64 -Wl,-rpath,$(CURDIR)/sdl2_local/lib -lSDL2

all: game

game: main.cpp Game.cpp Bird.cpp Pipe.cpp 
	$(CXX) $(CXXFLAGS) main.cpp Game.cpp Bird.cpp Pipe.cpp -o game $(LDFLAGS)

clean:
	rm -f game

