# Day 3: Foggy Forest

* **Link:** [Advent of Code 2026 - Day 3](https://adventofcode.com/2026/day/3)
* **Language:** C++
* **Concepts:** Geometry, Optimisation, Implementation

## Problem Summary
Quadrilateral counting

Part 1: Find the number of erect squares.

Part 2: Find the number of tilted + erect squares.

Note:
The real input is a 141 x 141 character matrix.
## Part 1
### Approach
Use a for loop to go over the possible square sizes: $2...k$, let the variable be $i$.
Then, only cells in the area matrix[$1...k-(i-1)$][$1...k-(i-1)$] can be the top left hand corner of the erect square. (The square would go out of bounds if the matrix's left hand corner is not in the said area)

Iterate through each possible top-left corner coordinate for each square size, check whether the 4 vertices are all '#', and increment the count if so.

## Part 2
### Approach

I solve this problem by first observing the relationship between possible squares (Take 4x4 squares as an example):
```
#xx#
xxxx
xxxx
#xx#

x#xx
xxx#
#xxx
xx#x

xx#x
#xxx
xxx#
x#xx
```
For a 4x4 area, there are 3 (4-1) valid squares.

So we can start from the erect square, and shift the vertices unit by unit in either clockwise or counterclockwise direction.

I used an extra for loop (variable $d$, loops from $1...i-2$: 2x2 matrices do not require shifting) to control the units the nodes move from their original corner position.

## Notes & Complexity
$|k|$ is the side length of the matrix.
* **Time Complexity:**
Part 1: $O(|k|^3)$
Part 2: $O(|k|^4)$ — one extra for loop for the rotation twist.
* **Space Complexity:** $O(|k|^2)$
* **Takeaway:** Part 2 code might not be extremely straightforward due to the undocumented rotation logic. There should be comments explaining the aim of the extra for loop, as well as the seemingly random $+d$ and $-d$ terms.