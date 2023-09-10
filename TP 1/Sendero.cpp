#include <iostream>
#include<vector>
using namespace std;
typedef pair<int,int> pos;
typedef vector<vector<char>> tablero;


pair<bool, int> minimo;
pair<bool, int> maximo;


bool estaDispo(tablero& t, pos p){
    int x = t.size();
    int y = t[0].size();
    bool res = false;
    if((p.first < x && p.first >= 0 && p.second < y && p.second >= 0 ) && t[p.first][p.second] != '#'){
        res = true;
    }
    return res;
}

void caminos(tablero& table, pos p, int accum, pos prevPos) {
    int x = table.size();
    if(x==0)
        return;

    int y = table[0].size();
    if(table[x-1][y-1] == '#')
        return;

    //Caso una fila y una columna
    if(x==1 && x==y){
        if(table[0][0] != '#'){
            minimo = {true, 0};
            maximo = {true, 0};
        }
        return;
    }

    //Caso una fila
    if(x==1){
        bool valido = true;
        for(int i = 1; i<y-1;i++){
            if((table[0][i] == 'L') || (table[0][i] == '#')){
                valido = false;
            }
        }
        if(valido){
            minimo = {true, y-1};
            maximo = {true, y-1};
        }
        return;
    }

    //Caso una columna
    if(y==1){
        bool valido = true;
        for(int i = 1; i<x-1;i++){
            if((table[i][0] == 'L') || (table[i][0] == '#')){
                valido = false;
            }
        }
        if(valido){
            minimo = {true, x-1};
            maximo = {true, x-1};
        }
        return;
    }

    if (estaDispo(table, p)) {
        accum++;
        if (p.first == 0 && p.second == 0) {
            table[p.first][p.second] = '#';
            caminos(table, make_pair(p.first,p.second + 1), accum, p); //derecha
            caminos(table, make_pair(p.first+1,p.second), accum, p); //abajo
        } else if (p.first == x - 1 && p.second == y - 1) {
            maximo.first = true;
            minimo.first = true;
            if (maximo.second < accum) {
                maximo.second = accum;
            }
            if (minimo.second > accum || minimo.second == 0) {
                minimo.second = accum;
            }
        } else {
            char guardar = table[p.first][p.second];
            table[p.first][p.second] = '#';
            pos up = make_pair(p.first - 1, p.second);
            pos down = make_pair(p.first + 1, p.second);
            pos right = make_pair(p.first, p.second + 1);
            pos left = make_pair(p.first, p.second - 1);

            if (prevPos.first == p.first + 1 || prevPos.first == p.first -1) {    //si la pos anterior es vertical o horizontal
                if (guardar == 'I') {
                    if (prevPos.first == p.first - 1)
                        caminos(table, down, accum, p);
                    else
                        caminos(table, up, accum, p);
                } else if (guardar == '+') {
                    caminos(table, left, accum, p);
                    caminos(table, right, accum, p);
                    if (prevPos.first == p.first - 1)
                        caminos(table, down, accum, p);
                    else
                        caminos(table, up, accum, p);
                } else if (guardar == 'L') {
                    caminos(table, left, accum, p);
                    caminos(table, right, accum, p);
                }
            } else if (prevPos.second == p.second + 1 || prevPos.second == p.second - 1) {
                if (guardar == 'I') {
                    if (prevPos.second == p.second - 1)
                        caminos(table, right, accum, p);
                    else
                        caminos(table, left, accum, p);
                } else if (guardar == '+') {
                    caminos(table, down, accum, p);
                    caminos(table, up, accum, p);
                    if (prevPos.second == p.second - 1)
                        caminos(table, right, accum, p);
                    else
                        caminos(table, left, accum, p);
                } else if (guardar == 'L') {
                    caminos(table, down, accum, p);
                    caminos(table, up, accum, p);
                }
            }
            table[p.first][p.second] = guardar;
        }
    }
}

void respuesta(tablero& t){
    pos p = make_pair(0,0);
    caminos(t, p, -1, p);
}

int main(){
    int n; // Cantidad de casos
    cin >> n;


    for (int c = 0; c < n; c++) {
        minimo = {false, 0};
        maximo = {false, 0};
        int x, y; // Cantidad de filas y columnas
        cin >> x >> y;

        tablero t(x, vector<char>(y));

        // Leer el tablero
        for (int i = 0; i < x; ++i) {
            for (int j = 0; j < y; ++j) {
                cin >> t[i][j];
            }
        }

        respuesta(t);

        if(!maximo.first)
            cout << "IMPOSIBLE" << endl;
        else
            cout << "POSIBLE" << " " << minimo.second << " " << maximo.second << endl;
    }

    return 0;
}