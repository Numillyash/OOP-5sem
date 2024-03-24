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

LIB_DIR=C:\Users\Georgul\Desktop\OOP-5sem\lab3\PDCurses-3.9\wincon
LIB_NAME=pdcurses
LDFLAGS=-L$(LIB_DIR) -l$(LIB_NAME)

CFLAGS=-Wall -Wextra -O3
SOURCES=main.cpp MyString.cpp Adapter.cpp controller.cpp model.cpp View.cpp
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