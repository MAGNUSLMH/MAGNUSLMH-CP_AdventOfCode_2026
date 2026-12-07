# Day 5: Rhythmic Factory

* **Link:** [Advent of Code 2026 - Day 5](https://adventofcode.com/2026/day/5)
* **Language:** C++
* **Concepts:** Breadth First Search, String processing

## Problem Summary
Find all the possible outputs under
1) a limited number of operations, OR
2) an output length restriction.

## Part 1
### Approach
Do BFS by adding unsearched nodes into "nextround", and repeat the process 3 times (at maximum 3 presses)

bksp = x/10\
oct = short division algorithm with remainer extraction
E.g. $153_{10}$ to octal\
$153 / 8 = 19...3$\
$19 / 8 = 2...3$\
$2 / 8 = 0...2$
Join remainders in reverse order.\
$153_{10}$ = $233_{8}$ $(2*64+3*8+3*1 = 153_{10})$

[A] = x*10 + A

[A->B]: I used an algorithm that checks the value of every digit using pow(10, n) and modulo functions. HOWEVER, I missed a case:\
[0->9]\
```
long long modified01 = x;
for(a=0; (long long)pow(10,a)<=x; a++){
    if((modified01/(long long)pow(10,a))%10 == 0){
        modified01 += pow(10,a) * 9;
    }
}
```
`min((long long)pow(10,a)) = 1 > 0 = x`
This leads to a failed conversion from integer value 0 to integer value 9.

Note: I asked AI to give me a one word hint, and I spotted the zero case shortly.\
Still disappointed about my failure in the no-AI challenge though :(

## Part 2
### Approach
Lift the BFS depth restriction (3), but add a condition for unsearched nodes (must not be longer than 4 digits).


## Notes & Complexity
Let $m$ be the number of operations provided.
* **Time Complexity:**
Part 1: $O(m^3)$ —\
1st round: A total of $m$ operations applied onto only value $0$.\
2nd round: A total of $m^2$ operations applied onto at most $m$ new values.\
3rd round: A total of $m^3$ operations applied onto at most $m^2$ new values.\
$m^3 + m^2 + m = O(m^3) [domination]$

Part 2: $O(10000*m)$ —\
$m$ operations are applied on each possible non-negative integer (# <= 10000).
* **Space Complexity:**
This value depends on the size of set "round" and "nextround".\
Part 1: $O(m^2)$ — the maximum possible number of unexplored nodes in one turn is no larger than $m^2$ (see explanation above).\
Part 2: $O(10000) = O(1)$ — the maximum possible  number of unexplored nodes in one turn is less than 10000 (microwave display limit).
* **Takeaway:** The overall logic is solid. String operations are safer when it comes to string replacement or insertion, just mind the time cost.