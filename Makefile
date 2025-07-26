CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -g -static-libgcc -static-libstdc++ -DSFML_STATIC
INCLUDES := -Ilibs/SFML-2.5.1/include -I/c/mingw64/include
LDFLAGS := -static -Llibs/SFML-2.5.1/lib -L/c/mingw64/lib

LIBS := -lsfml-graphics-s -lsfml-window-s -lsfml-system-s -lenet \
        -lws2_32 -lwinmm -lgdi32 -lfreetype -lopengl32 \
        -luser32 -lkernel32 -ladvapi32 -lshell32

# Sources client (inclut Client/main.cpp)
CLIENT_SRC := $(wildcard Client/*.cpp) $(wildcard Network/*.cpp)
CLIENT_OBJS := $(CLIENT_SRC:.cpp=.o)

# Sources serveur (inclut Server/main.cpp)
SERVER_SRC := $(wildcard Server/*.cpp) $(wildcard Network/*.cpp)
SERVER_OBJS := $(SERVER_SRC:.cpp=.o)

all: client.exe server.exe

client.exe: $(CLIENT_OBJS)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $@ $^ $(LIBS)

server.exe: $(SERVER_OBJS)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) -o $@ $^ $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f Client/*.o Server/*.o Network/*.o client.exe server.exe

.PHONY: all clean
