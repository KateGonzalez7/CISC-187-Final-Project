# Airline Route Planner Design
### Purpose & Behavior of Program
#### This program is designed to model airports and direct flight connections as a weighted graph. It uses a recursive DFS search to determine which airports are reachable, and it implements Dijkstra's algorithm to find the shortest route between two airports if one exists. 
### Airport Representation
#### The airport locations and their respective codes are stored in a data structure of type vector<Airport>. Airport is a custom struct that includes the following two members: string code, string location.
### Flight/Edge Representation
#### The weighted edges of the graph showing distances between airports are stored in a custom struct named Flight, which has members "int destination" and "double distance."
### Adjacency List Design
#### Due to the sparse number of connections between the flights, an adjacency list is used in place of an adjacency matrix. The adjacency list is depicted using a data structure of type vector<vector<Flight>>. This structure is the entire graph that stores each airport's direct flight connections.
### Correlating Airport Codes with Graph Indices
#### The "int destination" member of the Flight struct is used to reference the corresponding airport's information in vector<Airport> via direct indexing. The .size() values of the graph (of type vector<vector<Flight>>) and airports (of type vector<Airport>) are identical, because graph is created in a way that graph[0] and airports[0] both refer to the same airport. In this case, it is the SAN airport.
### Priority Queue
#### A priority queue is used in Dijkstra's algorithm as a binary min-heap to store the airport with the shortest distance from the starting airport at the top. This airport is then removed for processing and the next airport with the shortest distance, found in the processed airport's direct connections, is pushed to the priority queue. The process continues until the queue is empty or when the destination is found.
### Recursive DFS
#### The recursive DFS function visits a starting vertex and continues through each adjacent vertex in recursive calls to check if there is a path to a destination vertex passed into one of the parameters. It returns true if there is a path and false otherwise. The boolean value allows a different function to tell the user whether or not there is a path between two airport codes entered as input, given that the input is valid. A boolean vector named visitedSet has all values initialized to false and changes certain values to true if the airport with the corresponding index has been visited by this function. It is passed in by reference to be used in another function that prints out the airports that have routes from a starting airport.
### Shortest Route Reconstruction
#### The indices of the airports that are part of the finalized route are stored in a vector<int> structure. This vector is passed into a helper function that prints out each of the airport codes in the correct order. The values are stored as int instead of size_t, because the first return is done when the calls reach the starting vertex. The starting vertex has no parent, so its parent value is initialized as the global variable NO_PARENT = -1.
### Major functions in the program
#### The most notable function is DijkstraAlgo(), which calculates the shortest distance and uses a helper function to print the route. Another function worth noting is the recursive DFS function since it alone is used by two other functions. One checks if a route exists between two airports, and the other lists the airports that are reachable from a starting airport entered as input. 
### Input-Validation Strategy
#### isValidInput() handles invalid input entered by the user, such as whitespaces or empty input. The functions that call isValidInput() return appropriate error messages, including when the airport code is invalid or if the starting and destination codes are the same. For this program, I have allowed lowercase entries as long as it does not include whitespaces.
