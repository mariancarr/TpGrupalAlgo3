#include <iostream>
#include <vector>
#include <algorithm>
#include <set>

using namespace std;
int inf = 1e9;
vector<int> puestos;
vector<vector<int>> tabla;
int cantPuestos, cantProv;
set<int> resPuestos;
int ultimoInsertado;

void f(int k, int n){ // k es la cantidad que faltan poner, n es el indice del ultimo puesto donde puse proveeduria
    if(tabla[k][n]==inf-1) {
        if (k == 0) { //Si no puedo poner mas proveedurias calculo la suma de los elementos para atras y lo guardo en la tabla
            int suma = 0;
            for (int i = n - 1; i >= 0; i--) {
                suma += puestos[n] - puestos[i];
            }
            tabla[k][n] = suma;
        } else {
            int minOpciones = inf; //Guardo la menor de las opciones posibles para esa casilla
            int mejorPuesto = inf;
            for (int i = n - 1; i >= 0; i--) { //Para cada puesto menor a n voy a buscar el menor costo
                f(k - 1, i); //Hago la recursion para ir llenando los niveles mas altos
                int sumaMedio = 0;
                //Para todos los puestos que quedaron entre la proveeduria que estoy viendo de poner y la ultima que puse, calculo el costo
                for (int j = n - 1; j > i; j--) {
                    sumaMedio += min(abs(puestos[j] - puestos[i]), abs(puestos[n] - puestos[j]));
                }
                sumaMedio += tabla[k - 1][i]; //Sumo el costo a lo que ya tenia guardado en la tabla para saber el costo real
                if(sumaMedio<=minOpciones){ //Esto deberia construir la solucion pero no funciona bien
                    mejorPuesto = min(mejorPuesto, puestos[i]);
                }
                minOpciones = min(sumaMedio, minOpciones); //Me quedo con el menor costo del nivel de abajo
            }

            resPuestos.insert(mejorPuesto);
            if(resPuestos.size()>cantProv){
                resPuestos.erase(ultimoInsertado);
            }
            ultimoInsertado = mejorPuesto;
            tabla[k][n] = minOpciones; //Actualizo la tabla en la posicion inicial
        }
    }
}


int main() {
    int cantCasos;
    cin >> cantCasos;

    for(int j = 0; j < cantCasos; j++){
        cin >> cantPuestos >> cantProv;
        puestos = vector<int>(cantPuestos);
        tabla = vector<vector<int>> (cantProv+1, (vector<int>(cantPuestos+1,inf-1)));
        //Decidimos inicializarlo en inf-1 porque si no hay celdas que la recursion calcula pero que devuelven inf
        //Estas celdas se hubiesen calculado de manera proporcional a la cantidad de proveedurias, pero como cuando se
        //modifican, quedan con inf, la funcion reconoce cuales fueron modificadas y cuales no
        resPuestos = set<int>();
        int x;

        for (int & puesto : puestos) {
            cin >> x;
            puesto = x;
        }
        f(cantProv, cantPuestos);
        cout << tabla[cantProv][cantPuestos] << endl;
        for(int r:resPuestos){
            cout << r << " ";
        }
    }
    return 0;
}