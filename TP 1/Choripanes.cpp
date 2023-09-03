#include <iostream>
#include <vector>
#include <algorithm>
#include <set>

using namespace std;
int inf = 1e9;

/* Me da paja comentar linea por linea asi que lo hago aca
 * La idea principal es hacerse una tabla que calcule el costo de poner la proveeduria en ese puesto
 * Si hay mas de una opcion (el primer ejemplo del tp para poner la primera proveeduria podes ponerla en 5 o 15),
 * calcula la de menor costo de todas las opciones.
 * En la tabla se va dejando el menor costo posible de todos y ademas me voy guardando todas las soluciones posibles
 * para compararlas al final. Si encuentro una solucion mejor que la que tenia, vacio el set y agrego la solucion hallada.
 * Uso sets para evitar repetidos.
 * La ultima columna de la tabla tiene el costo minimo de la fila esa.
 * Para encontrar el costo minimo agarro y voy a la posicion de mas arriba a la derecha.
 * Para ver la solucion lexicograficamente minima hago min con todas las soluciones posibles que tengo.
 * Otra cosa, solucionesNivel me dice las soluciones que tenia cuando termine la ultima fila, me sirve para poder
 * analizar todas las combinaciones posibles de las soluciones que ya tenia. Me las guardo aparte porque si voy
 * modificando solucionesPosibles hay cosas que van a loopear mal (creo)
 */


set<set<int>> solucionesPosibles;
set<set<int>> solucionesNivel;
int cantPuestos, cantProv;

pair<int, set<int>> costoPosicion(int fila, int columna, vector<int>& puestos, set<int> solucion){
    //Columna es cantidad de proveedurias que me faltan poner y fila es el indice de puestos
    int costo = 0;
    if(fila==cantProv){ //Si estoy en la ultima fila, todavia no puse ninguna proveeduria, devuelvo infinito
        return {inf,set<int>()};
    } else {
        if(fila == cantProv-1){ //Si no puse ninguna proveeduria, puedo poner en cualquier puesto, entonces calculo la suma
            for(int i = 0; i<puestos.size();i++){
                costo += abs(puestos[i]-puestos[columna]);
            }
        } else {
            for(int i = 0; i<puestos.size();i++){ //Calcula el costo como si pusiese la proveeduria en puestos[columna]
                int minParcial;
                int provMasCercana = inf;
                int puesto = puestos[i];
                if(i!=columna) {
                        for (int j: solucion) {
                            minParcial = min(abs(puesto - j), abs(puesto - puestos[columna]));
                            provMasCercana = min(minParcial, provMasCercana);
                        }
                    costo += provMasCercana;
                }
            }
        }
    }
    solucion.insert(puestos[columna]);
    return {costo, solucion};
}

void llenarTabla(vector<vector<int>>& tabla, vector<int>& puestos){
    for(int filas = tabla.size()-1; filas!=-1;filas--){
        int minFila = inf;
        solucionesPosibles = solucionesNivel;
        solucionesNivel.clear();
        for(int columnas = 0; columnas<tabla[0].size();columnas++){
            if(filas == tabla.size()-1){ //Si estoy en la ultima fila devuelvo infinito porque no puse ninguna proveeduria
                tabla[filas][columnas] = inf;
            } else if(columnas == tabla[0].size()-1){ //En la ultima columna va el minimo de la fila
                    tabla[filas][columnas] = minFila;
                    solucionesPosibles = solucionesNivel;
            } else if (filas == cantProv-1){
                //La anteultima fila es un caso aparte porque si no el for de abajo no va a andar porque solucionesPosibles aca es 0
                set<int> solucion;
                pair<int, set<int>> costoP = costoPosicion(filas, columnas, puestos, solucion);
                tabla[filas][columnas] = costoP.first;
                if(costoP.first == minFila){ //Si el costo es igual al que tenia, agrego la solucion hallada a solucionesNivel
                    solucionesNivel.insert(costoP.second);
                }
                if (costoP.first < minFila) { //Si es menor, actualizo minFila, limpio las solucionesNivel e inserto la nueva solucion
                    minFila = tabla[filas][columnas];
                    solucionesNivel.clear();
                    solucionesNivel.insert(costoP.second);
                }
            } else { //Esto hace medio que lo mismo de arriba pero no podia meterlo aca porque iba a loopear mal
                pair<int, set<int>> costoP = {inf,set<int>()};
                for(set<int> i : solucionesPosibles) {
                    if (!i.count(puestos[columnas])) { //La unica diferencia es que se fija esto para no analizar donde ya puse una proveeduria
                        pair<int, set<int>> costoAnalizar = costoPosicion(filas, columnas, puestos, i);
                        if (costoP.first > costoAnalizar.first) { //Este if busca el menor costo de todas las soluciones que me daba solucionesNivel
                            costoP = costoAnalizar;
                            tabla[filas][columnas] = costoP.first;
                        }
                        if (costoP.first <= minFila) {
                            if (costoP.first < minFila) {
                                minFila = tabla[filas][columnas];
                                solucionesNivel.clear();
                            }
                            solucionesNivel.insert(costoP.second);
                        }
                    }
                }
            }
        }
    }
}

int main() {
    int cantCasos;
    cin >> cantCasos;

    for(int j = 0; j < cantCasos; j++){
        cin >> cantPuestos >> cantProv;
        vector<int> puestos = vector<int>(cantPuestos, 0);
        vector<vector<int>> tabla = vector<vector<int>> (cantProv+1, (vector<int>(cantPuestos+1,0)));
        solucionesPosibles = set<set<int>>();
        solucionesNivel = set<set<int>>();
        int x;

        for (int i = 0; i < puestos.size(); i++) {
            cin >> x;
            puestos[i] = x;
        }

        if(cantProv != cantPuestos) {
            llenarTabla(tabla, puestos);
            cout << tabla[0][tabla[0].size()-1] << endl;

            set<int> res = {inf};
            for(set<int> i : solucionesPosibles){ //Busco la lexicograficamente minima
                res = min(res, i);
            }

            for(int num : res){
                cout << num << " ";
            }
        } else {
            cout << 0 << endl;
            for(int num : puestos){
                cout << num << " ";
            }
        }
    }

    return 0;
}