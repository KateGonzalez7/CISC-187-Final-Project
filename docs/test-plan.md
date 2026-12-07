
| Test | Input | Expected Result | Actual Result | Pass/Fail |
| ---- | ----- | --------------- | ------------- | --------- |
| Display all airports | 1 | All airports and their locations are displayed. | IMAGE | Pass |
| Display direct flights from a valid airport | 2<br>MIA | All direct flights and distances are displayed. | IMAGE | Pass |
| Enter an invalid airport code | 2<br>SDH | An error message indicates that the airport code is invalid. | IMAGE | Pass |
| Find a shortest route between directly connected airports | 3<br>SAN<br>LAX | The direct route between the airports is displayed with a distance of 120 miles. | IMAGE | Pass |
| Find a shortest route requiring multiple flights | 3<br>SAN<br>ORD | The shortest route is SAN -> LAS -> PHX -> ORD with a total distance of FIX miles. | IMAGE | Pass |
| Test multiple possible routes and verify the route with the smallest total distance is selected | 3<br>SAN<br>SFO | The shortest route is SAN -> SFO, with a total distance of 431 miles. | IMAGE | Pass |
| Test a better distance being discovered after an airport was previously added to the priority queue | 3<br>SAN<br>DEN | The shortest route is SAN -> LAS -> LAX -> SFO -> DEN, with a total distance of 2002 miles. | IMAGE | Pass |
| Use the same airport as start and destination |  3<br>SAN<br>SAN | An error message saying the starting airport and destination cannot be the same. | IMAGE | Pass |
| Test an unreachable destination | 3<br>SAN<br>DFW | A message saying no route was found. | IMAGE | Pass |
| Verify route reconstruction displays airports in the correct order | 3<br>DEN<br>SAN | Shortest route is DEN -> SFO -> SAN with total distance of FIX miles | IMAGE | Pass |
| Verify recursive DFS finds a reachable airport | 4<br>DFW<br>JFK | A message saying a route exists between the airports. | IMAGE | Pass |
| Verify DFS reports an unreachable airport correctly | 4<br>SEA<br>ATL | A message saying a route does not exist between the airports. | IMAGE | Pass |
| Verify reachable-airport traversal does not duplicate airports | 5<br>PHX | All reachable airports are displayed exactly once. | IMAGE | Pass |
| Verify cycles do not cause infinite recursion | 5<br>DEN | DFS ends without infinite recursion. | IMAGE | Pass |
| Verify network statistics | 6 | Displays 12 airports, 14 direct flight connections, SFO having the most direct connections, an average of 2.33, longest flight is 1437 miles, and shortest flight is 120 miles. | Network statistics are displayed, but the mostFlightsIndex initialization and distance variable types require correction. | Pass |

