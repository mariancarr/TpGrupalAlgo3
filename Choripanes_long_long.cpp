#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;
long long inf = 9223372036854775807;
vector<long long> puestos;
vector<vector<long long>> pos;
vector<vector<long long>> tabla;


void costo(long long k, long long n){ // k es la cantidad que faltan poner, n es el indice del ultimo puesto donde puse proveeduria
    if(tabla[k][n]==inf-1) {
        if (k == 0) { //Si no puedo poner mas proveedurias calculo la suma de los elementos para atras y lo guardo en la tabla
            long long suma = 0;
            for (long long i = n - 1; i >= 0; i--) {
                suma += puestos[n] - puestos[i];
            }
            tabla[k][n] = suma;
        } else {
            long long minPos = inf;
            long long minOpciones = inf; //Guardo la menor de las opciones posibles para esa casilla
            for (long long i = n - 1; i >= 0; i--) { //Para cada puesto menor a n voy a buscar el menor costo
                costo(k - 1, i); //Hago la recursion para ir llenando los niveles mas altos
                long long sumaMedio = 0;
                //Para todos los puestos que quedaron entre la proveeduria que estoy viendo de poner y la ultima que puse, calculo el costo
                if(tabla[k -1][i]!=inf){
                    for (long long j = n - 1; j > i; j--) {
                        sumaMedio += min(abs(puestos[j] - puestos[i]), abs(puestos[n] - puestos[j]));
                    }
                    sumaMedio += tabla[k -1][i]; //Sumo el costo a lo que ya tenia guardado en la tabla para saber el costo real
                    if (sumaMedio <= minOpciones){
                        minOpciones = sumaMedio; //Me quedo con el menor costo del nivel de abajo
                        minPos = i;
                    }
                }
            }
            tabla[k][n] = minOpciones; //Actualizo la tabla en la posicion inicial
            pos[k-1][n] = minPos;

        }
    }
}

vector<long long> reconstruccion(long long k, long long n){
    vector<long long> res(k,-1);
    long long ult = pos[k-1][n];
    res[k-1] = puestos[ult];
    for (long long i = k-2;i>-1;i--){
        res[i] = puestos[pos[i][ult]];
        ult = pos[i][ult];
    }
    return res;
}

int main() {
    long long cantCasos, cantPuestos, cantProv;
    cin >> cantCasos;

    for(long long j = 0; j < cantCasos; j++){
        cin >> cantPuestos >> cantProv;
        puestos = vector<long long>(cantPuestos);
        tabla = vector<vector<long long>> (cantProv+1, (vector<long long>(cantPuestos+1,inf-1)));
        //Decidimos inicializarlo en inf-1 porque si no hay celdas que la recursion calcula pero que devuelven inf
        //Estas celdas se hubiesen calculado de manera proporcional a la cantidad de proveedurias, pero como cuando se
        //modifican, quedan con inf, la funcion reconoce cuales fueron modificadas y cuales no
        pos = vector<vector<long long>> (cantProv, (vector<long long>(cantPuestos+1,inf)));
        long long x;

        for (long long & puesto : puestos) {
            cin >> x;
            puesto = x;
        }
        costo(cantProv, cantPuestos);
        vector<long long>res =reconstruccion(cantProv, cantPuestos);
        cout << tabla[cantProv][cantPuestos] << endl;
        for(long long i =0;i<cantProv-1;i++){
            cout << res[i] << " ";
        }
        cout<<res[cantProv-1]<<endl;
    }
    return 0;
}

