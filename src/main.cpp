#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <limits>
#include <algorithm>
#include <unordered_map>
using namespace std;

int NO_PARENT = -1;

struct Airport
{
	string code;
	string location;
};

struct Flight
{
	int destination;
	double distance;
};

vector<vector<Flight>> createGraph()
{
	vector<vector<Flight>> graph = {
		{ { 1, 120.0 },{ 3, 346.0 },{ 2, 431.0 } },
		{ { 0, 120.0 },{ 3, 293.0 },{ 2, 365.0 } },
		{ { 1, 365.0 },{ 0, 431.0 },{ 7, 762.0 },{ 5, 998.0 } },
		{ { 4, 287.0 },{ 1, 293.0 },{ 0, 346.0 } },
		{ { 3, 287.0 },{ 8, 1437.0 } },
		{ { 8, 910.0 },{ 2, 998.0 },{ 7, 1095.0 } },
		{ { 11, 1279.0 } },
		{ { 2, 762.0 },{ 5, 1095.0 } },
		{ { 5, 910.0 },{ 4, 1437.0 } },
		{ { 11, 661.0 },{ 10, 869.0 } },
		{ { 9, 869.0 } },
		{ { 9, 661.0 },{ 6, 1279.0 } }
	};
	return graph;
}

vector<Airport> listAirports()
{
	vector<Airport> airports = {
		{ "SAN", "San Diego" },
		{ "LAX", "Los Angeles" },
		{ "SFO", "San Francisco" },
		{ "LAS", "Las Vegas" },
		{ "PHX", "Phoenix" },
		{ "DEN", "Denver" },
		{ "DFW", "Dallas/Fort Worth" },
		{ "SEA", "Seattle" },
		{ "ORD", "Chicago" },
		{ "ATL", "Atlanta" },
		{ "JFK", "New York" },
		{ "MIA", "Miami" }
	};
	return airports;
}

bool isValidInput(string &input, const vector<Airport> &airports)
{
	transform(input.begin(), input.end(), input.begin(), ::toupper);
	
	if (input.empty())
	{
		cout << "Input cannot be empty.\n\n";
		return false;
	}
	for (size_t i = 0; i < input.length(); i++)
	{
		if (isspace(input[i]))
		{
			cout << "Input cannot contain whitespace.\n\n";
			return false;
		}
	}
	for (size_t i = 0; i < airports.size(); i++)
	{
		if (input == airports.at(i).code)
		{
			return true;
		}
	}
	return false;
}



bool dfs(size_t startVertex, size_t destVertex, vector<bool> &visitedSet, const vector<vector<Flight>> &graph)
{
	size_t adjacentVertex;

	if (startVertex == destVertex)
	{
		return true;
	}
	else if (visitedSet.at(startVertex) == false)
	{
		visitedSet.at(startVertex) = true;
		for (size_t i = 0; i < graph.at(startVertex).size(); i++)
		{
			adjacentVertex = graph.at(startVertex).at(i).destination;
			if (dfs(adjacentVertex, destVertex, visitedSet, graph))
			{
				return true;
			}
		}
	}
	return false;
}

void printAirlines(const vector<Airport> &airports)
{
	cout << "Code    Airport\n";
	cout << "---------------------------\n";
	for (size_t i = 0; i < airports.size(); i++)
	{
		cout << airports.at(i).code << "  " << airports.at(i).location << "\n";
	}
	cout << "\n";
}

void displayDirectFlights(const vector<vector<Flight>> &graph, const vector<Airport> &airports)
{
	string airportCode;

	cout << "Type an airport code: ";
	getline(cin, airportCode);
	cout << "\n";
	
	if (isValidInput(airportCode, airports))
	{
		auto it = find_if(airports.begin(), airports.end(), [&](const Airport &a) { return a.code == airportCode;  });

		if (it != airports.end())
		{
			size_t index = distance(airports.begin(), it);

			size_t numDirectFlights = graph.at(index).size();

			cout << "Direct flights from " << airportCode << ":\n\n";
			for (size_t i = 0; i < numDirectFlights; i++)
			{
				size_t destinationIndex = graph.at(index).at(i).destination;
				string destinationName = airports.at(destinationIndex).code;

				cout << destinationName << "    ";
				cout << graph.at(index).at(i).distance << " miles\n";
			}
			cout << "\n";
		}
	}
	else
	{
		cout << "Airport code is invalid.\n\n";
	}
}

void printPath(int currentVertex, int destVertex, const vector<Airport> &airports, const vector<int> &parents)
{
	if (currentVertex == NO_PARENT)
	{
		return;
	}
	printPath(parents.at(currentVertex), destVertex, airports, parents);
	cout << airports.at(currentVertex).code;
	cout << ((currentVertex != destVertex) ? " -> " : "\n");
}

double DijkstraAlgo(const vector<vector<Flight>> &graph, const vector<Airport> &airports, const string &startCode, const string &destCode)
{	
	vector<int> routeIndices(graph.size(), NO_PARENT);
	vector<double> dist(graph.size(), numeric_limits<double>::max());
	vector<bool> Tset(graph.size(), false);

	priority_queue<pair<double, size_t>, vector<pair<double, size_t>>, greater<pair<double, size_t>>> minPriorityQueue;
	
	auto it = find_if(airports.begin(), airports.end(), [&](const Airport &a) { return a.code == startCode; });
	size_t startVertex = distance(airports.begin(), it);

	auto it2 = find_if(airports.begin(), airports.end(), [&](const Airport &a) { return a.code == destCode; });
	size_t destVertex = distance(airports.begin(), it2);

	dist.at(startVertex) = 0;
	pair<double, size_t> distancePair = { dist.at(startVertex), startVertex };
	minPriorityQueue.push(distancePair);

	routeIndices.at(startVertex) = NO_PARENT;

	while (!minPriorityQueue.empty())
	{
		double d = minPriorityQueue.top().first;
		size_t m = minPriorityQueue.top().second;
		minPriorityQueue.pop();

		if (d > dist.at(m))
		{
			continue;
		}

		if (m == destVertex)
		{
			break;
		}

		Tset.at(m) = true;
		for (size_t j = 0; j < graph.at(m).size(); j++)
		{
			int nextStopIndex = graph.at(m).at(j).destination;
			if (!Tset.at(nextStopIndex) && dist.at(m) + graph.at(m).at(j).distance < dist.at(nextStopIndex))
			{
				dist.at(nextStopIndex) = dist.at(m) + graph.at(m).at(j).distance;
				pair<double, size_t> newPair = { dist.at(nextStopIndex), nextStopIndex };
				minPriorityQueue.push(newPair);
				routeIndices.at(nextStopIndex) = m;
			}
		}
	}

	if (dist.at(destVertex) == numeric_limits<double>::max())
	{
		return -1.0;
	}

	printPath(destVertex, destVertex, airports, routeIndices);

	return dist.at(destVertex);
}

void findShortestRoute(const vector<vector<Flight>> &graph, const vector<Airport> &airports)
{
	string startCode;
	string destCode;

	cout << "Starting Airport: ";
	getline(cin, startCode);

	cout << "Destination: ";
	getline(cin, destCode);
	cout << "\n";

	bool validStartCode = isValidInput(startCode, airports);
	bool validDestCode = isValidInput(destCode, airports);

	if (!validStartCode)
	{
		cout << "Starting airport code is invalid.\n\n";
		return;
	}
	if (!validDestCode)
	{
		cout << "Destination code is invalid.\n\n";
		return;
	}
	if (startCode == destCode)
	{
		cout << "Starting airport and destination cannot be the same.\n\n";
		return;
	}
	double routeDistance = DijkstraAlgo(graph, airports, startCode, destCode);

	if (routeDistance == -1.0)
	{
		cout << "Route not found.\n\n";
		return;
	}
	cout << "Shortest Route: \n";
	cout << "\nTotal Distance: " << routeDistance << " miles\n\n";
}

void checkIfRouteExists(const vector<vector<Flight>> &graph, const vector<Airport> &airports)
{
	string startCode;
	string destCode;

	cout << "Starting Airport: ";
	getline(cin, startCode);

	cout << "Destination: ";
	getline(cin, destCode);
	cout << "\n\nResult: ";

	bool validStartCode = isValidInput(startCode, airports);
	bool validDestCode = isValidInput(destCode, airports);

	if (!validStartCode)
	{
		cout << "Starting airport code is invalid.\n\n";
		return;
	}
	if (!validDestCode)
	{
		cout << "Destination code is invalid.\n\n";
		return;
	}
	if (startCode == destCode)
	{
		cout << "Starting airport and destination cannot be the same.\n\n";
		return;
	}

	auto it = find_if(airports.begin(), airports.end(), [&](const Airport &a) { return a.code == startCode; });
	size_t startVertex = distance(airports.begin(), it);

	auto it2 = find_if(airports.begin(), airports.end(), [&](const Airport &a) { return a.code == destCode; });
	size_t destVertex = distance(airports.begin(), it2);

	vector<bool> visitedSet(graph.size(), false);

	bool checkRoute = dfs(startVertex, destVertex, visitedSet, graph);

	if (checkRoute)
	{
		cout << "A route exists between " << startCode << " and " << destCode << "\n\n";
	}
	else
	{
		cout << "A route does not exist between " << startCode << " and " << destCode << "\n\n";
	}	
}

void displayReachableAirports(const vector<vector<Flight>>& graph, const vector<Airport> &airports)
{
	string startCode;

	cout << "Starting Airport: ";
	getline(cin, startCode);

	bool validStartCode = isValidInput(startCode, airports);

	if (!validStartCode)
	{
		cout << "Starting airport code is invalid.\n\n";
		return;
	}

	auto it = find_if(airports.begin(), airports.end(), [&](const Airport& a) { return a.code == startCode; });
	size_t startVertex = distance(airports.begin(), it);

	size_t destCode = graph.size();

	vector<bool> visitedSet(graph.size(), false);

	dfs(startVertex, destCode, visitedSet, graph);

	cout << "Reachable airports from " << startCode << ":\n\n";

	for (size_t i = 0; i < airports.size(); i++)
	{
		if (visitedSet.at(i) && i != startVertex)
		{
			cout << airports.at(i).code << " - " << airports.at(i).location << "\n";
		}
	}
	cout << "\n\n";
}

void displayNetworkStatistics(const vector<vector<Flight>> &graph, const vector<Airport> &airports)
{	
	double numDirectFlights = 0.0;
	double longestDirectFlight = graph.at(0).at(0).distance;
	double shortestDirectFlight = graph.at(0).at(0).distance;
	size_t numAirports = airports.size();
	size_t mostDirectFlights = graph.at(0).size();
	size_t mostFlightsIndex = graph.at(0).size();
	size_t longestStart = 0;
	size_t longestDest = 0;
	size_t shortestStart = 0;
	size_t shortestDest = 0;

	for (size_t i = 0; i < graph.size(); i++)
	{
		numDirectFlights += graph.at(i).size();
		for (size_t j = 0; j < graph.at(i).size(); j++)
		{
			if (graph.at(i).at(j).distance > longestDirectFlight)
			{
				longestDirectFlight = graph.at(i).at(j).distance;
				longestStart = i;
				longestDest = j;

			}
			if (graph.at(i).at(j).distance < shortestDirectFlight)
			{
				shortestDirectFlight = graph.at(i).at(j).distance;
				shortestStart = i;
				shortestDest = j;
			}
		}
		if (graph.at(i).size() > mostDirectFlights)
		{
			mostDirectFlights = graph.at(i).size();
			mostFlightsIndex = i;
		}
	}

	double directFlightsAverage = numDirectFlights / graph.size();
	numDirectFlights /= 2;

	string longestFirstAirport = airports.at(longestStart).code;
	string longestSecondAirport = airports.at(graph.at(longestStart).at(longestDest).destination).code;

	string shortestFirstAirport = airports.at(shortestStart).code;
	string shortestSecondAirport = airports.at(graph.at(shortestStart).at(shortestDest).destination).code;
	
	cout << "NETWORK STATISTICS\n";
	cout << "--------------------------------------------------------------------------------\n";
	cout << "Total Number of Airports:                         " << setw(30) << numAirports << "\n";
	cout << "Total Number of Direct Flight Connections:        " << setw(30) << numDirectFlights << "\n";
	cout << "Airport With Largest Number of Direct Connections:" << setw(30) << airports.at(mostFlightsIndex).code << "\n";
	cout << "Average Number of Direct Connections:             " << setw(30) << directFlightsAverage << "\n";
	cout << "Longest Direct Flight:                           " << setw(10) << longestFirstAirport << " -> " << longestSecondAirport << " is " << longestDirectFlight << " miles\n";
	cout << "Shortest Direct Flight:                           " << setw(10) << shortestFirstAirport << " -> " << shortestSecondAirport << " is " << shortestDirectFlight << " miles\n\n";
}

int main()
{
	vector<vector<Flight>> graph = createGraph();
	vector<Airport> airports = listAirports();
	int choice = 0;
	string input;

	while (choice != 7)
	{
		cout << "AIRLINE ROUTE PLANNER\n";
		cout << "---------------------\n";
		cout << "1. Display All Airports\n";
		cout << "2. Display Direct Flights from an Airport\n";
		cout << "3. Find Shortest Route\n";
		cout << "4. Check Whether a Route Exists Between Two Airports\n";
		cout << "5. Display Reachable Airports\n";
		cout << "6. Display Network Statistics\n";
		cout << "7. Exit\n";
		cout << "Selection: ";
		getline(cin, input);
		cout << "\n";

		if (input.length() != 1 || !isdigit(input[0]))
		{
			cout << "Error: Please type a number from the list.\n\n";
			continue;
		}

		choice = input[0] - '0';

		if (choice < 1 || choice > 7)
		{
			cout << "Error: Please type a number from the list.\n\n";
			continue;
		}

		switch (choice)
		{
			case 1:
				printAirlines(airports);
				break;
			case 2:
				displayDirectFlights(graph, airports);
				break;
			case 3:
				findShortestRoute(graph, airports);
				break;
			case 4:
				checkIfRouteExists(graph, airports);
				break;
			case 5:
				displayReachableAirports(graph, airports);
				break;
			case 6:
				displayNetworkStatistics(graph, airports);
				break;
			case 7:
				cout << "Exiting now.";
				break;
			default:
				cout << "Please make a selection from the list.\n";
		}
	}

	return 0;
}
