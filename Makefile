LATEXCMD = pdflatex -shell-escape -output-directory build/
export TEXINPUTS=.:content/tex/:
export max_print_line = 1048576

help:
	@echo "This makefile builds the team ICPC TRD (main.pdf)"
	@echo ""
	@echo "Available commands are:"
	@echo "	make fast		- to build main.pdf quickly (only runs LaTeX once)"
	@echo "	make main		- to build main.pdf"
	@echo "	make clean		- to clean up the build process"
	@echo "	make veryclean		- to clean up and remove main.pdf"
	@echo "	make test		- to run all the stress tests in stress-tests/"
	@echo "	make test-compiles	- to test compiling all headers"
	@echo "	make snippets		- to regenerate VS Code snippets in snippets/"
	@echo "	make snippets-check	- to verify snippets/ is up to date with content/"
	@echo "	make help		- to show this information"
	@echo "	make showexcluded	- to show files that are not included in the doc"
	@echo ""
	@echo "For more information see the file 'doc/README'"

fast: | build
	$(LATEXCMD) content/main.tex </dev/null
	cp build/main.pdf main.pdf

main: | build
	$(LATEXCMD) content/main.tex && $(LATEXCMD) content/main.tex
	cp build/main.pdf main.pdf

clean:
	cd build && rm -f main.aux main.log main.tmp main.toc main.pdf main.ptc main.out

veryclean: clean
	rm -f main.pdf

.PHONY: help fast main clean veryclean snippets snippets-check

build:
	mkdir -p build/

test:
	./doc/scripts/run-all.sh .

test-compiles:
	./doc/scripts/compile-all.sh .

showexcluded: build
	grep -RoPh '^\s*\\mainimport{\K.*' content/ | sed 's/.$$//' > build/headers_included
	find ./content -name "*.h" -o -name "*.py" -o -name "*.java" | grep -vFf build/headers_included

snippets:
	python3 scripts/generate_snippets.py

snippets-check:
	python3 scripts/generate_snippets.py --check
