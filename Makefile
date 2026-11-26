CXX = g++
PYTHON = python3
STD ?= c++20
OUT = build/$(STD)
FLAGS = -std=$(STD) -Wall -Werror -Wsign-compare
SANFLAGS = -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer
TASKS := $(basename $(notdir $(wildcard src/*.cpp)))
CASES ?= 400
SEED ?= 26

.PHONY: all sanitized test test-san stress check doctor
all: $(addprefix $(OUT)/release/,$(TASKS))
sanitized: $(addprefix $(OUT)/sanitized/,$(TASKS))

$(OUT)/release/%: src/%.cpp Makefile
	@mkdir -p $(@D)
	$(CXX) $(FLAGS) -O2 $< -o $@

$(OUT)/sanitized/%: src/%.cpp Makefile
	@mkdir -p $(@D)
	$(CXX) $(FLAGS) -O2 $(SANFLAGS) $< -o $@

$(OUT)/debug/%: src/%.cpp Makefile
	@mkdir -p $(@D)
	$(CXX) $(FLAGS) -Og -g3 $< -o $@

sample-%: $(OUT)/release/% samples/%.in
	$< < samples/$*.in

.PRECIOUS: $(OUT)/release/%

test: all
	$(PYTHON) tests/check.py $(OUT)/release --cases $(CASES) --seed $(SEED)

test-san: sanitized
	$(PYTHON) tests/check.py $(OUT)/sanitized --cases 25 --seed $(SEED)

stress: all
	$(PYTHON) tests/check.py $(OUT)/release --stress

check: test test-san stress

doctor:
	STD="$(STD)" bash setup.sh
