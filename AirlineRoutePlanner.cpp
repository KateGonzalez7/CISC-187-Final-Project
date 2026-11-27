#include <iostream>
#include <string>
#include <vector>
using namespace std;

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

// Add to hpp?

vector<vector<Flight>> createGraph()
{
	vector<vector<Flight>> graph = {
		{ { 1, 120.0 },{ 2, 431.0 },{ 3, 346.0 } },
		{ { 0, 120.0 },{ 2, 365.0 },{ 3, 293.0 },{ 10, 2640.0 } },
		{ { 0, 431.0 },{ 1, 365.0 },{ 5, 998.0 },{ 7, 762.0 } },
		{ { 0, 346.0 },{ 1, 293.0 },{ 4, 287.0 },{ 6, 1105.0 } },
		{ { 3, 287.0 },{ 8, 1437.0 } },
		{ { 2, 998.0 },{ 7, 1095.0 },{ 8, 910.0 } },
		{ { 3, 1105.0 },{ 9, 816.0 },{ 11, 1279.0 } },
		{ { 2, 762.0 },{ 5, 1095.0 } },
		{ { 4, 1437.0 },{ 5, 910.0 },{ 10, 1448.0 } },
		{ { 6, 816.0 },{ 10, 869.0 },{ 11, 661.0 } },
		{ { 1, 2640.0 },{ 8, 1448.0 },{ 9, 869.0 } },
		{ { 6, 1279.0 },{ 9, 661.0 } }
	};
	return graph;
}

void printAirlines()
{
	Airport airports[12] = {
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
	cout << "Code    Airport\n";
	cout << "---------------------------\n";
	for (Airport airport : airports)
	{
		cout << airport.code << "  " << airport.location << "\n";
	}
	cout << "\n";
}

int main()
{
	int choice = 0;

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
		cin >> choice;
		cout << "\n";

		switch (choice)
		{
			case 1:
				printAirlines();
				break;
			case 2:
				break;
			case 7:
				cout << "Exiting now.";
				break;
			default:
				cout << "Please make a selection from the list.\n";
		}
	}
}