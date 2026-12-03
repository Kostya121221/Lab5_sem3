CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -Iinclude

.PHONY: all clean

all: gradebook gradebook_export

gradebook: src/main.cpp src/gradebook.cpp include/gradebook.h
	$(CXX) $(CXXFLAGS) src/main.cpp src/gradebook.cpp -o $@

gradebook_export: src/export_main.cpp src/subject_exporter.cpp include/subject_exporter.h
	$(CXX) $(CXXFLAGS) src/export_main.cpp src/subject_exporter.cpp -o $@

clean:
	rm -f gradebook gradebook_export
