CXX = clang++
CXXFLAGS += -std=c++11 -O2 -Wall -Wextra -Wpedantic

digit-nn: main.cpp network.cpp network.hpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) main.cpp network.cpp -o $@ $(LDLIBS)

.PHONY: clean

clean:
	$(RM) digit-nn
