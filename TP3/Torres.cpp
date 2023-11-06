#include <queue>
#include <iostream>
#include <vector>
#include <algorithm>
#include <map>
using namespace std;
int inf = 1e9;
vector<vector<int>> capacity;
vector<vector<int>> adj;
int m = 0;

//El codigo usado de ford-fulkerson lo sacamos del campus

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

        int cantSeccionesFil = 0;
        int cantSeccionesCol = 0;
        for(int i = 0; i<tam;i++){
            cantSeccionesFil += contarPosiblesFila(i, tablero);
            cantSeccionesCol += contarPosiblesCol(i, tablero);
        }

        int cantSecciones = cantSeccionesCol + cantSeccionesFil;
        adj = vector<vector<int>>(cantSecciones+2);
        m = cantSecciones+2;

        //Un nodo por cada seccion de las filas,
        //uno por cada seccion de las columnas, fuente y sumidero
        //Nodo 0 = fuente
        //Nodos 1 a cantSeccionesFil = secciones filas
        //Nodos cantSeccionesFil+1 a cantSecciones = secciones columnas
        //Nodo cantSecciones+1 = sumidero

        capacity = vector<vector<int>>(cantSecciones+2, vector<int>(cantSecciones+2, -inf));
        vector<vector<pair<int, int>>> secciones(tam,(vector<pair<int, int>>(tam, {-1, -1})));
        //El valor que guarda la matriz es {seccion fila, seccion columna}
        //Cada casillero va a ser distinto a todos los demas, moverse por una fila o columna cambia su seccion
        
        int countFil = 0;
        bool elAnteriorEstaRoto = true;
        for(int i = 0;i<secciones.size();i++) {
            for(int j = 0;j<secciones.size();j++){
                if(elAnteriorEstaRoto && !tablero[i][j]){
                    countFil++;
                    secciones[i][j].first = countFil;
                    elAnteriorEstaRoto = false;
                } else if(!elAnteriorEstaRoto && !tablero[i][j] ){
                    secciones[i][j].first = countFil;
                } else if(!elAnteriorEstaRoto && tablero[i][j]){
                    elAnteriorEstaRoto = true;
                }
            }
            elAnteriorEstaRoto = true;
        }
        //Este for arma las filas en la matriz secciones

        int countCol = cantSeccionesFil;
        elAnteriorEstaRoto = true;
        for(int j = 0;j<secciones.size();j++){
            for(int i = 0;i<secciones.size();i++) {
                if(elAnteriorEstaRoto && !tablero[i][j]){
                    countCol++;
                    secciones[i][j].second = countCol;
                    elAnteriorEstaRoto = false;
                } else if(!elAnteriorEstaRoto && !tablero[i][j] ){
                    secciones[i][j].second = countCol;
                } else if(!elAnteriorEstaRoto && tablero[i][j]){
                    elAnteriorEstaRoto = true;
                }
            }
            elAnteriorEstaRoto = true;
        }
        //Este for arma las columnas en la matriz secciones

        for(int i = 0;i<tam;i++){
            for(int j = 0;j<tam;j++){
                if(!tablero[i][j]){
                    adj[secciones[i][j].first].push_back(secciones[i][j].second);
                    capacity[secciones[i][j].first][secciones[i][j].second] = 1;
                    adj[secciones[i][j].second].push_back(secciones[i][j].first);
                    capacity[secciones[i][j].second][secciones[i][j].first] = 0;
                }
            }
        }
        //Este for arma la lista de adyacencia entre los nodos 1 a cantSecciones

        for(int i = 1;i<=cantSeccionesFil;i++){
            adj[0].push_back(i);
            capacity[0][i] = 1;
            adj[i].push_back(0);
            capacity[i][0] = 0;
        }
        for(int i = cantSeccionesFil+1;i<=cantSecciones;i++){
            adj[i].push_back(cantSecciones+1);
            capacity[i][cantSecciones+1] = 1;
            adj[cantSecciones+1].push_back(i);
            capacity[cantSecciones+1][i] = 0;
        }
        //Estos dos for unen los nodos al sumidero y fuente segun corresponda

        cout << maxflow(0, adj.size()-1) << endl;
    }
    return 0;
}
