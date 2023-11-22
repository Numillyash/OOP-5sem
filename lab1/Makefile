CXX="C:\Program Files\LLVM\bin\clang++"
CFLAGS=-g -Wall -Wextra -O0
LDFLAGS=
SOURCES=main-1.cpp MyString.cpp
OBJECTS=$(SOURCES:.cpp=.o)
EXECUTABLE=work.exe

all: $(EXECUTABLE)
	.\$(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	"$(CXX)" $(LDFLAGS) $(OBJECTS) -o $@

%.o: %.cpp
	$(CXX) $(CFLAGS) -c $< -o $@
