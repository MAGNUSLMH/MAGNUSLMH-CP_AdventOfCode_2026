# Day 1: Dusty Shed

* **Link:** [Advent of Code 2026 - Day 1](https://adventofcode.com/2026/day/1)
* **Language:** C++
* **Concepts:** Sorting, Implementation

## Problem Summary
Find the three numbers that have the highest and lowest frequencies respectively.

## Part 1
### Approach
Use an ordered map so that we can use a foreach loop to iterate through each key-value pair. Sort array using greater comparator to place the high-frequency numbers at the front.

## Part 2
### Approach
Access the last three elements to get the low-frequency numbers.


## Notes & Complexity
* **Time Complexity:** $O(NlogN)$ — C++ Quicksort involved
* **Space Complexity:** $O(N)$ — In worst case, every input number is unique, creating N key-value pairs.
* **Takeaway:** This can also be solved using a find-maximums comparison algorithm, but the hashmap + sorting approach could be more readable. 