# 🏙️ Intelligent City Logistics & Courier Router

![C++](https://img.shields.io/badge/c++-%2300599C.svg?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Algorithms](https://img.shields.io/badge/Algorithms-Greedy%20%7C%20DP%20%7C%20Graph-brightgreen?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Completed-success?style=for-the-badge)

A high-performance C++ command-line application designed to optimize logistics and routing in a simulated city network. This project was developed to practically demonstrate the power and trade-offs of various algorithmic paradigms—specifically **Greedy Algorithms** and **Dynamic Programming (DP)**.

---

## 👥 Team Contributors

This project was collaboratively developed by the following team members:

| Name | Registration Number |
| :--- | :--- |
| **K. Kartheek** | AP24110010846 |
| **B. Priyanka** | AP24110010889 |
| **M. Mahidhar Reddy** | AP24110010851 |
| **M. Ujith** | AP24110010973 |
| **Ch. Sujan** | AP24110010833 |

---

## 📖 Project Overview

In the modern era of e-commerce and rapid delivery, logistics companies face massive computational hurdles when determining the fastest routes for couriers and the cheapest ways to establish communication networks between warehouses. 

This project models a city as a **Weighted, Undirected Graph** using an Adjacency List. It provides an interactive CLI that executes classical computer science algorithms to solve these real-world routing and networking problems.

---

## ⚙️ Algorithms Implemented

### 1. Dynamic Programming (DP)
* **Held-Karp Algorithm (Exact TSP):** Computes the mathematically optimal route for a delivery courier visiting multiple locations. It uses bitmasking to track visited nodes and breaks the massive permutation problem down into overlapping subproblems.
* **Floyd-Warshall Algorithm:** Operates under the hood to calculate the all-pairs shortest-path matrix, serving as the necessary foundation for the routing algorithms.

### 2. Greedy Algorithms
* **Prim's Algorithm:** Calculates the Minimum Spanning Tree (MST). In our simulation, it determines the absolute cheapest configuration to connect all city warehouses with a fiber-optic communication network.
* **Nearest Neighbor (TSP Approximation):** A fast, heuristic-based greedy approach where the courier simply drives to the closest unvisited location. It provides a "good enough" route in a fraction of the time of the exact DP solution.

### 3. Graph Algorithms
* **Dijkstra's Algorithm:** Utilizes a priority queue to rapidly find the absolute shortest path between any two single intersections (nodes) in the city map, avoiding heavy traffic/long routes.

---

## 📊 Algorithmic Complexity Analysis

The following table breaks down the theoretical time and space complexities of the algorithms used in this project (V = Vertices, E = Edges).

| Algorithm | Paradigm | Time Complexity | Space Complexity | Use Case in Project |
| :--- | :--- | :--- | :--- | :--- |
| **Prim's Algorithm** | Greedy | O(E log V) | O(V) | Building communication network |
| **Nearest Neighbor** | Greedy | O(V²) | O(V) | Fast approximate courier routing |
| **Dijkstra's Algorithm** | Graph | O(E log V) | O(V) | Point-to-point shortest path |
| **Floyd-Warshall** | Dynamic Programming | O(V³) | O(V²) | Generating distance matrices |
| **Held-Karp (TSP)** | Dynamic Programming | O(V² * 2^V) | O(V * 2^V) | Perfect optimal courier routing |

---

## 📈 Performance: Greedy vs Dynamic Programming

A core objective of this project is to analyze the trade-off between **Computation Speed (Greedy)** and **Mathematical Accuracy (DP)** when solving NP-Hard problems like the Traveling Salesperson Problem (TSP).

| Metric | Nearest Neighbor (Greedy) | Held-Karp (DP) |
| :--- | :--- | :--- |
| **Execution Speed** | Extremely Fast (Instantaneous) | Slower (Exponential scaling) |
| **Accuracy / Routing** | Sub-optimal (Prone to local minimums) | 100% Mathematically Optimal |
| **Scalability** | Can handle thousands of nodes easily | Limited to ~20 nodes before freezing |
| **Best Used When...** | Time is critical and approximations are okay | Precision is required over small datasets |

> **Conclusion:** As demonstrated by the application, the Greedy approach is ideal for massive, real-time routing adjustments on the fly, while the DP approach is reserved for high-stakes, pre-planned VIP deliveries where fuel/distance optimization is paramount.

---

## 🚀 How to Run

1. Ensure you have a C++ compiler installed (e.g., `g++`, `MinGW`, or `clang`).
2. Open your terminal in the project directory.
3. Compile the source code:
   ```bash
   g++ CityLogistics.cpp -o CityLogistics.exe
   ```
4. Run the generated executable:
   ```bash
   ./CityLogistics.exe
   ```
   *(Or simply double-click `CityLogistics.exe` in your file explorer on Windows).*

5. Use the interactive menu to select algorithms and compare their outputs!
