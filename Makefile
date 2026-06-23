CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

# Homebrew SFML 2 path detection
SFML_PREFIX_BREW = /opt/homebrew/opt/sfml@2
ifneq ($(wildcard $(SFML_PREFIX_BREW)),)
    CXXFLAGS += -I$(SFML_PREFIX_BREW)/include
    LDFLAGS += -L$(SFML_PREFIX_BREW)/lib
endif

LIBS = -lsfml-graphics -lsfml-window -lsfml-system

SRCS = pong.cpp bat.cpp ball.cpp
OBJS = $(SRCS:.cpp=.o)
TARGET = pong_game

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $(OBJS) -o $(TARGET) $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
