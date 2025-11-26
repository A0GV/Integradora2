/*
 * Programa para optimización de red de fibra óptica
 *
 * Autor: Adolfo García Vázquez - A01741767
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <unordered_set>
#include <climits>
#include <string>
#include <map>
#include <queue>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <cfloat>

using namespace std;

#define INF INT_MAX
#define Edge pair<int, int> // (destino, peso)
#define Graph vector<vector<Edge>>
#define Vertex pair<int, int> // (distancia, vertice)

struct Point {
    float x, y;
    Point() { x = y = 0; }
    Point(float x, float y) {
        this->x = x;
        this->y = y;
    }
};

struct Colonia {
    string nombre;
    Point posicion;
    bool esCentral;
    int id;
};

// Basado en asc06.cpp
struct GraphMST {
    int V, E, costMSTKruskal;
    vector<pair<int, pair<int, int>>> edges;
    vector<pair<int, int>> selectedEdgesK;
    
    GraphMST(int V, int E) {
        this->V = V;
        this->E = E;
        costMSTKruskal = 0;
    }
    
    void addEdge(int u, int v, int w) {
        edges.push_back({w, {u, v}});
    }
    
    void kruskalMST();
};

// Basado en asc06. cpp
struct DisjointSets {
    int *parent, *rank;
    int n;
    
    DisjointSets(int n) {
        this->n = n;
        parent = new int[n+1];
        rank = new int[n+1];
        for (int i = 0; i <= n; i++) {
            rank[i] = 0;
            parent[i] = i;
        }
    }
    
    int find(int u) {
        if (u != parent[u]) {
            parent[u] = find(parent[u]);
        }
        return parent[u];
    }
    
    void merge(int x, int y) {
        x = find(x);
        y = find(y);
        if (rank[x] > rank[y]) {
            parent[y] = x;
        } else {
            parent[x] = y;
        }
        if (rank[x] == rank[y]) {
            rank[y]++;
        }
    }
};

// Complejidad: O(E log(E)) - Basado en asc06.cpp
void GraphMST::kruskalMST() {
    sort(edges.begin(), edges.end());
    DisjointSets ds(V);
    costMSTKruskal = 0;
    for (auto it : edges) {
        int p1 = ds.find(it.second.first);
        int p2 = ds.find(it.second.second);
        if (p1 != p2) {
            costMSTKruskal += it. first;
            selectedEdgesK.push_back(it.second);
            ds. merge(it.second.first, it.second.second);
        }
    }
}


// geometriaComputacional.cpp
float dist(Point &p1, Point &p2) {
    return sqrt(((p1.x - p2.x)*(p1.x - p2.x)) + ((p1. y-p2.y)*(p1.y - p2.y)));
}

int main() {
    int n, m, k, q;
    cin >> n >> m >> k >> q;
    
    vector<Colonia> colonias(n);
    map<string, int> nombreToId;
    
    // Leer colonias
    for (int i = 0; i < n; i++) {
        cin >> colonias[i].nombre >> colonias[i].posicion.x >> colonias[i].posicion.y >> colonias[i].esCentral;
        colonias[i].id = i;
        nombreToId[colonias[i].nombre] = i;
    }
    
    // Crear grafo para MST usando solo Kruskal
    GraphMST gMST(n, m);
    Graph gDijkstra(n);
    vector<vector<int>> matAdj(n, vector<int>(n, INF));
    map<pair<int,int>, int> costoArista;
    
    // Inicializar diagonal
    for (int i = 0; i < n; i++) {
        matAdj[i][i] = 0;
    }
    
    // Leer conexiones
    for (int i = 0; i < m; i++) {
        string col1, col2;
        int costo;
        cin >> col1 >> col2 >> costo;
        int u = nombreToId[col1];
        int v = nombreToId[col2];
        
        gMST.addEdge(u, v, costo);
        gMST.addEdge(v, u, costo);
        gDijkstra[u].push_back({v, costo});
        gDijkstra[v].push_back({u, costo});
        matAdj[u][v] = matAdj[v][u] = costo;
        costoArista[{min(u,v), max(u,v)}] = costo;
    }
    
    // Leer conexiones con nuevo cableado (costo 0)
    unordered_set<string> nuevoCableado;
    for (int i = 0; i < k; i++) {
        string col1, col2;
        cin >> col1 >> col2;
        int u = nombreToId[col1];
        int v = nombreToId[col2];
        
        // Crear clave ordenada
        string clave =col1 + "-" + col2;
        nuevoCableado.insert(clave);
        
        // Agregar al grafo con costo 0
        gDijkstra[u].push_back({v, 0});
        gDijkstra[v].push_back({u, 0});
        matAdj[u][v] = matAdj[v][u] = 0;
    }
    
    ofstream archivo("checking2.txt");
    
    // 1. MST usando Kruskal sin conexiones de nuevo cableado
    archivo << "-------------------" << endl;
    archivo << "1 – Cableado óptimo de nueva conexión." << endl << endl;
    gMST.kruskalMST();
    int costoTotal = 0;
    
    for (auto edge : gMST.selectedEdgesK) {
        string col1 = colonias[edge. first]. nombre;
        string col2 = colonias[edge.second]. nombre;
        string clave = (col1 < col2) ? col1 + "-" + col2 : col2 + "-" + col1;
        
        if (nuevoCableado.find(clave) == nuevoCableado.end()) {
            int costo = costoArista[{min(edge.first, edge.second), max(edge. first, edge.second)}];
            archivo << col1 << " - " << col2 << " " << costo << endl;
            costoTotal += costo;
        }
    }
    archivo << endl << "Costo Total: " << costoTotal << endl << endl;
    
    // 4.  Nuevas colonias
    archivo << "-------------------" << endl;
    archivo << "4 – Conexión de nuevas colonias." << endl << endl;
    for (int i = 0; i < q; i++) {
        string nombreNueva;
        Point posNueva;
        cin >> nombreNueva >> posNueva.x >> posNueva.y;
        
        float minDist = FLT_MAX;
        string coloniaVecina;
        
        for (int j = 0; j < n; j++) {
            float distancia = dist(posNueva, colonias[j].posicion);
            if (distancia < minDist) {
                minDist = distancia;
                coloniaVecina = colonias[j].nombre;
            }
        }
        
        archivo << nombreNueva << " debe conectarse con " << coloniaVecina << endl;
    }
    
    archivo << endl << "-------------------" << endl;
    archivo. close();
    
    return 0;
}
//g++ -o main.exe main.cpp && main.exe < in.txt > out.txt