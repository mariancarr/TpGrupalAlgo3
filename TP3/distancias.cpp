#include <iostream>
#include<vector>
using namespace std;
typedef vector<vector<int>> matriz;
const int inf = 1e7;
matriz res;
bool valido;

void floyd(matriz& valores){
    int n = valores.size();
    for(int k = 0; k < n; k++){
        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){
                valores[i][j] = min(valores[i][j], valores[i][k] + valores[k][j]);
            }
        }
    }
}

void comparacion(matriz& m){
    int n = m.size();

    // si es 1 le pongo imposible pero tmb probe con posible por las dudas y no funciona
    if(n == 1){
        valido = false;
        return;
    }

    //si el tamaño es 2 lo hago aparte porque el algoritmo de abajo no lo hace bien cuando n es 2
    else if(n == 2){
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
                    if(res[i][j] == inf){
                        continue;
                    }

                    // si la celda m[i][j] es mayor que la suma de las otras dos quiere decir que no es una arista valida y por lo tanto esta mal la conexion
                    else if(m[i][j] > m[i][k] + m[k][j]) {
                        valido = false;
                        return;
                    }

                    //si la celda m[i][j] es menor que la suma de las otras dos quiere decir que esta bien que vaya en la conexion final(puede ser q  primero le ponga un 1 pero desp encuentre un caso en donde no puede ir)
                    else if(m[i][j] < m[i][k] + m[k][j]){
                        res[i][j] = 1;
                    }

                    // si la celda m[i][j] es igual a la suma de las otras quiere decir que es un celda innecesaria
                    else if(m[i][j] == m[i][k] + m[k][j]){
                        res[i][j] = inf;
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
        matriz valores(x,vector<int>(x,inf));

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
            floyd(res);
            cout<< "POSIBLE";
            for(int f = 0; f < valores.size(); f++){
                cout << endl;
                for(int h = 0; h < valores.size(); h++){
                    cout << res[f][h] << " ";
                }
            }

        }

    }

    return 0;
}
