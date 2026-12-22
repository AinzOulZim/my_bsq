# Welcome to My Bsq
***

## Task
Find the biggest square without obstacles on a board and draw it with `x`.
The board is a file: the first line is the number of rows, the other lines
contain only `.` (empty) and `o` (obstacle).
The challenge is to be fast and use little memory with a very limited set of
functions (`malloc`, `free`, `open`, `read`, `close`, `write`, `printf`).

## Description
Dynamic programming: for each cell we compute the side of the biggest square
whose bottom-right corner is that cell:

    dp = 0                              if the cell is an obstacle
    dp = 1 + min(left, up, up-left)     otherwise

Only one row of `dp` is kept.

* Time: O(width * height)
* Memory: the board itself plus O(width)

If several squares have the same size, the topmost, then leftmost one is chosen.
An invalid or unreadable file prints `map error` to stderr.

## Installation
```
make
```
Other rules: `make clean`, `make fclean`, `make re`.

## Usage
```
./my_bsq file.txt
```

### The Core Team


<span><i>Made at <a href='https://qwasar.io'>Qwasar SV -- Software Engineering School</a></i></span>
<span><img alt='Qwasar SV -- Software Engineering School's Logo' src='https://storage.googleapis.com/qwasar-public/qwasar-logo_50x50.png' width='20px' /></span>
