# ------------ configuration ------------
CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2
EXEC     := witchertracker

# ------------ file lists ---------------
SRCS := $(wildcard src/*.cpp src/*.c)      # all C++ and C files
OBJS := $(SRCS:%.cpp=%.o)                  # map each .cpp → .o
OBJS := $(OBJS:%.c=%.o)                    # map each .c   → .o

# ------------ build rules --------------
$(EXEC): $(OBJS)            # link step
	$(CXX) $(CXXFLAGS) $^ -o $@

# compile any C++ source  src/foo.cpp → src/foo.o
src/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# compile any C source     src/bar.c   → src/bar.o
src/%.o: src/%.c
	gcc -Wall -Wextra -O2 -c $< -o $@

# ------------ helper targets ----------
grade: $(EXEC)
	python3 test/grader.py ./$(EXEC) test-cases

clean:
	rm -f $(OBJS) $(EXEC)

.PHONY: clean grade