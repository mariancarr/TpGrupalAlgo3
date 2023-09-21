#include <iostream>
#include<vector>
#include <set>
using namespace std;


set<pair<int, int>> solucion(vector<set<int>>& listaAdy){
    set<pair<int, int>> res;
    for(int i = 0; i<listaAdy.size();i++){
        if(listaAdy[i].size()<3){
            for(int j : listaAdy[i]){
                if(j<i) res.insert({j, i});
                else res.insert({i, j});
            }
        }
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

        int e1, e2;
        for(int e = 0; e<cantEnlaces;e++){
            cin >> e1 >> e2;
            listaAdy[e1].insert(e2);
            listaAdy[e2].insert(e1);
        }

        set<pair<int, int>> res = solucion(listaAdy);
        cout << res.size() << endl;
        for(pair<int, int> enlace : res){
            cout << enlace.first << " " << enlace.second << endl;
        }

    }
    return 0;
}