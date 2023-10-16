#include <iostream>
#include<vector>
#include <set>
#include <algorithm>
using namespace std;
bool encontre;

//El código del DFS con la modificación para hallar puentes fue sacado de https://cp-algorithms.com/graph/bridge-searching.html
//Le hicimos modificaciones para evitar que busque todos los puentes, con encontrar uno solo nos alcanza para
//saber que la arista que estabamos analizando era importante

bool dfs(int v, int p, vector<set<int>>& listaAdy, vector<bool>& visitado, vector<int>& orden, vector<int>& low, int cantVis) {
    if(!encontre) {
        visitado[v] = true;
        orden[v] = low[v] = cantVis++;
        for (int vecino: listaAdy[v]) {
            if (vecino == p) continue;
            if (visitado[vecino]) {
                low[v] = min(low[v], orden[vecino]);
            } else {
                dfs(vecino, v, listaAdy, visitado, orden, low, cantVis);
                low[v] = min(low[v], low[vecino]);
                if (low[vecino] > orden[v])
                    encontre = true;
            }
        }
    }
    return encontre;
}


set<pair<int, int>> solucion(vector<set<int>>& listaAdy, vector<pair<int, int>>& enlaces){
    set<pair<int, int>> res;
    for(pair<int, int> enlace : enlaces){
        listaAdy[enlace.first].erase(enlace.second);
        listaAdy[enlace.second].erase(enlace.first);
        vector<int> ordenVisitado(listaAdy.size(),-1);
        vector<int> low(listaAdy.size(), -1);
        vector<bool> visitado(listaAdy.size(), false);
        encontre = false;
        bool puente = dfs(0,-1, listaAdy, visitado, ordenVisitado, low, 0);
        if(puente){
            if(enlace.first<enlace.second){
                res.insert(enlace);
            } else {
                res.insert({enlace.second, enlace.first});
            }
        }
        listaAdy[enlace.first].insert(enlace.second);
        listaAdy[enlace.second].insert(enlace.first);
    }
    return res;
}




int main(){
    int n; // Cantidad de casos
    cin >> n;

    for (int c = 0; c < n; c++) {
        int cantBases, cantEnlaces;
        cin >> cantBases >> cantEnlaces;

        //Armar la lista de adyacencia
        vector<set<int>> listaAdy(cantBases,set<int>());
        vector<pair<int,int>> enlaces;

        int e1, e2;
        for(int e = 0; e<cantEnlaces;e++){
            cin >> e1 >> e2;
            listaAdy[e1].insert(e2);
            listaAdy[e2].insert(e1);
            enlaces.push_back({e1,e2});
        }




        set<pair<int, int>> res = solucion(listaAdy, enlaces);
        cout << res.size() << endl;
        for(pair<int, int> enlace : res){
            cout << enlace.first << " " << enlace.second << endl;
        }

    }
    return 0;
}