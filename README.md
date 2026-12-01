# Building solutions

Each `YEAR/DAY/*.cpp` builds as a separate executable. Add a new source file in
that layout and Make will discover it automatically.

```sh
make                         # Build all years and days
make YEAR=2025              # Build every day in 2025
make DAY=1                  # Build day 1 across all years
make YEAR=2025 DAY=1        # Build every part of that day
make run YEAR=2025 DAY=1 PART=2
```

`make build` accepts the same year and day filters as `make`. For `make run`,
specify both `YEAR` and `DAY`; `PART` defaults to 1. It builds all parts of the
selected day, downloads that day's input if needed, then runs that part. Place
the raw value of your Advent of Code `session` cookie in a project root file
named `.session` (no `session=` prefix). That file and the downloaded inputs in
`build/` are ignored by Git. You can also download without running via
`make input YEAR=2025 DAY=1`.

Run an executable directly with a downloaded input:

```sh
./build/2025/1/part1 < build/2025/1/input.txt
```

`make clean` removes built files and cached inputs.
