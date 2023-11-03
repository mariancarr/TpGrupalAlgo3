#include <iostream>
#include<vector>
#include<queue>
using namespace std;
typedef vector<vector<int>> matriz;
matriz res;
bool valido;



void bfs(matriz& m, int nodo){

    vector<bool> visitados(m.size(), false);
    visitados[nodo] = true;
    queue<pair<int,int>> q;
    for(int i = 0; i < m.size(); i++){
        int n = m[nodo][i];
        if(n == 1){
            pair<int, int> p = make_pair(i, 1);
            q.push(p);
            visitados[i] = true;
        }
    }


    while(!q.empty()){
        pair<int, int> nodoAux = q.front();
        int nod = nodoAux.first;
        int dist = nodoAux.second;
        q.pop();
        for(int j = 0; j < m.size(); j++){
            int temp = m[nod][j];
            if(!visitados[j]){
                if(temp == 1){
                    visitados[j] = true;
                    pair<int, int> p = make_pair(j, dist + 1);
                    res[nodo][j] = p.second;
                    res[j][nodo] = p.second;
                    q.push(p);
                }
            }
        }
    }
}

void comparacion(matriz& m){
    int n = m.size();

    if(n == 2){
        res[0][1] = 1;
        res[1][0] = 1;
    }

    else{
        for(int k = 0; k < n; k++){
            for(int i = 0; i < n; i++){
                for(int j = 0; j < n; j++){

                    //estos casos no hay que hacer nada, si i == k o j == k estoy comparando la misma celda entre si y si i == j estoy comparando una celda con valor 0 q no tiene q cambiar.
                    if(k == i || k==j || i == j){
                        continue;
                    }


                    //si la celda ya tiene el valor inf quiere decir que ya encontro que esa arista no hace falta pues ya hay otro caso donde esta de mas, por lo tanto no tengo que cambiar ese valor
                    if(res[i][j] == 0){
                        continue;
                    }

                        // si la celda m[i][j] es mayor que la suma de las otras dos quiere decir que no es una arista valida y por lo tanto esta mal la conexion
                    else if(m[i][j] > m[i][k] + m[k][j]) {
                        valido = false;
                        return;
                    }

                    else if(m[i][j] < m[i][k] + m[k][j]){
                        res[i][j] = 1;
                        res[j][i] = 1;
                    }

                        // si la celda m[i][j] es igual a la suma de las otras quiere decir que es un celda innecesaria
                    else if(m[i][j] == m[i][k] + m[k][j]){
                        res[i][j] = 0;
                        res[j][i] = 0;
                    }

                }
            }
        }
    }


}

int main(){
    int n; // Cantidad de casos
    cin >> n;


    for (int c = 0; c < n; c++) {
        valido = true;
        int x ;
        cin >> x;
        matriz valores(x,vector<int>(x,-1));

        // Leer el tablero
        for (int i = 0; i < x; ++i) {
            for (int j = 0; j <= i; ++j) {
                if(i == j){
                    valores[i][j] = 0;
                }

                else{
                    cin >> valores[i][j];
                    valores[j][i] = valores[i][j];
                }
            }
        }
        res = valores;
        comparacion(valores);

        if(!valido){
            cout << "IMPOSIBLE";
        }

        else{
            for(int k = 0; k < valores.size(); k++){
                bfs(res, k);
            }

            cout<< "POSIBLE";
            for(int f = 0; f < valores.size(); f++){
                cout << endl;
                for(int h = 0; h < valores.size(); h++){
                    cout << res[f][h] << " ";
                }
            }

        }
        cout << endl;
    }

    return 0;
}
