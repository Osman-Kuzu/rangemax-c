# rangemax-c
rangemax-c reads signed integers from a text file and reports their maximum, minimum, and range.
## What it does
After building, invoke it as `.\rangemax-c.exe <file>`.
The program reads whitespace-separated base-10 signed integers, requiring each complete token to parse within the `long long` limits. It prints three lines in this format: `max <value>`, `min <value>`, and `range <value>`. An empty or whitespace-only file, malformed token, integer overflow, or range that cannot fit in `long long` prints an error to stderr and exits 1; a file that cannot be opened also exits 1. An incorrect number of arguments prints a usage line to stderr and exits 2. Successful input exits 0.
## Quick start
```sh
gcc -std=c11 -O2 -o rangemax-c.exe rangemax.c && .\rangemax-c.exe sample.txt
```
```
max 9
min 1
range 8
```
The sample contains `4 9 1 7`, so its maximum is 9, minimum is 1, and range is 8.
## Tests
```sh
gcc -std=c11 -O2 -DRANGEMAX_NO_MAIN -o test_rangemax.exe rangemax.c test_rangemax.c && .\test_rangemax.exe
```
C11 standard library only.
## Roadmap
Further work is tracked in [ROADMAP.md](ROADMAP.md), including support for reading integers from stdin.
