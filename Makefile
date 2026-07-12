CXX = g++
CXXFLAGS = -Wall -std=c++11

SRCS = main.cpp student_manager.cpp
TARGET = sms

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -f $(TARGET) *.o
