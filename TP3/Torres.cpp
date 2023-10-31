#include <queue>
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int inf = 1e9;
vector<vector<int>> capacity;
vector<vector<int>> adj;
int m = 0;

int contarPosiblesFila(int fila, vector<vector<bool>>& tablero){
    bool vengoDePedacito = false;
    int count = 0;
    for(int i = 0;i<tablero.size();i++){
        if(vengoDePedacito && tablero[fila][i]){
            vengoDePedacito = false;
        } else if(!vengoDePedacito && !tablero[fila][i]){
            count++;
            vengoDePedacito = true;
        }
    }
    return count;
}

int contarPosiblesCol(int col, vector<vector<bool>>& tablero){
    bool vengoDePedacito = false;
    int count = 0;
    for(int i = 0;i<tablero.size();i++){
        if(vengoDePedacito && tablero[i][col]){
            vengoDePedacito = false;
        } else if(!vengoDePedacito && !tablero[i][col]){
            count++;
            vengoDePedacito = true;
        }
    }
    return count;
}

int bfs(int s, int t, vector<int>& parent) {
    fill(parent.begin(), parent.end(), -1);
    parent[s] = -2;
    queue<pair<int, int>> q;
    q.push({s, inf});

    while (!q.empty()) {
        int cur = q.front().first;
        int flow = q.front().second;
        q.pop();

        for (int next : adj[cur]) {
            if (parent[next] == -1 && capacity[cur][next]) {
                parent[next] = cur;
                int new_flow = min(flow, capacity[cur][next]);
                if (next == t)
                    return new_flow;
                q.push({next, new_flow});
            }
        }
    }

    return 0;
}

int maxflow(int s, int t) {
    int flow = 0;
    vector<int> parent(m);
    int new_flow;

    while (new_flow = bfs(s, t, parent)) {
        flow += new_flow;
        int cur = t;
        while (cur != s) {
            int prev = parent[cur];
            capacity[prev][cur] -= new_flow;
            capacity[cur][prev] += new_flow;
            cur = prev;
        }
    }

    return flow;
}

int main(){
    int n; // Cantidad de casos
    cin >> n;

    for (int c = 0; c < n; c++) {
        int tam;
        cin >> tam;
        vector<vector<bool>> tablero(tam, vector<bool>(tam, false));
        int valor;
        for(int fila = 0;fila<tam;fila++){
            for(int columna = 0;columna<tam;columna++){
                cin >> valor;
                if(valor){
                    tablero[fila][columna] = true;
                }
            }
        }
        adj = vector<vector<int>>(tablero.size()*2+2);
        m = adj.size();
        //Un nodo por cada fila, uno por cada columna, fuente y sumidero
        //Nodo 0 = fuente
        //Nodos 1 a tablero.size() = filas
        //Nodos tablero.size()+1 a tablero.size()*2 = columnas
        //Nodo tablero.size()*2+1 = sumidero
        capacity = vector<vector<int>>(tablero.size()*2+2, vector<int>(tablero.size()*2+2, -1));
        for(int i = 1;i<=tablero.size();i++){
            capacity[0][i] = contarPosiblesFila(i-1, tablero);
            capacity[i][0] = capacity[0][i];
            adj[0].push_back(i);
            adj[i].push_back(0);
            capacity[adj.size()-1][i+tablero.size()] = contarPosiblesCol(i-1, tablero);
            capacity[i+tablero.size()][adj.size()-1] = capacity[adj.size()-1][i+tablero.size()];
            adj[adj.size()-1].push_back(i+tablero.size());
            adj[i+tablero.size()].push_back(adj.size()-1);
            for(int j = 1;j<=tablero.size();j++){
                if(!tablero[i-1][j-1]){
                    adj[i].push_back(j+tablero.size());
                    adj[j+tablero.size()].push_back(i);
                    capacity[i][j+tablero.size()] = inf;
                    capacity[j+tablero.size()][i] = inf;
                }
            }
        }
        for(int i = 0; i<adj.size();i++){
            capacity[i][i] = 0;
        }

        int res = maxflow(0, tablero.size()*2+1);
        cout << res << endl;
    }
    return 0;
}