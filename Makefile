LATEXCMD = uplatex -shell-escape -interaction=nonstopmode -halt-on-error -output-directory build/
DVIPDFCMD = dvipdfmx
export TEXINPUTS=.:content/tex/:
export max_print_line = 1048576
export KACTL_CPP ?= $(shell if cpp -P -fpreprocessed </dev/null >/dev/null 2>&1; then echo cpp; else echo cpp-16; fi)

help:
	@echo "This makefile builds KACTL (KTH Algorithm Competition Template Library)"
	@echo ""
	@echo "Available commands are:"
	@echo "	make fast		- to build KACTL, quickly (only runs LaTeX once)"
	@echo "	make kactl		- to build KACTL"
	@echo "	make clean		- to clean up the build process"
	@echo "	make veryclean		- to clean up and remove kactl.pdf"
	@echo "	make test		- to run all the stress tests in stress-tests/"
	@echo "	make test-compiles	- to test compiling all headers"
	@echo "	make help		- to show this information"
	@echo "	make showexcluded	- to show files that are not included in the doc"
	@echo ""
	@echo "For more information see the file 'doc/README'"

fast: | build
	$(LATEXCMD) content/kactl.tex </dev/null
	$(DVIPDFCMD) -o build/kactl.pdf build/kactl.dvi
	cp build/kactl.pdf kactl.pdf

kactl: test-session.pdf | build
	$(LATEXCMD) content/kactl.tex && $(LATEXCMD) content/kactl.tex
	$(DVIPDFCMD) -o build/kactl.pdf build/kactl.dvi
	cp build/kactl.pdf kactl.pdf

clean:
	cd build && rm -f kactl.aux kactl.log kactl.tmp kactl.toc kactl.pdf kactl.ptc

veryclean: clean
	rm -f kactl.pdf test-session.pdf

.PHONY: help fast kactl clean veryclean

build:
	mkdir -p build/

test:
	CXX="$(CXX)" ./doc/scripts/run-all.sh .

test-compiles:
	CXX="$(CXX)" ./doc/scripts/compile-all.sh .

test-session.pdf: content/test-session/test-session.tex content/test-session/chapter.tex | build
	$(LATEXCMD) content/test-session/test-session.tex
	$(DVIPDFCMD) -o build/test-session.pdf build/test-session.dvi
	cp build/test-session.pdf test-session.pdf

showexcluded: build
	grep -RoPh '^\s*\\kactlimport{\K.*' content/ | sed 's/.$$//' > build/headers_included
	find ./content -name "*.h" -o -name "*.py" -o -name "*.java" | grep -vFf build/headers_included
