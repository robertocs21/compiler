CXX = g++
CXXFLAGS = -std=c++17 -Wall -g
LEX = flex
YACC = bison

TARGET = iot_compiler
SOURCES = main.cpp ast.cpp device.cpp interpreter.cpp
OBJECTS = $(SOURCES:.cpp=.o)
GENERATED = lexer.cpp parser.tab.cpp parser.tab.h

all: $(TARGET)

$(TARGET): parser.tab.o lexer.o $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

parser.tab.cpp parser.tab.h: parser.y
	$(YACC) -d -o parser.tab.cpp --defines=parser.tab.h $<

lexer.cpp: lexer.l parser.tab.h
	$(LEX) -o $@ $<

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f $(TARGET) $(OBJECTS) lexer.o parser.tab.o $(GENERATED)
	rm -f *.output

.PHONY: all clean