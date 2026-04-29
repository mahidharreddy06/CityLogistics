#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <queue>
#include <climits>
#include <algorithm>
#include <iomanip>

using namespace std;

const int INF = 1e9;

// --- DATA STRUCTURES ---

struct Edge {
    int dest;
    int weight;
};

class Graph {
public:
    int V;
    map<int, vector<Edge>> adj;
    map<int, string> names;

    Graph(int vertices) : V(vertices) {}

    void addEdge(int u, int v, int w) {
        adj[u].push_back({v, w});
        adj[v].push_back({u, w}); // Undirected graph for city roads
    }

    void setName(int id, string name) {
        names[id] = name;
    }
    
    string getName(int id) {
        if (names.find(id) != names.end()) return names[id];
        return "Node " + to_string(id);
    }
};

// --- ALGORITHMS ---

class Router {
public:
    // 1. Dijkstra's Algorithm (Shortest Path between two points)
    static void findShortestPath(Graph& g, int start, int end) {
        cout << "\n--- Dijkstra's Algorithm: Shortest Path ---" << endl;
        vector<int> dist(g.V, INF);
        vector<int> parent(g.V, -1);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        dist[start] = 0;
        pq.push({0, start});

        while (!pq.empty()) {
            int d = pq.top().first;
            int u = pq.top().second;
            pq.pop();

            if (d > dist[u]) continue;
            if (u == end) break; // Found destination

            for (auto& edge : g.adj[u]) {
                int v = edge.dest;
                int weight = edge.weight;

                if (dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }

        if (dist[end] == INF) {
            cout << "No path found from " << g.getName(start) << " to " << g.getName(end) << endl;
            return;
        }

        vector<int> path;
        for (int v = end; v != -1; v = parent[v])
            path.push_back(v);
        reverse(path.begin(), path.end());

        cout << "Shortest Path from " << g.getName(start) << " to " << g.getName(end) << ":\n";
        for (int i = 0; i < (int)path.size(); ++i) {
            cout << g.getName(path[i]);
            if (i != (int)path.size() - 1) cout << " -> ";
        }
        cout << "\nTotal Distance: " << dist[end] << " units\n";
    }

    // 2. Prim's Algorithm (Greedy Minimum Spanning Tree)
    static void buildCommunicationNetwork(Graph& g) {
        cout << "\n--- Prim's Algorithm: Minimum Spanning Tree (Greedy) ---" << endl;
        cout << "Calculating the cheapest way to connect all locations with a communication network.\n";
        
        vector<int> key(g.V, INF);
        vector<int> parent(g.V, -1);
        vector<bool> inMST(g.V, false);
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        int start = 0;
        pq.push({0, start});
        key[start] = 0;

        int totalCost = 0;

        while (!pq.empty()) {
            int u = pq.top().second;
            pq.pop();

            if (inMST[u]) continue;
            inMST[u] = true;

            if (parent[u] != -1) {
                cout << "Connect " << g.getName(parent[u]) << " to " << g.getName(u) << " (Cost: " << key[u] << ")\n";
                totalCost += key[u];
            }

            for (auto& edge : g.adj[u]) {
                int v = edge.dest;
                int weight = edge.weight;

                if (!inMST[v] && weight < key[v]) {
                    key[v] = weight;
                    pq.push({key[v], v});
                    parent[v] = u;
                }
            }
        }
        cout << "Total Network Cost: " << totalCost << " units\n";
    }

    // Dynamic Programming: Floyd-Warshall helper
    static vector<vector<int>> getDistanceMatrix(Graph& g) {
        vector<vector<int>> dist(g.V, vector<int>(g.V, INF));
        for (int i = 0; i < g.V; ++i) dist[i][i] = 0;
        for (int u = 0; u < g.V; ++u) {
            for (auto& edge : g.adj[u]) {
                dist[u][edge.dest] = edge.weight;
            }
        }
        for (int k = 0; k < g.V; ++k) {
            for (int i = 0; i < g.V; ++i) {
                for (int j = 0; j < g.V; ++j) {
                    if (dist[i][k] < INF && dist[k][j] < INF)
                        dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
            }
        }
        return dist;
    }

    // 3. Nearest Neighbor (Greedy TSP Approximation)
    static void greedyRoute(Graph& g, int start, vector<int> targets) {
        cout << "\n--- Nearest Neighbor Algorithm (Greedy TSP Approximation) ---" << endl;
        vector<vector<int>> dist = getDistanceMatrix(g);
        
        vector<int> route;
        route.push_back(start);
        vector<bool> visited(g.V, false);
        visited[start] = true;
        
        int curr = start;
        int totalDist = 0;
        
        vector<int> unvisited = targets;

        while (!unvisited.empty()) {
            int nextNode = -1;
            int minDist = INF;
            int removeIdx = -1;

            for (int i = 0; i < (int)unvisited.size(); ++i) {
                int v = unvisited[i];
                if (dist[curr][v] < minDist) {
                    minDist = dist[curr][v];
                    nextNode = v;
                    removeIdx = i;
                }
            }

            if (nextNode == -1) break;

            visited[nextNode] = true;
            route.push_back(nextNode);
            totalDist += minDist;
            curr = nextNode;
            unvisited.erase(unvisited.begin() + removeIdx);
        }

        // Return to start
        totalDist += dist[curr][start];
        route.push_back(start);

        cout << "Greedy Route:\n";
        for (int i = 0; i < (int)route.size(); ++i) {
            cout << g.getName(route[i]);
            if (i != (int)route.size() - 1) cout << " -> ";
        }
        cout << "\nTotal Distance: " << totalDist << " units\n";
    }

    // 4. Held-Karp (Dynamic Programming Exact TSP)
    static void dpRoute(Graph& g, int start, vector<int> targets) {
        cout << "\n--- Held-Karp Algorithm (Dynamic Programming Exact TSP) ---" << endl;
        vector<vector<int>> dist = getDistanceMatrix(g);
        
        // Map original nodes to 0..N indices for bitmasking
        vector<int> nodes;
        nodes.push_back(start);
        for(int t : targets) if(t != start) nodes.push_back(t);
        
        int n = nodes.size();
        if (n > 20) {
            cout << "Too many nodes for DP exact solution!\n";
            return;
        }

        // dp[mask][i] = min distance visiting subset 'mask' ending at 'nodes[i]'
        vector<vector<int>> dp(1 << n, vector<int>(n, INF));
        vector<vector<int>> parent(1 << n, vector<int>(n, -1));

        dp[1][0] = 0; // mask = 1 (only start node visited), ending at index 0

        for (int mask = 1; mask < (1 << n); mask += 2) { // must always include start node (bit 0)
            for (int i = 0; i < n; ++i) {
                if (!(mask & (1 << i))) continue;
                if (dp[mask][i] == INF) continue;

                for (int j = 1; j < n; ++j) {
                    if (mask & (1 << j)) continue; // Already visited

                    int nextMask = mask | (1 << j);
                    int d = dist[nodes[i]][nodes[j]];
                    if (d == INF) continue;

                    if (dp[mask][i] + d < dp[nextMask][j]) {
                        dp[nextMask][j] = dp[mask][i] + d;
                        parent[nextMask][j] = i;
                    }
                }
            }
        }

        // Complete tour by returning to start
        int finalMask = (1 << n) - 1;
        int ans = INF;
        int lastNodeIdx = -1;

        for (int i = 1; i < n; ++i) {
            if (dp[finalMask][i] != INF && dist[nodes[i]][nodes[0]] != INF) {
                int currCost = dp[finalMask][i] + dist[nodes[i]][nodes[0]];
                if (currCost < ans) {
                    ans = currCost;
                    lastNodeIdx = i;
                }
            }
        }

        if (ans == INF) {
            cout << "No valid route found.\n";
            return;
        }

        // Reconstruct path
        vector<int> path;
        int currMask = finalMask;
        int currIdx = lastNodeIdx;
        
        while(currIdx != -1) {
            path.push_back(nodes[currIdx]);
            int prevIdx = parent[currMask][currIdx];
            currMask = currMask ^ (1 << currIdx);
            currIdx = prevIdx;
        }
        reverse(path.begin(), path.end());
        path.push_back(nodes[0]); // Return to start

        cout << "Optimal DP Route:\n";
        for (int i = 0; i < (int)path.size(); ++i) {
            cout << g.getName(path[i]);
            if (i != (int)path.size() - 1) cout << " -> ";
        }
        cout << "\nTotal Distance: " << ans << " units\n";
    }
};

void displayMenu() {
    cout << "\n============================================\n";
    cout << " INTELLIGENT CITY LOGISTICS & COURIER ROUTER\n";
    cout << "============================================\n";
    cout << "1. Find Shortest Path (Dijkstra - Graph)\n";
    cout << "2. Build Minimum Spanning Tree (Prim's - Greedy)\n";
    cout << "3. Calculate Fast Route (Nearest Neighbor - Greedy)\n";
    cout << "4. Calculate Optimal Route (Held-Karp - DP)\n";
    cout << "5. Exit\n";
    cout << "Enter choice: ";
}

int main() {
    // Initialize City Graph
    int numLocations = 7;
    Graph city(numLocations);
    
    city.setName(0, "Warehouse (Start)");
    city.setName(1, "Downtown Alpha");
    city.setName(2, "Suburbs Beta");
    city.setName(3, "Industrial Gamma");
    city.setName(4, "Tech Park Delta");
    city.setName(5, "Uptown Epsilon");
    city.setName(6, "Airport Zeta");

    // Add roads (edges) and distances (weights)
    city.addEdge(0, 1, 10);
    city.addEdge(0, 2, 15);
    city.addEdge(0, 3, 20);
    city.addEdge(1, 2, 35);
    city.addEdge(1, 4, 25);
    city.addEdge(2, 4, 30);
    city.addEdge(2, 5, 20);
    city.addEdge(3, 4, 15);
    city.addEdge(3, 6, 30);
    city.addEdge(4, 5, 10);
    city.addEdge(4, 6, 20);
    city.addEdge(5, 6, 25);

    int choice;
    while (true) {
        displayMenu();
        if (!(cin >> choice)) {
            break;
        }

        if (choice == 1) {
            int dest;
            cout << "Enter destination node (1-6) (e.g., 6 for Airport): ";
            cin >> dest;
            if (dest >= 1 && dest <= 6) {
                Router::findShortestPath(city, 0, dest);
            } else {
                cout << "Invalid destination.\n";
            }
        } 
        else if (choice == 2) {
            Router::buildCommunicationNetwork(city);
        }
        else if (choice == 3) {
            cout << "Finding fast greedy route visiting Downtown(1), Tech Park(4), and Airport(6)...\n";
            vector<int> targets = {1, 4, 6};
            Router::greedyRoute(city, 0, targets);
        }
        else if (choice == 4) {
            cout << "Finding exact optimal DP route visiting Downtown(1), Tech Park(4), and Airport(6)...\n";
            vector<int> targets = {1, 4, 6};
            Router::dpRoute(city, 0, targets);
        }
        else if (choice == 5) {
            cout << "Exiting...\n";
            break;
        }
        else {
            cout << "Invalid choice.\n";
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }

    return 0;
}
