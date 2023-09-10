#include <iostream>
#include<vector>
using namespace std;
int mid;
int total;
vector<int> libro;
vector<vector<int>> datos;
vector<vector<bool>> signos;


int sum (vector<int> &v){
    int sol = 0;
    for (int i = 0; i<v.size() ;i++) {
        sol += libro[i];
    }
    return sol;
}

void saldos(int i, int k) {
    if (i == libro.size() - 1) {
        if(k - libro[i] == total){ //-
            datos[i][mid + k - libro[i]] = 1;
            signos[0][i] = true;
        }else{
            datos[i][mid + k - libro[i]] = 0;
        }
        if (k + libro[i] == total){ //+
            datos[i][mid + k + libro[i]] = 1;
            signos[1][i] = true;
        }else{
            datos[i][mid + k + libro[i]] = 0;
        }
        return;
    }else{
        if(datos[i][mid+k-libro[i]]== -1){ //-
            saldos(i+1, k - libro[i]);
        }
        if(datos[i+1][mid+k-libro[i]-libro[i+1]] || datos[i+1][mid+k-libro[i]+libro[i+1]]){
            datos[i][mid+k-libro[i]] = 1;
            signos[0][i] = true;
        }else{
            datos[i][mid+k-libro[i]] = 0;
        }

        if(datos[i][mid+k+libro[i]]==-1){ //+
            saldos(i+1, k + libro[i]);
        }
        if(datos[i+1][mid+k+libro[i]-libro[i+1]] || datos[i+1][mid+k+libro[i]+libro[i+1]]){
                datos[i][mid+k+libro[i]] =1;
                signos[1][i] = true;
            }else{
                datos[i][mid+k+libro[i]] = 0;
            }
        return;
    }
}

vector<char> solucion(){
    vector<char> res;
    for (int i = 0; i < libro.size(); i++) {
        if(signos[0][i] && signos[1][i])
            res.push_back('?');
        else if (signos[0][i])
            res.push_back('-');
        else
            res.push_back('+');
    }
    return res;
}

int main() {
    int casos; // Cantidad de casos
    cin >> casos;
    for (int j = 0; j < casos; j++) {
        int n, w; // Cantidad de entredas y total
        cin >> n >> w;
        libro = vector<int>();
        int x;
        // ingresa el libro
        for (int i = 0; i < n; i++) {
            cin >> x;
            libro.push_back(x/100);
        }
        total = w/100;
        mid = sum(libro);
        datos = vector<vector<int>> (n,vector<int>(2*mid+1,-1));
        signos = vector<vector<bool>>(2,vector<bool> (n, false));
        saldos(0,0);
        vector<char> res = solucion();

        for (char c:res) {
            cout << c;
        }
        cout << endl;
    }
    return 0;
}
