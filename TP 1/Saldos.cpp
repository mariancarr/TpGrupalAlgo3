//aviso q anda mal :(

#include <iostream>
#include<vector>
using namespace std;

int mid;
int total;
vector<int> libro;
vector<vector<bool>> datos;
vector<vector<bool>> signos;

int sum (vector<int> &v){
    int res = 0;
    for (int i:v) {
        res += i;
    }
    return res;
}

void saldos(int i, int t){

    if(i == libro.size()-1){
        if(t-libro[i]==total)
            datos[i][mid + t - libro[i]] = true;
        if(t+libro[i]==total)
            datos[i][mid + t + libro[i]] = true;
        return;
    }else{
        saldos(i+1, t - libro[i]);
        saldos(i+1, t + libro[i]);
        if(datos[i+1][mid+t-libro[i]-libro[i+1]] || datos[i+1][mid+t-libro[i]+libro[i+1]])
            datos[i][mid+t-libro[i]] = true;
        if(datos[i+1][mid+t+libro[i]-libro[i+1]] || datos[i+1][mid+t+libro[i]+libro[i+1]])
            datos[i][mid+t+libro[i]] = true;

        return;
    }

}

void sig (int i,int t){
    if(i < libro.size()){
        if(datos[i][(mid+t-libro[i])]){
            signos[0][i]=true;
            sig(i+1,t-libro[i]);
        }
        if(datos[i][(mid+t+libro[i])]){
            signos[1][i]=true;
            sig(i+1,t+libro[i]);
        }
    }
}

vector<char> solucion (){
    saldos(0,0);
    sig(0,0);
    vector<char> res;
    for(int i = 0; i < signos[0].size(); i++){
        if(signos[0][i] && signos[1][i]){
            res.push_back('?');
        }else{
            if(signos[0][i])
                res.push_back('-');
            if(signos[1][i])
                res.push_back('+');
        }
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
        // Leer el libro
        for (int i = 0; i < n; i++) {
            cin >> x;
            libro.push_back(x/100);
        }
        total = w/100;

        signos = vector<vector<bool>>  (2,( vector<bool>(n,false)));

        mid = sum(libro);
        datos = vector<vector<bool>> (n,vector<bool>(2*mid+1,false));



        vector<char> res = solucion();

        for (char c:res) {
            cout << c;
        }
        cout << endl;
    }


    return 0;
}
