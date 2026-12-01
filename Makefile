CXXFLAGS ?= -std=c++17 -Og -Wall -Wextra -Wshadow -Wconversion
SESSION_FILE ?= .session

SRCS := $(wildcard $(or $(YEAR),[0-9][0-9][0-9][0-9])/$(or $(DAY),*)/*.cpp)
BINS := $(patsubst %.cpp,build/%,$(SRCS))

PART ?= 1

ifneq ($(filter run input,$(MAKECMDGOALS)),)
ifeq ($(strip $(YEAR)),)
$(error Set YEAR to run a solution, for example YEAR=2025)
endif
ifeq ($(strip $(DAY)),)
$(error Set DAY to run a solution, for example DAY=1)
endif
endif

BIN := build/$(YEAR)/$(DAY)/part$(PART)
INPUT := build/$(YEAR)/$(DAY)/input.txt

.PHONY: all build input run clean

all: $(BINS)

build: all

input: $(INPUT)

run: all $(BIN) input
	@"$(BIN)" < "$(INPUT)"

$(INPUT):
	@set -eu; \
	  test -s "$(SESSION_FILE)" || { echo "Missing session cookie in $(SESSION_FILE)" >&2; exit 1; }; \
	  mkdir -p "$(@D)"; \
	  session=$$(tr -d '\r\n' < "$(SESSION_FILE)"); \
	  test -n "$$session" || { echo "Empty session cookie" >&2; exit 1; }; \
	  tmp="$@.tmp"; \
	  trap 'rm -f "$$tmp"' 0; \
	  printf 'cookie = "session=%s"\n' "$$session" | \
	    curl --config - --fail --silent --show-error \
	      --output "$$tmp" \
	      "https://adventofcode.com/$(YEAR)/day/$(DAY)/input"; \
	  test -s "$$tmp" || { echo "Downloaded input is empty" >&2; exit 1; }; \
	  mv "$$tmp" "$@"

build/%: %.cpp
	@mkdir -p "$(dir $@)"
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) "$<" -o "$@" $(LDFLAGS) $(LDLIBS)

clean:
	rm -rf -- build
