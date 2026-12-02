# Day 2: Fulminating Farmland

* **Link:** [Advent of Code 2026 - Day 2](https://adventofcode.com/2026/day/2)
* **Language:** C++
* **Concepts:** Optimisation, Implementation

## Problem Summary
Calculate how far the robot moves for a fixed sequence, and calculate the largest number of moves possible by rearranging the sequence.

Part 1: Find end index of first subsequence matching target string.

Part 2: Find largest possible end index of first subsequence when target string's letters can be rearranged.

## Part 1
### Approach
Use a hashmap to store the position of each character in the repeating string 'roygbv'.
Add steps based on whether the next letter is found inside the remaining part of the string or reaching the new letter makes the robot enter a new string i.e. a "warparound".

## Part 2
### Approach

Use all of the "current character" the robot is at first to force "6" moves.
After running out of the "current character", the next letter should be selected according to the following sequence:
r -> v -> b -> g -> y -> o
each of these trasitions would make the robot move 5 steps.

if any character is missing, search for the next letter in line.
e.g. "v" missing, "r" goes to "b", making the robot move 6-2 = 4 steps.

Theoretically, counting the letter frequency would be enough to calculate the answer.
But the for-loop search makes the process more intuitive.

## Notes & Complexity
$|k|$ is the length of input string.
* **Time Complexity:** $O(|k|)$ — Part 1 adds steps for each letter in string. Part 2 counts the frequency of each letter.
* **Space Complexity:** $O(|k|)$ — The hashmaps occupy O(1) space as the number of colors is fixed (6).
* **Takeaway:** Speed optimisation can be done. May change to 0-based indexing for simpler implementation.