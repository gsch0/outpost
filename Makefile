CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -g
INCLUDES := -Ilibs/SFML-2.5.1/include -I/c/mingw64/include
LDFLAGS := -Llibs/SFML-2.5.1/lib -L/c/mingw64/lib
LIBS := -lsfml-graphics -lsfml-window -lsfml-system -lenet -lws2_32 -lwinmm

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
	del /Q $(subst /,\,$(CLIENT_OBJS)) $(subst /,\,$(SERVER_OBJS)) 2>NUL || exit 0
	del /Q client.exe server.exe 2>NUL || exit 0
	
.PHONY: all clean
