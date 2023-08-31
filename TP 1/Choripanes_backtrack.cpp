#include <iostream>
#include<vector>
#include <algorithm>
using namespace std;
int inf = 1000000007;
int recorre = 0;
vector<pair<int, bool>> puestos = vector<pair<int, bool>>();
pair<int, vector<pair<int, bool>>> res = {inf, puestos};

pair<int, vector<pair<int, bool>>> solucion(vector<pair<int, bool>>& puestos, int proveedurias, bool pongo) {
    pair<int, vector<pair<int, bool>>> subSol;
    if(recorre==0) {
        subSol = res;
    }
    if (proveedurias != 0) {
        if (solucion(subSol.second, proveedurias - 1, true).first < solucion(subSol.second, proveedurias, false).first) {
            subSol.first = {solucion(subSol.second, proveedurias - 1, true).first};
            subSol.second[recorre].second = true;
        } else {
            subSol.first = solucion(subSol.second, proveedurias, false).first;
        }
    } else if (proveedurias == puestos.size() - recorre) {
        while (recorre < puestos.size()) {
            subSol.second[recorre].second = true;
            recorre++;
        }
    } else if (!pongo){
        int costoAtras = puestos[recorre].first;
        int costoAdelante = puestos[puestos.size() - 1].first - puestos[recorre].first;
        bool cambioAtras = false;
        bool cambioAdelante = false;
        for (int i = recorre - 1; i > 0 && !cambioAtras; i--) {
            if (puestos[i].second) {
                costoAtras = puestos[recorre].first - puestos[i].first;
                cambioAtras = true;
            }
        }
        for (int i = recorre + 1; i < puestos.size() && !cambioAdelante; i++) {
            if (puestos[i].second) {
                costoAdelante = puestos[i].first - puestos[recorre].first;
                cambioAdelante = true;
            }
        }
        subSol.first += min(costoAtras, costoAdelante);
    }
    recorre++;
    return subSol;
}

int main() {
    int cantCasos;
    cin >> cantCasos;
    int cantPuestos, cantProv = 0;

    for(int j = 0; j < cantCasos; j++){
        cin >> cantPuestos >> cantProv;
        puestos = vector<pair<int, bool>>(cantPuestos, {0, false});
        int x;
        recorre = puestos.size();

        for (int i = 0; i < puestos.size(); i++) {
            cin >> x;
            puestos[i].first = x;
        }

        pair<int, vector<pair<int, bool>>> solPongo = solucion(puestos, cantProv, true);
        pair<int, vector<pair<int, bool>>> solNoPongo = solucion(puestos, cantProv, false);

        if(solPongo.first<solNoPongo.first){
            res = solPongo;
        } else {
            res = solNoPongo;
        }

        cout << res.first << endl;

        int printeados = 0;
        for(int i = 0; printeados<cantProv;i++){
            if(res.second[i].second){
                cout << res.second[i].first << " ";
            }
        }
    }

    return 0;
}
