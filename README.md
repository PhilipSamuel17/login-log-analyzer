# Login Log Analyzer

A C++ command-line project built in Ubuntu Linux. It reads
sample login records, counts successful and failed attempts,
and flags any username with three or more failed attempts.
All sample data is made up.

## How to run

Run these commands from the project folder:

    g++ -std=c++17 -Wall -Wextra main.cpp -o analyzer
    ./analyzer
    When prompted, type logins.txt and press Enter.

## Example output

    Successful logins: 1
    Failed logins: 3
    Alert: alex failed 3 times

## Tests

- Three failures for Alex: Alex is flagged.
- Two failures for Alex and one for Sam: no alert.
