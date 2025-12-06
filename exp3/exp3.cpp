#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <algorithm>
#include <climits>
#include <functional>
#include <queue>

using namespace std;

class MatrixGraph {
private:
    vector<vector<int>> matrix;
    int vertexNum;
    vector<char> labels;
    
public:
    MatrixGraph(int n) : vertexNum(n) {
        matrix.resize(vertexNum, vector<int>(vertexNum, 0));
        for (int i = 0; i < vertexNum; i++) {
            labels.push_back('A' + i);
        }
    }
    
    // 修正：删除多余的int w，参数列表正确
    void addConnection(int u, int v, int w = 1) {
        matrix[u][v] = w;
        matrix[v][u] = w;
    }
    
    void showMatrix() {
        cout << "Adjacency Matrix:" << endl;
        cout << "  ";
        for (int i = 0; i < vertexNum; i++) {
            cout << labels[i] << " ";
        }
        cout << endl;
        
        for (int i = 0; i < vertexNum; i++) {
            cout << labels[i] << " ";
            for (int j = 0; j < vertexNum; j++) {
                cout << matrix[i][j] << " ";
            }
            cout << endl;
        }
    }
    
    void traverseBFS(int start) {
        vector<bool> visited(vertexNum, false);
        queue<int> q;
        
        cout << "BFS from " << labels[start] << ": ";
        
        visited[start] = true;
        q.push(start);
        
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            cout << labels[curr] << " ";
            
            for (int i = 0; i < vertexNum; i++) {
                if (matrix[curr][i] != 0 && !visited[i]) {
                    visited[i] = true;
                    q.push(i);
                }
            }
        }
        cout << endl;
    }
    
    void traverseDFS(int start) {
        vector<bool> visited(vertexNum, false);
        stack<int> stk;
        
        cout << "DFS from " << labels[start] << ": ";
        
        visited[start] = true;
        stk.push(start);
        
        while (!stk.empty()) {
            int curr = stk.top();
            stk.pop();
            cout << labels[curr] << " ";
            
            for (int i = vertexNum - 1; i >= 0; i--) {
                if (matrix[curr][i] != 0 && !visited[i]) {
                    visited[i] = true;
                    stk.push(i);
                }
            }
        }
        cout << endl;
    }
    
    // 修正：删除多余的cnt++，循环结构正确
    void findShortestPaths(int start) {
        vector<int> dist(vertexNum, INT_MAX);
        vector<bool> processed(vertexNum, false);
        
        dist[start] = 0;
        
        for (int cnt = 0; cnt < vertexNum - 1; cnt++) {
            int minDist = INT_MAX;
            int minIdx = -1;
            
            for (int v = 0; v < vertexNum; v++) {
                if (!processed[v] && dist[v] <= minDist) {
                    minDist = dist[v];
                    minIdx = v;
                }
            }
            
            processed[minIdx] = true;
            
            for (int v = 0; v < vertexNum; v++) {
                if (!processed[v] && matrix[minIdx][v] != 0 &&
                    dist[minIdx] != INT_MAX &&
                    dist[minIdx] + matrix[minIdx][v] < dist[v]) {
                    dist[v] = dist[minIdx] + matrix[minIdx][v];
                }
            }
        }
        
        cout << "Shortest paths from " << labels[start] << ":" << endl;
        for (int i = 0; i < vertexNum; i++) {
            cout << labels[start] << " to " << labels[i] << ": ";
            if (dist[i] == INT_MAX)
                cout << "No path" << endl;
            else
                cout << dist[i] << endl;
        }
    }
};

class ListGraph {
private:
    int nodeCount;
    vector<vector<pair<int, int>>> adjacency;
    
public:
    ListGraph(int n) : nodeCount(n) {
        adjacency.resize(nodeCount);
    }
    
    void connectNodes(int u, int v, int wt = 1) {
        adjacency[u].push_back(make_pair(v, wt));
        adjacency[v].push_back(make_pair(u, wt));
    }
    
    void buildMST(int root) {
        vector<int> parent(nodeCount, -1);
        vector<int> key(nodeCount, INT_MAX);
        vector<bool> inTree(nodeCount, false);
        
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> heap;
        
        key[root] = 0;
        heap.push(make_pair(0, root));
        
        while (!heap.empty()) {
            int u = heap.top().second;
            heap.pop();
            
            inTree[u] = true;
            
            for (const auto& edge : adjacency[u]) {
                int v = edge.first;
                int weight = edge.second;
                
                if (!inTree[v] && weight < key[v]) {
                    key[v] = weight;
                    parent[v] = u;
                    heap.push(make_pair(key[v], v));
                }
            }
        }
        
        cout << "Minimum Spanning Tree Edges:" << endl;
        int sum = 0;
        for (int i = 1; i < nodeCount; i++) {
            if (parent[i] != -1) {
                cout << char('A' + parent[i]) << "-" << char('A' + i) << " : " << key[i] << endl;
                sum += key[i];
            }
        }
        cout << "Total Weight: " << sum << endl;
    }
    
    void findCutVertices() {
        vector<int> discoveryTime(nodeCount, -1);
        vector<int> lowestReachable(nodeCount, -1);
        vector<int> treeParent(nodeCount, -1);
        vector<bool> isArticulation(nodeCount, false);
        int timer = 0;
        
        for (int i = 0; i < nodeCount; i++) {
            if (discoveryTime[i] == -1) {
                dfsForCutVertices(i, discoveryTime, lowestReachable, treeParent, isArticulation, timer);
            }
        }
        
        cout << "Articulation Points: ";
        bool exists = false;
        for (int i = 0; i < nodeCount; i++) {
            if (isArticulation[i]) {
                cout << char('A' + i) << " ";
                exists = true;
            }
        }
        if (!exists) cout << "None";
        cout << endl;
    }

private:
    // 修正：删除多余的;
    void dfsForCutVertices(int u, vector<int>& disc, vector<int>& low,
                                             vector<int>& parent, vector<bool>& art, int& time) {
        disc[u] = low[u] = ++time;
        int childCount = 0;
        
        for (const auto& conn : adjacency[u]) {
            int v = conn.first;
            
            if (disc[v] == -1) {
                childCount++;
                parent[v] = u;
                
                dfsForCutVertices(v, disc, low, parent, art, time);
                
                low[u] = min(low[u], low[v]);
                
                if (parent[u] == -1 && childCount > 1)
                    art[u] = true;
                    
                if (parent[u] != -1 && low[v] >= disc[u])
                    art[u] = true;
            } else if (v != parent[u]) {
                low[u] = min(low[u], disc[v]);
            }
        }
    }
};

// 修正：删除多余的3);
int main() {
    cout << "--- Graph 1 Analysis ---" << endl;
    
    MatrixGraph g1(5);
    g1.addConnection(0, 1);
    g1.addConnection(0, 2);
    g1.addConnection(1, 3);
    g1.addConnection(2, 3);
    g1.addConnection(3, 4);
    
    g1.showMatrix();
    cout << endl;
    
    g1.traverseBFS(0);
    g1.traverseDFS(0);
    cout << endl;
    
    g1.findShortestPaths(0);
    cout << endl;
    
    ListGraph lg1(5);
    lg1.connectNodes(0, 1);
    lg1.connectNodes(0, 2);
    lg1.connectNodes(1, 3);
    lg1.connectNodes(2, 3);
    lg1.connectNodes(3, 4);
    lg1.buildMST(0);
    cout << endl;
    
    cout << "--- Graph 2 Analysis ---" << endl;
    
    ListGraph g2(7);
    g2.connectNodes(0, 1);
    g2.connectNodes(0, 2);
    g2.connectNodes(1, 2);
    g2.connectNodes(1, 3);
    g2.connectNodes(2, 4);
    g2.connectNodes(3, 4);
    g2.connectNodes(3, 5);
    g2.connectNodes(4, 5);
    g2.connectNodes(5, 6);
    
    cout << "Testing with different starting points:" << endl;
    
    ListGraph temp1(7);
    temp1.connectNodes(0, 1);
    temp1.connectNodes(0, 2);
    temp1.connectNodes(1, 2);
    temp1.connectNodes(1, 3);
    temp1.connectNodes(2, 4);
    temp1.connectNodes(3, 4);
    temp1.connectNodes(3, 5);
    temp1.connectNodes(4, 5);
    temp1.connectNodes(5, 6);
    cout << "Start at A: ";
    temp1.findCutVertices();
    
    return 0;
}