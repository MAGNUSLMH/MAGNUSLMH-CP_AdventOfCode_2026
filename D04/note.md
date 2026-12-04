# Day 3: Foggy Forest

* **Link:** [Advent of Code 2026 - Day 4](https://adventofcode.com/2026/day/4)
* **Language:** C++
* **Concepts:** Tabulation, Mathematical Proof

## Problem Summary
Find the shortest string such that it matches certain pattern when it is repeated indefinitely.

## Part 1
### Approach
Brute forcing strings of length 1 to 8 would work, as the longest "target string" is 8 characters long

maximum runtime would be $\sum_{i=1}^{8} i^6 \cdot 4001 (rows)$ = 1,788,302,964, so Part 1 can be solved in a minute with brute force. But when all strings merge into one in Part 2, we need a faster solution.

## Part 2
### Approach
Assume that the optimal length of the repeating string is $m$.
Then every index $m$ of the repeating string must satisfy a fixed set of characters in the target string.
The aim is to find $m$.
e.g.
?g?o
Let $m = 1$, then one character must satisfy the requirements {?, g, ?, o}. Impossible.
Let $m = 2$, then one of the characters must satisfy the requirements {?, ?}, and the other must satisfy the requirements {g, o}. Impossible for 2nd character.
Let $m = 3$, then one of the characters must satisfy the requirement {? (1st), o (4th, back to the start of the repeating string)}, and the other must satisfy the requirements {g (2nd)}, the final one must satisfy {? (3rd)}. Now that there are no contradicting requirements, we verify that $min(m) = 3$ for target string "?g?o".

Simply put, indices which are modular congruent (after being modded by the concerned $m$) belongs to the same set. When there are no illegal sets (i.e. no two different alphabets in any set), then we find $m$.


## Notes & Complexity
$n=4001$ is the number of tasks (rows)
$|k|$ is the length of the longest string.
* **Time Complexity:**
$O(n*|k|^2)$ — Try possible string lengths $1...|k|$, repeat process n times. 
* **Space Complexity:** $O(|k|)$, string length occupies the most space.
* **Takeaway:** The question does not specify whether we can extract a middle part of the printed stream of characters and use it as the barcode (e.g. barcode starts at index 1 instead of 0).
We can solve this question by assuming the target string's beginning is equal to that of the character stream's. But this is an interesting logic question.
(Nonetheless, the rotation uncertainty above does not affect the answer, I am trying to make sense of it.)