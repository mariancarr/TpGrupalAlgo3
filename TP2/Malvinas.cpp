#include <iostream>
#include<vector>

#include <set>
#include <map>
#include <algorithm>
using namespace std;


set<pair<int, int>> solucion(map<int, set<int>>& listaAdy, vector<int>& grados){
    set<pair<int, int>> res;
    for(int i = 0; i<grados.size();i++){
        if(grados[i]<3){
            for(int j : listaAdy.at(i)){
                if(j<i){
                    res.insert({j, i});
                } else {
                    res.insert({i, j});
                }
            }
        }
    }
    return res;
}




int main(){
    int n; // Cantidad de casos
    cin >> n;


    for (int c = 0; c < n; c++) {
        vector<pair<int, int>> importantes;
        int cantBases, cantEnlaces; // Cantidad de filas y columnas
        cin >> cantBases >> cantEnlaces;

        //Armar la lista de adyacencia
        map<int, set<int>> listaAdy;
        for(int b = 0; b<cantBases;b++){
            listaAdy.insert({b, set<int>()});
        }

        int e1, e2;
        for(int e = 0; e<cantEnlaces;e++){
            cin >> e1 >> e2;
            listaAdy.at(e1).insert(e2);
            listaAdy.at(e2).insert(e1);
        }

        vector<int> grados(cantBases, 0);
        for(int b = 0; b<cantBases; b++){
            grados[b] = listaAdy.at(b).size();
        }

        set<pair<int, int>> res = solucion(listaAdy, grados);
        cout << res.size() << endl;
        for(pair<int, int> enlace : res){
            cout << enlace.first << " " << enlace.second << endl;
        }

    }

    return 0;
}
