#include <iostream>
#include<vector>
#include <algorithm>
using namespace std;



bool criterio(vector<double> &x , vector<double>& y) {
    return x[2] < y[2];
}

int solucion(vector<vector<double>> a){
    int mod = 1;
    for (int w = 0; w < 8; w++){
        mod = mod * 10;
    }
    sort(a.begin(), a.end(), criterio);
    int minimo = 0;
    double repes;
    for (vector<double> trio : a) {
        repes += trio[0];
        minimo += (trio[1] * repes);
        minimo = minimo % (mod + 7);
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

        int res = solucion(entradas);
        cout << res << endl;
    }

    return 0;
}
