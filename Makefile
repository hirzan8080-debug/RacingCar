# ============================================================
#  Makefile  -  Racing Car (SFML 2.x)
#  Gunakan:  make         -> build
#            make run     -> build & jalankan
#            make clean   -> bersihkan
# ============================================================

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -O2
LIBS     = -lsfml-graphics -lsfml-window -lsfml-audio -lsfml-system

TARGET   = RacingCar
SRCS     = main.cpp Game.cpp Menu_State.cpp Game_State.cpp Option_State.cpp
OBJS     = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

run: all
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all run clean
