PROGRAMM_NAME=lab_1

ifeq ($(OS),Windows_NT)
    # Команды для Windows
    CXX="C:\Program Files\LLVM\bin\clang++"
	DELETE_COMMAND=del
	DELETE_END="2> nul"
	EXECUTABLE=${PROGRAMM_NAME}.exe
	RUN_CMD = .\$(EXECUTABLE)
else
    # Команды для Unix-подобных систем
    CXX=clang++
	DELETE_COMMAND=rm -f
	DELETE_END=
	EXECUTABLE=${PROGRAMM_NAME}.elf
	RUN_CMD = ./$(EXECUTABLE)
endif	

CFLAGS=-Wall -Wextra -O3
LDFLAGS=
SOURCES=main-1.cpp MyString.cpp catch_amalgamated.cpp tests.cpp AhoCorasick.cpp
OBJECTS=$(SOURCES:.cpp=.o)

all: clean build run
	
build: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	"$(CXX)" $(LDFLAGS) $(OBJECTS) -o $@

%.o: %.cpp
	$(CXX) $(CFLAGS) -c $< -o $@

run: 
	${RUN_CMD}
clean: 
	$(DELETE_COMMAND) $(OBJECTS) $(EXECUTABLE) $(SOURCES:.cpp=.o) $(DELETE_END)