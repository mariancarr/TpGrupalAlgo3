#include <bits/stdc++.h>

using namespace std;
long nodos = 0;
vector<vector<pair<long, long>>> matriz;

//Todo el código de Kruskal fue sacado de la clase que dio Julián
struct DSU {
    DSU(long n){
        padre = vector<long>(n);
        for(int v = 0; v < n; v++) padre[v] = v;
        tamano = vector<long>(n,1);
    }

    long find(long v){
        while(padre[v] != v) v = padre[v];
        return v;
    }

    void unite(long u, long v){
        u = find(u); v = find(v);
        if(tamano[u] < tamano[v]) swap(u,v);
        //ahora u es al menos tan grande como v
        padre[v] = u;
        tamano[u] += tamano[v];
    }

    vector<long> padre;
    vector<long> tamano;

    //tamano[v] <= n
    //INV: si padre[v] != v entonces tamano[padre[v]] >= 2*tamano[v]
};

void kruskal(vector<tuple<long,long,long>>& E, long n){
    long long res = 0;
    sort(E.begin(),E.end());
    DSU dsu(n);

    long aristas = 0;
    for(auto [w,u,v] : E){
        //u y v estan en distlonga cc?
        if(dsu.find(u) != dsu.find(v)){
            dsu.unite(u,v);
            res += w;
            aristas++;
        }
        if(aristas == n-1) break;
    }

    //if(aristas == n-1) cout<<res<<'\n';
    //else cout<<"IMPOSSIBLE\n";
}

pair<long, long> solucion(long c, vector<vector<long>>& aristas){
    vector<tuple<long, long, long>> pesos;
    for(int i = 0; i<aristas.size();i++){
        pesos.push_back({c*aristas[i][3]-aristas[i][2], aristas[i][0], aristas[i][1]});
    }
    kruskal(pesos, nodos);
    long suma = 0;
    for (int i = 0; i < pesos.size(); i++) {
        suma += get<0>(pesos[i]);
    }
    if(suma == 0){
        long D=0 ,R =0;
        for (int i = 0; i < pesos.size(); i++) {
            D += matriz[get<1>(pesos[i])][get<2>(pesos[i])].first;
            R += matriz[get<1>(pesos[i])][get<2>(pesos[i])].second;
        }
        return make_pair(D,R);
    }else if(0<suma){
        solucion(c/2,aristas);
    }else{
        solucion(2*c-c/2,aristas);
    }

}


int main(){
    long casos; // Cantidad de casos
    cin >> casos;

    for (long c = 0; c < casos; c++) {
        long m;
        cin >> nodos >> m;
        matriz = vector<vector<pair<long, long>>>(nodos+1, vector<pair<long, long>>(nodos+1));
        vector<vector<long>> aristas (m, vector<long>(4, 0));
        for(int i = 0; i<m; i++){
            for(int j = 0; j<4;j++){
                cin >> aristas[i][j];
            }
            matriz[aristas[i][0]][aristas[i][1]]=make_pair(aristas[i][2],aristas[i][3]);

        }
        pair<long, long> respuesta = solucion(5e9, aristas);
        cout << respuesta.first << ' ' << respuesta.second << endl;
    }
    return 0;
}

/*
long main() {
    long n, m;
    cin >> n >> m;
    vector<tuple<long, long, long>> E(m); //(costo,u,v)
    for (long i = 0; i < m; i++) {
        long u, v, w;
        cin >> u >> v >> w;
        u--, v--;
        E[i] = {w, u, v};
    }

    kruskal(E, n);
}
*/