#include <iostream>
#include <map>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

struct Edge {
    string destination;
    double flowRate;
    Edge(string dest, double flow) : destination(dest), flowRate(flow) {}
};

class WaterNetwork {
private:
    // Use std::map instead of unordered_map so nodes print in a
    // consistent, predictable (alphabetical) order instead of
    // whatever bucket ord
    er unordered_map happens to use.
    map<string, vector<Edge>> graph;

public:
    void addNode(const string& node) {
        graph[node]; // ensures node exists even with no outgoing pipes
    }

    void addPipe(const string& from, const string& to, double flowRate) {
        graph[from].emplace_back(to, flowRate);
    }

    void displayNetwork() {
        cout << "Water Supply Network:\n"
        for (const auto& pair : graph) {
            cout << pair.first << " -> ";
            const auto& edges = pair.second;

            if (edges.empty()) {
                cout << "(no outgoing pipes)";
            } else {
                for (size_t i = 0; i < edges.size(); ++i) {
                    cout << edges[i].destination << " (Flow: "
                         << fixed << setprecision(1) << edges[i].flowRate
                         << " L/min)";
                    if (i != edges.size() - 1) {
                        cout << ", "; // no trailing comma after the last edge
                    }
                }
            }
            cout << endl;
        }
    }

    // Real leak detection: compare inflow vs outflow at each junction.
    // A pipe simply carrying "less water" (e.g. a pipe feeding a house)
    // is NOT a leak - it's normal consumption. A leak shows up as
    // water going missing between what a node receives and what it
    // passes along.
    void detectLeaks() {
        cout << "\nLeak Detection Report:\n";

        map<string, double> inflow;
        map<string, double> outflow;

        // Make sure every node has an entry, even with 0 flow.
        for (const auto& pair : graph) {
            inflow[pair.first] += 0.0;
            outflow[pair.first] += 0.0;
            for (const auto& edge : pair.second) {
                outflow[pair.first] += edge.flowRate;
                inflow[edge.destination] += edge.flowRate;
            }
        }

        const double TOLERANCE = 0.01; // allow tiny floating point drift
        bool foundLeak = false;

        for (const auto& pair : graph) {
            const string& node = pair.first;
            bool hasOutgoing = !pair.second.empty();
            bool hasIncoming = inflow[node] > 0.0;

            // Only check "pass-through" nodes: they receive water AND
            // are supposed to send it onward. Skip the original source
            // (no incoming pipe) and end-consumers like houses
            // (no outgoing pipe) - both are expected to be "unbalanced".
            if (hasIncoming && hasOutgoing) {
                double diff = inflow[node] - outflow[node];
                if (diff > TOLERANCE) {
                    cout << "Possible leak at " << node << ": "
                         << fixed << setprecision(1) << diff
                         << " L/min unaccounted for (in: " << inflow[node]
                         << ", out: " << outflow[node] << ")\n";
                    foundLeak = true;
                } else if (diff < -TOLERANCE) {
                    cout << "Data anomaly at " << node << ": outflow exceeds inflow by "
                         << fixed << setprecision(1) << -diff
                         << " L/min (in: " << inflow[node]
                         << ", out: " << outflow[node] << ") - check readings\n";
                    foundLeak = true;
                }
            }
        }

        if (!foundLeak) {
            cout << "No leaks detected.\n";
        }
    }
};

int main() {
    WaterNetwork network;

    network.addNode("Source");
    network.addNode("Junction1");
    network.addNode("Junction2");
    network.addNode("House1");
    network.addNode("House2");

    network.addPipe("Source", "Junction1", 25.0);
    network.addPipe("Junction1", "Junction2", 20.0);
    network.addPipe("Junction2", "House1", 8.5);
    network.addPipe("Junction2", "House2", 17.0);

    network.displayNetwork();
    network.detectLeaks();

    return 0;
}
