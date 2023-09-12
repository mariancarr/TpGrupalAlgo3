#include <iostream>
#include<vector>
#include <algorithm>
using namespace std;
int mod = 1000000007;


bool criterio(vector<double> &x , vector<double>& y) {
    return x[2] < y[2];
}

int correciones(vector<vector<double>> a){
    if(a.size() == 0){
        return 0;
    }

    sort(a.begin(), a.end(), criterio);
    long minimo = 0;
    long repes = 0;
    for (vector<double> trio : a) {
        repes += trio[0];
        int aux = trio[1];
        minimo += aux * repes ;
        minimo = minimo % mod;
    }
    return minimo;
}


int main() {
    int cantCasos;
    cin >> cantCasos;
    for(int j = 0; j < cantCasos; j++){
        int n;
        cin >> n;
        vector<vector<double>> entradas(n, vector<double>(3));
        // Crear un array de conjuntos con la cantidad de alumnos, cada conjunto tiene tres elementos
        for (int i = 0; i < n; i++){
            double minutos;
            cin >> minutos;
            entradas[i][0] = minutos;
        }

        for(int i = 0; i < n; i++){
            double descontento;
            cin >> descontento;
            entradas[i][1] = descontento;
            float coeficiente = entradas[i][0]/descontento;
            entradas[i][2] = coeficiente;
        }

        int res = correciones(entradas);
        cout << res << endl;
    }

    return 0;
}
