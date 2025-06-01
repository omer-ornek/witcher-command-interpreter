# ------------ configuration ------------
CXX  := g++
CXXFLAGS := -std=c++17
EXEC := witchertracker
SRC  := $(wildcard src/*.cpp)

# ------------ build rules --------------
$(EXEC):
	$(CXX) $(CXXFLAGS) $(SRC) -o $(EXEC)

# ------------ helper targets ----------
grade: $(EXEC)
	python3 test/grader.py ./$(EXEC) test-cases

clean:
	rm -f $(EXEC)

.PHONY: clean grade