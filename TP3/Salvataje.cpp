#include <iostream>
#include<vector>
#include <set>
#include <algorithm>
using namespace std;
int inf = 1e9;

int min(vector<int>& v, vector<bool>& s){
    int res = inf+1;
    int minimo = inf+1;
    for(int i = 0;i<v.size();i++){
        if(!s[i]) {
            if (v[i] < minimo) {
                res = i;
                minimo = v[i];
            }
        }
    }
    return res;
}


int dijkstra(vector<set<pair<int, int>>>& listaAdy, int nodoRaiz){
    set<int> analizados;
    vector<bool> analizadosBool(listaAdy.size(), false);
    analizados.insert(nodoRaiz);
    analizadosBool[nodoRaiz] = true;
    vector<int> distancias(listaAdy.size(), inf);
    distancias[nodoRaiz] = 0;
    for(pair<int,int> i: listaAdy[nodoRaiz]){
        distancias[i.first] = i.second;
    }

    while(analizados.size()<listaAdy.size()){
        int nodo = min(distancias, analizadosBool);
        analizados.insert(nodo);
        analizadosBool[nodo] = true;
        for(pair<int, int> ady : listaAdy[nodo]){
            if(!analizadosBool[ady.first]){
                    distancias[ady.first] = min(distancias[ady.first],distancias[nodo] + ady.second);
            }
        }
    }
    return distancias[listaAdy.size()-1];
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
        for(int i = 0; i<4;i++){
            if(i==0){
                listaAdy[0].insert({1, 1});
            } else {
                listaAdy[0].insert({1+cantSalones*i, inf});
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

        int res = dijkstra(listaAdy, 0);
        cout << res << endl;
    }
    return 0;
}
