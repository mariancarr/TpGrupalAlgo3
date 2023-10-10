#include <bits/stdc++.h>

using namespace std;
pair<long, long> resolucion = {0,0};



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

tuple<long,long, double> kruskal(vector<tuple<double,long,long,long>>& E, long n, vector<vector<long>>& aristas){
    double res = 0;
    long D = 0;
    long R = 0;
    sort(E.begin(),E.end());
    DSU dsu(n);

    long a= 0;
    for(tuple<double, long, long, long> t : E){
        //u y v estan en distlonga cc?
        long u = get<1>(t);
        long v = get<2>(t);
        long i = get<3>(t);
        double w = get<0>(t);
        if(dsu.find(get<1>(t)) != dsu.find(get<2>(t))){
            dsu.unite(u,v);
            D += aristas[i][2];
            R += aristas[i][3];
            res += w;
            a++;
        }

        if(a == n-1){
            return {D, R, res};
        };
    }
    return {D, R, res};


}


void solucion(double p, double t, vector<vector<long>>& aristas, int ciclos, long nodos){
    ciclos++;
    vector<tuple<double, long, long,long>> pesos;
    double c=(t+p)/2;
    for(int i = 0; i<aristas.size();i++){
        pesos.push_back({c*aristas[i][3]-aristas[i][2], aristas[i][0]-1, aristas[i][1]-1,i});
    }
    tuple<long,long, double> m = kruskal(pesos, nodos, aristas);
    double res = get<2>(m);
    long D = get<0>(m);
    long R = get<1>(m);

    if(abs(res)<1e-2 || ciclos == 63)  {

        resolucion.first = D;
        resolucion.second = R;


    }else if(0<res){

        solucion(p, c,aristas, ciclos, nodos);


    }else{
        solucion(c,t, aristas, ciclos, nodos);

    }
}


int main(){
    long casos; // Cantidad de casos
    cin >> casos;

    for (long c = 0; c < casos; c++) {

        long nodos;
        long m;
        cin >> nodos >> m;
        //matriz = vector<vector<pair<long, long>>>(nodos+1, vector<pair<long, long>>(nodos+1));
         vector<vector<long>> aristas (m, vector<long>(4, 0));
        for(int i = 0; i<m; i++){

            for(int j = 0; j<4;j++){
                cin >> aristas[i][j];
            }
            //matriz[aristas[i][0]][aristas[i][1]]=make_pair(aristas[i][2],aristas[i][3]);

        }
         solucion(0,1e9, aristas, 0, nodos); //con 1e-2 y otros parecidos como piso tmb funciona
        cout << resolucion.first << ' ' << resolucion.second << endl;
    }
    return 0;
}
