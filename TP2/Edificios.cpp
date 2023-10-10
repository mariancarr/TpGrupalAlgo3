#include <bits/stdc++.h>

using namespace std;
int nodos = 0;
double suma = 0;
pair<long, long> res;
long R = 0;
long D = 0;
vector<vector<int>> aristas;

//Todo el código de Kruskal fue sacado de la clase que dio Julián
struct DSU {
    DSU(int n){
        padre = vector<int>(n);
        for(int v = 0; v < n; v++) padre[v] = v;
        tamano = vector<int>(n,1);
    }

    int find(int v){
        while(padre[v] != v) v = padre[v];
        return v;
    }

    void unite(int u, int v){
        u = find(u); v = find(v);
        if(tamano[u] < tamano[v]) swap(u,v);
        //ahora u es al menos tan grande como v
        padre[v] = u;
        tamano[u] += tamano[v];
    }

    vector<int> padre;
    vector<int> tamano;

};

void kruskal(vector<tuple<double,int,int,int>>& E, int n){
    suma = 0;
    D = 0;
    R = 0;
    sort(E.begin(),E.end());
    DSU dsu(n);

    int edges= 0;
    for(auto [w,u,v,i] : E){
        if(dsu.find(u) != dsu.find(v)){
            dsu.unite(u,v);
            D += aristas[i][2];
            R += aristas[i][3];
            suma += w;
            edges++;
        }
        if(edges == n-1) break;
    }
}

void edificios(double p, double t, int ciclos){
    ciclos++;
    vector<tuple<double, int, int, int>> pesos;
    double c=(t+p)/2;

    for(int i = 0; i<aristas.size();i++){
        pesos.push_back({c*aristas[i][3]-aristas[i][2], aristas[i][0]-1, aristas[i][1]-1,i});
    }

    kruskal(pesos, nodos);

    if(abs(suma)<1e-2 || ciclos == 45)
        res = {D, R};
    else if(0<suma)
        edificios(p, c, ciclos);
    else
        edificios(c,t, ciclos);

}


int main(){
    int casos; // Cantidad de casos
    cin >> casos;

    for (int c = 0; c < casos; c++) {
        int m;
        cin >> nodos >> m;
        aristas = vector<vector<int>>  (m, vector<int>(4, 0));
        for(int i = 0; i<m; i++){
            for(int j = 0; j<4;j++){
                cin >> aristas[i][j];
            }
        }
        edificios(1e-8,1e9,0);
        cout << res.first << ' ' << res.second << endl;
    }
    return 0;
}



