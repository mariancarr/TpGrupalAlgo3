#include <iostream>
#include<vector>
#include <algorithm>
using namespace std;

/*Escribo la idea principal aca arriba
 * Es una especie de algoritmo goloso, divide los puestos segun la cantidad de proveedurias
 * Despues, calcula el promedio entre todos los puestos de cada subvector y agarra el mas cercano tomando
 * el menor si hay varios a la misma distancia
 * Despues, suma la distancia de la proveeduria a cada uno de los otros puestos y se devuelve como tupla el
 * puesto promedio del subvector y la distancia total
 * La funcion solucion junta los puestos en un vector y calcula la suma de todos
 */

//Tiene varios fors y whiles porque no supe bien como reducirlo, pero seguro se puede

pair<int, int> subVector(vector<int> puestos, int inicio, int fin){
    pair<int, int> res;
    vector<int> subVectorPuestos;
    while(inicio<fin){
        subVectorPuestos.push_back(puestos[inicio]);
        inicio++;
    }
    int suma = 0;
    for(int i = 0; i<subVectorPuestos.size();i++){
        suma += subVectorPuestos[i];
    }
    int promedio = suma/subVectorPuestos.size();
    int distancia = abs(subVectorPuestos[0]-promedio);
    int puesto = subVectorPuestos[0];
    for(int i = 1; i<subVectorPuestos.size();i++){
        if(abs(subVectorPuestos[i]-promedio)<distancia){
            distancia = abs(subVectorPuestos[i]-promedio);
            puesto = subVectorPuestos[i];
        }
    }
    for(int i = 0;i<subVectorPuestos.size();i++){
        res.second += abs(subVectorPuestos[i]-puesto);
    }
    res.first = puesto;
    return res;
}

pair<int, vector<int>> solucion(vector<int>& puestos, int proveedurias){
    pair<int, vector<int>> res;
    res.first = 0;
    int promedio = puestos.size()/proveedurias;
    vector<int> ubicacionPuestos;
    int i = 0;
    while(i<puestos.size()) {
        if(i+2*promedio<=puestos.size()) {
            ubicacionPuestos.push_back(subVector(puestos, i, i + promedio).first);
            res.first += (subVector(puestos, i, i + promedio).second);
        } else {
            if(ubicacionPuestos.size() != proveedurias) { //Este if lo puse porque si no hay casos en los que ponia proveedurias de mas
                ubicacionPuestos.push_back(subVector(puestos, i, puestos.size()).first);
            }
            res.first += (subVector(puestos, i, puestos.size()).second);
        }
        i += promedio;
    }
    res.second = ubicacionPuestos;
    return res;
}

int main() {
    int cantCasos;
    cin >> cantCasos;
    int cantPuestos, cantProv = 0;
    vector<int> puestos;

    for(int j = 0; j < cantCasos; j++){
        cin >> cantPuestos >> cantProv;
        puestos = vector<int>(cantPuestos, 0);
        int x;

        for (int i = 0; i < puestos.size(); i++) {
            cin >> x;
            puestos[i] = x;
        }


        pair<int, vector<int>> res = solucion(puestos, cantProv);
        cout << res.first << endl;

        if(res.second.size()==1){
            cout << res.second[0] << endl;
        } else {
            for (int i = 0; i < res.second.size() - 1; i++) {
                cout << res.second[i] << " ";
            }
            cout << res.second[res.second.size() - 1] << endl;
        } //Este if y else lo hago para que queden bien los espacios
    }

    return 0;
}
