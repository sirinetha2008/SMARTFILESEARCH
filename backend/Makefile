CXX      := g++
CXXFLAGS := -std=c++17 -O2 -Wall -Wextra -pthread -I.

CORE_SRCS := \
	member1_hashing/HashTable.cpp \
	member1_hashing/ExactSearch.cpp \
	member2_avl/AVLTree.cpp \
	member2_avl/SmartSearch.cpp \
	member3_bst/BST.cpp \
	member3_bst/RecordOrdering.cpp \
	member4_history/LinkedList.cpp \
	member4_history/HistoryManager.cpp \
	member4_history/FileStorage.cpp \
	member5_integration/RecordManager.cpp \
	member5_integration/ApiRoutes.cpp

.PHONY: all server tests run-tests clean

all: server tests

server: smartindex_server

smartindex_server: $(CORE_SRCS) member5_integration/main.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

tests: test_hashing test_avl test_bst test_history test_integration

test_hashing: member1_hashing/HashTable.cpp member1_hashing/ExactSearch.cpp member1_hashing/test_hashing.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

test_avl: member2_avl/AVLTree.cpp member2_avl/SmartSearch.cpp member2_avl/test_avl.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

test_bst: member3_bst/BST.cpp member3_bst/RecordOrdering.cpp member3_bst/test_bst.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

test_history: member4_history/LinkedList.cpp member4_history/HistoryManager.cpp member4_history/FileStorage.cpp member4_history/test_history.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

test_integration: $(CORE_SRCS) member5_integration/test_integration.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@

run-tests: tests
	./test_hashing
	./test_avl
	./test_bst
	./test_history
	./test_integration

clean:
	rm -f smartindex_server test_hashing test_avl test_bst test_history test_integration
