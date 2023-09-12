#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
int inf = 1e9;

vector<vector<int>> tabla,pos ;

void costo(vector<int> puestos, int k, int n){ // k es la cantidad que faltan poner, n es el indice del ultimo puesto donde puse proveeduria
    if(tabla[k][n]==inf-1) {
        if (k == 0) { //Si no puedo poner mas proveedurias calculo la suma de los elementos para atras y lo guardo en la tabla
            int suma = 0;
            for (int i = n - 1; i >= 0; i--) {
                suma += puestos[n] - puestos[i];
            }
            tabla[k][n] = suma;
        } else {
            int minPos = inf;
            int minOpciones = inf; //Guardo la menor de las opciones posibles para esa casilla
            for (int i = n - 1; i >= 0; i--) { //Para cada puesto menor a n voy a buscar el menor costo
                costo(puestos, k - 1, i); //Hago la recursion para ir llenando los niveles mas altos
                int sumaMedio = 0;
                //Para todos los puestos que quedaron entre la proveeduria que estoy viendo de poner y la ultima que puse, calculo el costo
                if(tabla[k -1][i]!=inf){
                    for (int j = n - 1; j > i; j--) {
                        sumaMedio += min(abs(puestos[j] - puestos[i]), abs(puestos[n] - puestos[j]));
                    }
                    sumaMedio += tabla[k -1][i]; //Sumo el costo a lo que ya tenia guardado en la tabla para saber el costo real
                    if (sumaMedio <= minOpciones){
                        minOpciones = sumaMedio; //Me quedo con el menor costo del nivel de abajo
                        minPos = i; // y me guardo en la segunda tabla la posicion
                    }
                }
            }
            tabla[k][n] = minOpciones; //Actualizo la tabla en la posicion inicial
            pos[k-1][n] = minPos;

        }
    }
}

vector<int> reconstruccion(vector<int> puestos,int k, int n){
    vector<int> res(k,-1);
    int ult = pos[k-1][n];
    res[k-1] = puestos[ult];
    for (int i = k-2;i>-1;i--){
        res[i] = puestos[pos[i][ult]];
        ult = pos[i][ult];
    }
    return res;
}

int main() {
    vector<int> puestos;
    int cantCasos, cantPuestos, cantProv;
    cin >> cantCasos;

    for(int j = 0; j < cantCasos; j++){
        cin >> cantPuestos >> cantProv;
        puestos = vector<int>(cantPuestos);
        tabla = vector<vector<int>> (cantProv+1, (vector<int>(cantPuestos+1,inf-1)));
        //Decidimos inicializarlo en inf-1 porque si no hay celdas que la recursion calcula pero que devuelven inf
        //Estas celdas se hubiesen calculado de manera proporcional a la cantidad de proveedurias, pero como cuando se
        //modifican, quedan con inf, la funcion reconoce cuales fueron modificadas y cuales no
        pos = vector<vector<int>> (cantProv, (vector<int>(cantPuestos+1,inf)));
        int x;

        for (int & puesto : puestos) {
            cin >> x;
            puesto = x;
        }
        costo(puestos, cantProv, cantPuestos);
        vector<int>res =reconstruccion(puestos, cantProv, cantPuestos);
        cout << tabla[cantProv][cantPuestos] << endl;
        for(int i =0;i<cantProv-1;i++){
            cout << res[i] << " ";
        }
        cout<<res[cantProv-1]<<endl;
    }
    return 0;
}


