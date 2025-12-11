CXX = g++
CXXFLAGS = -std=c++17 -O3 -Wall -Wextra

TARGET = compressor
SRCS = main.cpp huffman.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	del $(OBJS) $(TARGET).exe
