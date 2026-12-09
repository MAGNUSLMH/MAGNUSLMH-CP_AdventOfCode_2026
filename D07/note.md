# Day 7: Lava Flows

* **Link:** [Advent of Code 2026 - Day 7](https://adventofcode.com/2026/day/7)
* **Language:** C++
* **Concepts:** Breadth First Search, Coordinate/Vector Geometry, Gaussian Elimination

## Problem Summary
Given the vertices and edges of a graph, identify
1) the middle vertex, and
2) coordinate of vertex 2026 given 3 reference points.

Note:
The real graph is a square with 41 x 41 vertices.
To generalise the problem, let the side length of the matrix be $m$.
## Part 1
### Approach
Build an adjacency list using the input.
Identify the vertices at the corner, each of which only has a degree of 2. Store them in an array for future reference (name it "corners")
Select a starting vertex e.g. corners[0], find another corner vertex positioned exactly $m-1$ units away from it (when on shortest path).
From my input, corners[1] is located $41 - 1 = 40$ units away from corners[0]. This shows that the route is a side of the square matrix.
Then the shortest path connecting corners[2] and corners[3] must be the opposite side to the path between corners[0] and corners[1].

As the side length of the square is odd, we can find the midpoint vertices of both lines, name them $mid.01$ and $mid.23$. Note that both vertices are centered either vertically or horizontally within the square.

We can further find the midpoint vertex between $mid.01$ and $mid.23$. The final vertex is centered in both dimensions.

## Part 2
### Approach
For both parts, we can directly construct the graph and work out the answer. However, representing the graph takes up considerable auxiliary space.

For part 2, my inputs are
```
The light with ID 1 goes at coordinates 47,30.
The light with ID 2 goes at coordinates 29,59.
The light with ID 3 goes at coordinates 56,35.
```
I observed that the distance of the light with ID 1 from the top-left corner light must be \(56 - 47 + 35 - 30 = 14\) units shorter than that of the light with ID 3.

Since we have identified the corners, I can find out the top-left corner vertex using the intuition above.

I also found the vertex at the top-right corner with the same logic:\
Assuming that the coordinates of the top-left corner is (A,B), the top-right corner would be at (A,B+40)\[or generally, (A, B+($m$-1)*2)].\
then the different in distance from top-right corner to light with ID 1 and light with ID 3 is\
A + 56 - (A + 47) + B + (m - 1) * 2 - 35 - (B + (m - 1) * 2 - 30) = 4

_Note: the above method might not work in certain scenarios, but the provision of 3 verticies in the question solves the issue. The caveat will be explained in the "takeaway" part below._

After identifying the top-left and top-right corner vertices, I calculated their distance to light with ID 1.
```
dist(top_left -> 1) = vertical_component + horizontal_component
dist(top_right -> 1) = vertical_component + (m - 1 - horizontal_component)

e.g.
If top-left corner vertices is at (1,1) AND dist(top_left -> 1) = 1 + 1, then light with ID 1 is at (2,2).
then dist(top_right -> 1) = 1 + (41 - 1 - 1) = 40.
[(2,2) -> (1,41) = 40 units].
```
Solving for integers `vertical_component` and `horizontal_component`, we can know the position of the light with ID 1 in a coordinate plane where top-left vertices is at (1,1).

Then we can know the relative shift (displacement) of the coordinate plane. Doing one last search on the light with ID 2026 and adding the displacement, we get the answer.

## Notes & Complexity
let the side length of the matrix be $m$.
* **Time Complexity:**
Part 1: $O(m^2)$ —\
Finding the vertices with degree 2 takes $O(m^2)$ time. The subsequent mid-point searches take $O(m^2)$ time (When BFS searches for a vertical path, it still visits nodes in a spreading manner, ending up visiting nodes in a triangle's area ◢). This could be optimised with A* search.

Part 2: $O(m^2)$—\
Part 2 does BFS search, so it takes $O(m^2)$ time to identify the shift of the coordinate plane, and subsequently find the coordinates of light with ID 2026.

* **Space Complexity:** $O(2*m*(m-1))$ = $O(m^2)$
Most space is used in storing the adjacency list. There are $2*m*(m-1)$ edges in a square graph with 41 vertices on a side.

* **Takeaway:** Consider the following case
```
S####
###1#
#####
#3###
####s
```
Suppose we want to identify the vertex at the top-left corner (let the vertex be TLC). We know that the difference in difference from TLC to 1 and 3. Yet, both vertex $S$ and $s$ satisfy the condition.

Adding a third vertex resolves the tie, which only occurs when two of the provided vertices (IDs 1, 2, and 3) are symmetric across a diagonal. Because there are only two symmetric positions for a given diagonal, the third vertex cannot be a reflection of either one.