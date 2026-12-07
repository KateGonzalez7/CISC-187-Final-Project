# Airline Route Planner
## Project Overview
### Airline Route Planner is a terminal-based program that displays airport information, flight connections, the shortest route between airports, checks if a route between two airports exists, and shows overall network statistics. The shortest route is calculated via implementation of Dijkstra's algorithm and displayed using a recursive helper function. A recursive DFS function is used to check for routes and display reachable airports from a starting airport.
## Project Video
### https://drive.google.com/file/d/11ERCoLx0hSkwVFO2bJjjKr9K6bqA5rSL/view?usp=sharing
## Airport Network Used
### The table below shows all 12 airports integrated in the program. There are 14 direct flight connections and it is represented by a disconnected graph.
| Airport | Location |
| ------- | -------- |
| SAN | San Diego |
| LAX | Los Angeles |
| SFO | San Francisco |
| LAS | Las Vegas |
| PHX | Phoenix |
| DEN | Denver |
| DFW | Dallas/Fort Worth |
| SEA | Seattle |
| ORD | Chicago |
| ATL | Atlanta |
| JFK | New York |
| MIA | Miami |
## Major Features
### The following are the menu options users may select from.
```C++
1. Display All Airports
2. Display Direct Flights from an Airport
3. Find Shortest Route
4. Check Whether a Route Exists Between Two Airports
5. Display Reachable Airports
6. Display Network Statistics
7. Exit
```
## Data Structures & Algorithms
### Airport: contains airport code and location
### Flight: contains destination index and distance
### vector\<Airport\>: stores information of all airports
### vector\<vector\<Flight\>\>: disconnected, weighted graph representation of flight connections
### vector\<bool\>: records whether vertices have been visited to account for cycles and prevent infinite loops
### vector\<int\>: stores the indices corresponding to visited airports
### vector\<double\>: records the cumulative distances between airports
### priority queue: prioritizes airport to be processed next based on shortest distance
## References
#### https://www.geeksforgeeks.org/cpp/implement-min-heap-using-stl/
#### https://www.geeksforgeeks.org/cpp/comparator-in-cpp/
#### https://www.geeksforgeeks.org/cpp/pair-in-cpp-stl/
#### https://www.geeksforgeeks.org/dsa/printing-paths-dijkstras-shortest-path-algorithm/
#### https://www.geeksforgeeks.org/cpp/convert-cpp-string-to-uppercase/
#### https://www.w3schools.com/cpp/cpp_conditions_shorthand.asp
#### https://stackoverflow.com/questions/52530225/using-stdfind-if-with-a-comparison-function-that-takes-multiple-input-parame
#### https://d-khan.github.io/cisc-courses/data-structures/lectures/graphs/#depth-first-search
#### https://d-khan.github.io/cisc-courses/data-structures/lectures/binary-heaps/
