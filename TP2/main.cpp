#include <bits/stdc++.h>

using namespace std;
long nodos = 0;
double res = 0;
pair<long, long> resolucion;
long R = 0;
long D = 0;
vector<vector<long>> aristas;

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

void kruskal(vector<tuple<double,long,long,long>>& E, long n){
    res = 0;
    D = 0;
    R = 0;
    sort(E.begin(),E.end());
    DSU dsu(n);

    long a= 0;
    for(auto [w,u,v,i] : E){
        //u y v estan en distlonga cc?
        if(dsu.find(u) != dsu.find(v)){
            dsu.unite(u,v);
            D += aristas[i][2];
            R += aristas[i][3];
            res += w;
            a++;
        }
        if(a == n-1) break;
    }



}

void solucion(double p, double t){
    vector<tuple<double, long, long,long>> pesos;
    double c=(t+p)/2;
    for(int i = 0; i<aristas.size();i++){
        pesos.push_back({c*aristas[i][3]-aristas[i][2], aristas[i][0]-1, aristas[i][1]-1,i});
    }
    kruskal(pesos, nodos);

    if(abs(res)<1)  {
        resolucion = {D, R};


    }else if(0<res){

            solucion(p, c);


    }else{
            solucion(c,t);


    }

}


int main(){
    long casos; // Cantidad de casos
    cin >> casos;

    for (long c = 0; c < casos; c++) {
        long m;
        cin >> nodos >> m;
        //matriz = vector<vector<pair<long, long>>>(nodos+1, vector<pair<long, long>>(nodos+1));
        aristas= vector<vector<long>>  (m, vector<long>(4, 0));
        for(int i = 0; i<m; i++){

            for(int j = 0; j<4;j++){
                cin >> aristas[i][j];
            }
            //matriz[aristas[i][0]][aristas[i][1]]=make_pair(aristas[i][2],aristas[i][3]);

        }
        solucion(0,1e9); //con otros pisos tipo 1e-2 tmb funciona
        cout << resolucion.first << ' ' << resolucion.second << endl;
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
