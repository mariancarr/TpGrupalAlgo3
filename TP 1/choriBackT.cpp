#include <iostream>
#include <vector>
#include <stdlib.h>
#include <climits>

using namespace std;
int inf = 1e9;
int minimo = INT_MAX;
vector<int> mejorDis;

int coste(const vector<int>& puesto, const vector<int>& prove) {
    int cost = 0;
    int n = puesto.size();
    int k = prove.size();

    for (int i = 0; i < n; ++i) {
        int minDist = INT_MAX;
        for (int j = 0; j < k; ++j) {
            minDist = min(minDist, abs(puesto[i] - prove[j]));
        }
        cost += minDist;
    }

    return cost;
}

void provedurias(vector<int>& puesto, int i, vector<int>& proves, int cantProves){
    if (i == puesto.size()) {
        if (cantProves == 0) {
            int res = coste(puesto, proves);
            if(res < minimo){
                minimo =  res;
                mejorDis = proves;
            }

        }
        return;
    }

    if(proves.size() +(puesto.size()-i)< cantProves){
        return;
    }

    if(proves.size() + (puesto.size()-i) < cantProves){
        return;
    }

    if (cantProves > 0) {
        proves.push_back(puesto[i]);
        provedurias(puesto, i + 1, proves, cantProves - 1);
        proves.pop_back();
    }
    provedurias(puesto, i + 1, proves, cantProves);
}




int main() {
    int cantCasos;
    cin >> cantCasos;

    for(int j = 0; j < cantCasos; j++) {
        minimo = INT_MAX;
        mejorDis = {};
        int cantPuestos, cantProv;
        cin >> cantPuestos >> cantProv;
        vector<int> puestos = vector<int>(cantPuestos, 0);

        int x;
        for (int i = 0; i < puestos.size(); i++) {
            cin >> x;
            puestos[i] = x;
        }

        if (cantProv != cantPuestos) {
             provedurias(puestos, 0, {}, cantProv);
        }

        cout << minimo << endl;
        for(int u = 0; u < mejorDis.size(); u++){
            cout<< mejorDis[u] << endl;
        }

    }
    return 0;
}
