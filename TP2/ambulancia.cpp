#include <iostream>
#include<vector>
#include <queue>
using namespace std;
const double inf = 1e9;
typedef pair<int,int> pos;
typedef vector<vector<double>> tablero;
typedef vector<vector<bool>> visitado;
pair<bool, double> recorrido;




struct calle {
    pos p;
    double tiempo;
    calle(pos _p, double _tiempo) : p(_p), tiempo(_tiempo) {}
};

bool estaDispo(tablero& t, pos p, int minutos){
    int x = t.size();
    int y = t[0].size();
    bool res = false;
    if((p.first < x && p.first >= 0 && p.second < y && p.second >= 0 ) && (t[p.first][p.second] == 0 || t[p.first][p.second] -1 > minutos)){
        res = true;
    }
    return res;
}



void camino(visitado& visitados, tablero& t, pos inicio, pos final, double tempo){
    queue<calle> cola;
    visitados[inicio.first][inicio.second] = true;
    cola.push(calle(inicio, tempo));



    while(!cola.empty()){
        calle actual = cola.front();
        cola.pop();
        double time = actual.tiempo;
        pos pC = actual.p;

        if(pC == final){
            if(recorrido.first == false){
                recorrido.first = true;
                recorrido.second = time;
            }

            else if(recorrido.second > time){
                recorrido.second = time;
            }
        }

        else{
                pos up = make_pair(pC.first - 1, pC.second);
                pos down = make_pair(pC.first + 1, pC.second);
                pos right = make_pair(pC.first, pC.second + 1);
                pos left = make_pair(pC.first, pC.second - 1);

                if (estaDispo(t, up, time) && !visitados[up.first][up.second]){
                    visitados[up.first][up.second] = true;
                    cola.push(calle(up,time + 1));
                }
                if (estaDispo(t, down, time) && !visitados[down.first][down.second]){
                    visitados[down.first][down.second] = true;
                    cola.push(calle(down,time + 1));
                }

                if (estaDispo(t, left, time) && !visitados[left.first][left.second]){
                    visitados[left.first][left.second] = true;
                    cola.push(calle(left,time + 1));
                }

                if (estaDispo(t, right, time) && !visitados[right.first][right.second]){
                    visitados[right.first][right.second] = true;
                    cola.push(calle(right,time + 1));
                }
        }
    }
}


int main(){
    int n; // Cantidad de casos
    cin >> n;


    for (int c = 0; c < n; c++) {
        recorrido = {false, 0};
        int x, y; // Cantidad de filas y columnas
        cin >> x >> y;

        tablero t(x, vector<double>(y));
        visitado visitados (x, vector<bool>(y,false));

        // Leer el tablero
        for (int i = 0; i < x; ++i) {
            for (int j = 0; j < y; ++j) {
                cin >> t[i][j];
            }
        }

        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        pos hospital = make_pair(x1, y1);
        pos paciente = make_pair(x2, y2);
        camino(visitados, t, hospital, paciente, 0);
        double ida = recorrido.second;

        if(recorrido.first == false){
            cout << "IMPOSIBLE" << endl;
        }

        else{
            visitado visitados (x, vector<bool>(y,false));
            recorrido = {false, 0};
            camino(visitados, t, paciente, hospital, ida);

            if(recorrido.first == false){
                cout << "IMPOSIBLE" << endl;
            }

            else{
                cout << ida << " " <<  recorrido.second << " " << endl;
            }

        }


    }

    return 0;
}

