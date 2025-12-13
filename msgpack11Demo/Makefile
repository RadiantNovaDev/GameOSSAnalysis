CXX = g++
CXXFLAGS = -std=c++11 -Wall -I..
LDFLAGS = 

TARGET = msgpack_tool
SOURCES = msgpack_tool.cpp ../msgpack11/msgpack11.cpp
OBJECTS = $(SOURCES:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET) $(TARGET).exe

.PHONY: all clean
