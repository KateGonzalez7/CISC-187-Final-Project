# Pseudocode
```C++
include appropriate libraries

global variable NO_PARENT = -1

Airport struct
  string code
  string location

Flight struct
  int destination
  double distance

create graph function
  initialize vector<vector<Flight>> graph
  return graph

create airports function
  initialize vector<Airport> airports
  return airports

bool isValidInput
  if input.empty()
    cout error message
    return false
  traverse through input length
    check if isspace(input[i])
      return false
  traverse through airports size
    check if input == airports.at(i).code
      return true
  return false

bool dfs
  size_t adjacentV;
  if (startV == destV)
    return true
  else if (visitedSet at startV == false)
    visitedSet at startV = true
    traverse through graph.at(startV).size()
      adjacentV = graph.at(startV).at(i).destination
      if (recursive dfs call)
        return true
  return false

void printAirlines
  cout "Code    Airport"
  cout "---------------"
  traverse through airports.size()
    cout << airports.at(i).code << " " << airports.at(i).location

void displayDirectFlights
  string airportCode
  get user input for airportCode
  if isValidInput(airportCode, airports)
    iterator = find_if(from beginning to end of airports, lambda function)
    if iterator != airports.end()
      index = distance from airports.begin() to iterator
      numDirectFlights = graph.at(index).size()
      cout "Direct flights from " + airportCode
      traverse through numDirectFlights
        destinationIndex = graph.at(index).at(i).destination
        destinationName = airports.at(destinationIndex).code
        cout destinationName
        cout graph.at(index).at(i).distance + " miles"
    else
      cout "Airport code is invalid."

void printPath
    if currentVertex == NO_PARENT
        return
    printPath recursive call
    cout airports.at(currentVertex).code
    if currentVertex != destVertex
        cout " -> "
    else
        cout "\n"

double DijkstraAlgo
    initialize routeIndices vector with all as NO_PARENT
    initialize dist vector with all as max double value
    initialize Tset vector with all as false 
    initialize minPriorityQueue
    find startVertex index using startCode
    find destVertex index using destCode
    dist.at(startVertex) = 0
    create distancePair with 0 and startVertex
    push distancePair into minPriorityQueue
    routeIndices.at(startVertex) = NO_PARENT
    while minPriorityQueue is not empty
        d = distance of top element
        m = airport index associated with distance
        remove top element from minPriorityQueue
        if d > dist.at(m)
            continue
        if m == destVertex
            break
        Tset.at(m) = true
        traverse through graph.at(m).size()
            nextStopIndex = graph.at(m).at(j).destination
            if Tset.at(nextStopIndex) == false AND
               dist.at(m) + graph.at(m).at(j).distance < dist.at(nextStopIndex)
                dist.at(nextStopIndex) = dist.at(m) + graph.at(m).at(j).distance
                newPair with dist.at(nextStopIndex) and nextStopIndex
                push newPair into minPriorityQueue
                routeIndices.at(nextStopIndex) = m
    if dist.at(destVertex) == max double value
        return -1.0
    call printPath
    return dist.at(destVertex)

void findShortestRoute
    string startCode
    string destCode
    get user input for startCode
    get user input for destCode
    validStartCode = isValidInput(startCode, airports)
    validDestCode = isValidInput(destCode, airports)
    if validStartCode is false
        cout "Starting airport code is invalid."
        return
    if validDestCode is false
        cout "Destination code is invalid."
        return
    if startCode equals destCode
        cout "Starting airport and destination cannot be the same."
        return
    routeDistance = DijkstraAlgo(graph, airports, startCode, destCode)
    if routeDistance == -1.0
        cout "Route not found."
        return
    cout "Shortest Route:"
    cout "Total Distance: " + routeDistance + " miles"

void checkIfRouteExists
    string startCode
    string destCode
    get user input for startCode
    get user input for destCode
    validStartCode = isValidInput(startCode, airports)
    validDestCode = isValidInput(destCode, airports)
    if validStartCode is false
        cout "Starting airport code is invalid."
        return
    if validDestCode is false
        cout "Destination code is invalid."
        return
    if startCode equals destCode
        cout "Starting airport and destination cannot be the same."
        return
    find startVertex index using startCode
    find destVertex index using destCode
    initialize visitedSet vector with all as false
    checkRoute = dfs(startVertex, destVertex, visitedSet, graph)
    if checkRoute == true
        cout "A route exists between startCode and destCode"
    else
        cout "A route does not exist between startCode and destCode"

void displayReachableAirports
    string startCode
    get user input for startCode
    validStartCode = isValidInput(startCode, airports)
    if validStartCode == false
        cout "Starting airport code is invalid."
        return
    find startVertex index using startCode
    destCode = graph.size()
    initialize visitedSet vector with all as false
    dfs(startVertex, destCode, visitedSet, graph)
    cout "Reachable airports from startCode:"
    traverse through airports.size()
        if visitedSet.at(i) == true
            cout airports.at(i).code
            cout airports.at(i).location

void displayNetworkStatistics
    numAirports = airports.size()
    numDirectFlights = 0
    mostDirectFlights = graph.at(0).size()
    longestDirectFlight = graph.at(0).at(0).distance
    shortestDirectFlight = graph.at(0).at(0).distance
    mostFlightsIndex = graph.at(0).size()
    longestStart = 0
    longestDest = 0
    shortestStart = 0
    shortestDest = 0
    traverse through graph.size()
        numDirectFlights += graph.at(i).size()
        traverse through graph.at(i).size()
            if graph.at(i).at(j).distance > longestDirectFlight
                longestDirectFlight = graph.at(i).at(j).distance
                longestStart = i
                longestDest = j
            if graph.at(i).at(j).distance < shortestDirectFlight
                shortestDirectFlight = graph.at(i).at(j).distance
                shortestStart = i
                shortestDest = j
        if graph.at(i).size() > mostDirectFlights
            mostDirectFlights = graph.at(i).size()
            mostFlightsIndex = i
    directFlightsAverage = numDirectFlights / graph.size()
    numDirectFlights /= 2
    longestFirstAirport = airports.at(longestStart).code
    longestSecondAirport = destination airport code
    shortestFirstAirport = airports.at(shortestStart).code
    shortestSecondAirport = destination airport code
    cout "NETWORK STATISTICS"
    cout << total number of airports
    cout << total number of direct flight connections
    cout << airport with largest number of direct connections
    cout << average number of direct connections
    cout << longest direct flight with airport codes and distance
    cout << shortest direct flight with airport codes and distance

int main
    graph = createGraph()
    airports = listAirports()
    int choice = 0
    string input
    while choice != 7
        cout << "AIRLINE ROUTE PLANNER"
        cout << 1. Display All Airports
        cout << 2. Display Direct Flights from an Airport
        cout << 3. Find Shortest Route
        cout << 4. Check Whether a Route Exists Between Two Airports
        cout << 5. Display Reachable Airports
        cout << 6. Display Network Statistics
        cout << 7. Exit
        get user input
        if input length != 1 OR input[0] not digit
            cout error message
            continue
        choice = input[0] - '0'
        if choice < 1 OR choice > 7
            cout error message
            continue
        switch choice
            case 1:
                printAirlines(airports)
                break
            case 2:
                displayDirectFlights(graph, airports)
                break
            case 3:
                findShortestRoute(graph, airports)
                break
            case 4:
                checkIfRouteExists(graph, airports)
                break
            case 5:
                displayReachableAirports(graph, airports)
                break
            case 6:
                displayNetworkStatistics(graph, airports)
                break
            case 7:
                cout "Exiting now."
                break
            default:
                cout "Please make a selection from the list."
    return 0
```
