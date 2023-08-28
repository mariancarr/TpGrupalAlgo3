#include <iostream>
#include<vector>
using namespace std;
typedef pair<int,int> pos;
typedef vector<vector<char>> tablero;


pair<bool, int> minimo = {false, 0};
pair<bool, int> maximo = {false, 0};
char guardar ;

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
    if(x==0){
        return;
    }
    int y = table[0].size();

    if(table[x-1][y-1] == '#'){
        return;
    }

    accum++;
    //Caso una fila y una columna
    if(x==1 && x==y){
        if(table[0][0] != '#'){
            minimo = {true, 0};
            maximo = {true, 0};
            return;
        }
    }

    //Caso una fila
    if(x==1){
        bool valido = true;
        for(int i = 0; i<y;i++){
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
        for(int i = 0; i<x;i++){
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

        if (estaDispo(table, p)) {       //Aca meto banda de if que la vd q sirven para recortar apenas algun nodo, pero la verdad lo hice por comodidad para ver que estuviese haciendo las cosas bien. Se pueden sacar varios if.
            if (p.first == 0 && p.second == 0) { //Esto no hace falta me di cuenta desp, si quieren se borra
                table[p.first][p.second] = '#';
                pair<int, int> right;
                right.first = p.first;
                right.second = p.second + 1;
                caminos(table, right, accum, p);


                pair<int, int> down;
                down.first = p.first + 1;
                down.second = p.second;
                caminos(table, down, accum, p);
            } else if (p.first == x - 1 && p.second == y - 1) {
                maximo.first = true;
                minimo.first = true;
                if (maximo.second < accum) {
                    maximo.second = accum;
                }
                if (minimo.second > accum || minimo.second == 0) {
                    minimo.second = accum;
                }
            } else if (prevPos.first == p.first + 1 || prevPos.first == p.first -1) {    // aca me fijo porque depende si la pos anterior es vertical o horizontal, puedo moverme en tales direcciones
                guardar = table[p.first][p.second];
                table[p.first][p.second] = '#';
                if (guardar == 'I') {
                    if (prevPos.first == p.first - 1) {
                        pair<int, int> down;
                        down.first = p.first + 1;
                        down.second = p.second;
                        caminos(table, down, accum, p);

                    } else {
                        pair<int, int> up;
                        up.first = p.first - 1;
                        up.second = p.second;
                        caminos(table, up, accum, p);

                    }


                } else if (guardar == '+') {
                    pair<int, int> left;
                    left.first = p.first;
                    left.second = p.second - 1;
                    caminos(table, left, accum, p);


                    pair<int, int> right;
                    right.first = p.first;
                    right.second = p.second + 1;
                    caminos(table, right, accum, p);


                    if (prevPos.first == p.first - 1) {
                        pair<int, int> down;
                        down.first = p.first + 1;
                        down.second = p.second;
                        caminos(table, down, accum, p);

                    } else {
                        pair<int, int> up;
                        up.first = p.first - 1;
                        up.second = p.second;
                        caminos(table, up, accum, p);

                    }
                } else if (guardar == 'L') {
                    pair<int, int> left;
                    left.first = p.first;
                    left.second = p.second - 1;
                    caminos(table, left, accum, p);


                    pair<int, int> right;
                    right.first = p.first;
                    right.second = p.second + 1;
                    caminos(table, right, accum, p);
                }
            } else if (prevPos.second == p.second + 1 || prevPos.second == p.second - 1) {
                guardar = table[p.first][p.second];
                table[p.first][p.second] = '#';
                if (guardar == 'I') {
                    if (prevPos.second == p.second - 1) {
                        pair<int, int> right;
                        right.second = p.second + 1;
                        right.first = p.first;
                        caminos(table, right, accum, p);

                    } else {
                        pair<int, int> left;
                        left.second = p.second - 1;
                        left.first = p.first;
                        caminos(table, left, accum, p);

                    }
                } else if (guardar == '+') {
                    pair<int, int> down;
                    down.first = p.first + 1;
                    down.second = p.second;
                    caminos(table, down, accum, p);


                    pair<int, int> up;
                    up.first = p.first - 1;
                    up.second = p.second;
                    caminos(table, up, accum, p);


                    if (prevPos.second == p.second - 1) {
                        pair<int, int> right;
                        right.first = p.first;
                        right.second = p.second + 1;
                        caminos(table, right, accum, p);

                    } else {
                        pair<int, int> left;
                        left.first = p.first;
                        left.second = p.second - 1;
                        caminos(table, left, accum, p);

                    }

                } else if (guardar == 'L') {
                    pair<int, int> down;
                    down.first = p.first + 1;
                    down.second = p.second;
                    caminos(table, down, accum, p);


                    pair<int, int> up;
                    up.first = p.first - 1;
                    up.second = p.second;
                    caminos(table, up, accum, p);

                }
            }
            table[p.first][p.second] = guardar;
        }

        accum--;
}






void respuesta(tablero& t){
    pos p;
    p.first = 0;
    p.second = 0;

    caminos(t, p, -1, p);
}


int main(){
    int n; // Cantidad de casos
    cin >> n;


    for (int i = 0; i < n; ++i) {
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


        if(!maximo.first){
            cout << "IMPOSIBLE" << endl;
        }

        else{
            cout << "POSIBLE" << " " << minimo.second << " " << maximo.second << endl;
        }
    }

    return 0;
}
