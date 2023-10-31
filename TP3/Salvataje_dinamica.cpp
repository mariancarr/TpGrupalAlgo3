#include <iostream>
#include<vector>
#include <set>
#include <algorithm>
#include <stack>
using namespace std;
int inf = 1e9;
stack<int> pila;
vector<int> topologico;

void DFS(vector<set<pair<int, int>>>& listaAdy, int nodo, vector<bool>& visitados){
    visitados[nodo] = true;
    for(pair<int, int> n: listaAdy[nodo]){
        if(!visitados[n.first]){
            DFS(listaAdy, n.first, visitados);
        }
    }
    pila.push(nodo);
}

void orTop(stack<int>& pila){
    while(!pila.empty()){
        topologico.push_back(pila.top());
        pila.pop();
    }
}

int solucion(vector<set<pair<int, int>>>& listaAdyEntrada, int nodo){
    vector<int> distancias(listaAdyEntrada.size(), inf);
    distancias[nodo] = 0;
    for(int i = 0; i<topologico.size();i++){
        for(pair<int, int> entrada : listaAdyEntrada[topologico[i]]) {
            distancias[topologico[i]] = min(distancias[topologico[i]], distancias[entrada.first] + entrada.second);
        }
    }
    return distancias[distancias.size()-1];
}

int main(){
    int n; // Cantidad de casos
    cin >> n;

    for (int c = 0; c < n; c++) {
        int cantSalones, cantPasadizos;
        cin >> cantSalones >> cantPasadizos;
        int entrada, salida;
        vector<pair<int, int>> pasadizos;


        for(int i = 0; i<cantPasadizos;i++){
            cin >> entrada >> salida;
            pasadizos.push_back({entrada, salida});
        }

        //Los pares en la lista de adyacencia son {nodo, costo}
        vector<set<pair<int, int>>> listaAdy(cantSalones*4+2);
        vector<set<pair<int,int>>> listaAdyEntrada(cantSalones*4+2);
        vector<bool> visitados(cantSalones*4+2, false);
        pila = stack<int>();
        for(int i = 0; i<4;i++){
            if(i==0){
                listaAdy[0].insert({1, 1});
            }
            listaAdy[cantSalones*(i+1)].insert({cantSalones*4+1, 0});

            for(int j = 1; j<cantSalones;j++){
                listaAdy[j+i*cantSalones].insert({j+i*cantSalones+1,1});
            }
            if(i!=3) {
                for (int j = i; j < pasadizos.size(); j++) {
                    listaAdy[pasadizos[j].first + cantSalones * i].insert({pasadizos[j].second + cantSalones * (i + 1), 2});
                }
            }
            //Lo de arriba construye listaAdy, que por cada nodo tiene las aristas que salen del nodo
        }
        for(int i = 0; i<listaAdy.size();i++){
            for(pair<int, int> arista : listaAdy[i]){
                listaAdyEntrada[arista.first].insert({i, arista.second});
            }
        }
        //La idea del modelo es que para cada salon vamos a tener 4 nodos, uno para cada posibilidad de pasadizos
        //que se usaron (0, 1, 2, 3)

        //Ademas, tenemos un nodo 0 del cual se va a iniciar el algoritmo de Dijkstra y un nodo cantSalones*4+1
        //Al final, lo unico que tenemos que devolver es el camino minimo entre el nodo 0 y el nodo cantSalones*4+1

        //Los nodos que van del 1 a cantSalones(inclusive) son los que usan 0 pasadizos, los que van de cantSalones+1
        //a cantSalones*2 son los que usan 1 pasadizo y asi sucesivamente

        //La distancia de ir del nodo 0 al 1 es 1, si va al primer nodo pero en la situacion en la que se usa algun
        //pasadizo, el costo es infinito porque no tiene sentido

        //La distancia de ir del ultimo salon (habiendo usado cualquier cantidad de pasadizos)
        //al cantSalones*4+1 es 0, porque Lamponne tiene que llegar alultimo salon,
        //se agrega este ultimo nodo por las distintas posibilidades de pasadizos que se tienen.

        DFS(listaAdy, 0, visitados);
        orTop(pila);
        int res = solucion(listaAdyEntrada, 0);
        cout << res << endl;
    }
    return 0;
}

