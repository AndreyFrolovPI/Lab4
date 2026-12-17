CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
TEST_LIBS = -lUnitTest++

A = Gronsfeld
R = RouteCipher

.PHONY: all tests test clean
all: gronsfeld route

gronsfeld: $(A)/main.o $(A)/modAlphaCipher.o
	$(CXX) $(LDFLAGS) $^ -o $@

route: $(R)/main.o $(R)/RouteCipher.o
	$(CXX) $(LDFLAGS) $^ -o $@

tests: test_gronsfeld test_route

test_gronsfeld: $(A)/testModAlphaCipher.o $(A)/modAlphaCipher.o
	$(CXX) $(LDFLAGS) $^ -o $@ $(TEST_LIBS)

test_route: $(R)/testRouteCipher.o $(R)/RouteCipher.o
	$(CXX) $(LDFLAGS) $^ -o $@ $(TEST_LIBS)

test: tests
	./test_gronsfeld
	./test_route

%.o: %.cpp Makefile
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

-include $(wildcard $(A)/*.d $(R)/*.d)

clean:
	rm -f gronsfeld route test_gronsfeld test_route
	rm -f $(A)/*.o $(A)/*.d $(R)/*.o $(R)/*.d

.PHONY: docs html

# Документация обоих модулей в HTML и PDF
docs:
	cd $(A) && doxygen Doxyfile
	$(MAKE) -C $(A)/docs/latex
	test -s $(A)/docs/html/index.html && test -s $(A)/docs/latex/refman.pdf
	cd $(R) && doxygen Doxyfile
	$(MAKE) -C $(R)/docs/latex
	test -s $(R)/docs/html/index.html && test -s $(R)/docs/latex/refman.pdf

# Только HTML. Отключаем LaTeX на время запуска, сохраняя исходные Doxyfile.
html:
	cd $(A) && (cat Doxyfile && echo "GENERATE_LATEX = NO") | doxygen -
	test -s $(A)/docs/html/index.html
	cd $(R) && (cat Doxyfile && echo "GENERATE_LATEX = NO") | doxygen -
	test -s $(R)/docs/html/index.html
