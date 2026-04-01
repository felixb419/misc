CXX := gcc
CXXFLAGS := -g -Wpedantic

netviz: netviz.c
	$(CXX) $(CXXFLAGS) -o $@ $^ -lreadline -lhistory -lncurses
