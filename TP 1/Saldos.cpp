//aviso q anda mal :(

#include <iostream>
#include<vector>
using namespace std;
bool sol;

void saldos(vector<int> &libro,int total, int i,vector<vector<bool>> &signos){
    if(i==libro.size()){
        sol = (total == 0);
        return;
    }else{
        saldos(libro,total - libro[i],i+1,signos); //-
        if(sol){signos[0][i]= true;}
        saldos(libro,total + libro[i],i+1,signos); //+
        if(sol){signos[1][i]= true;}
        return;
    }
}
vector<char> solucion (vector<vector<bool>> &signos){
    vector<char> res;
    for(int i = 0; i < signos[0].size(); i++){
        if(signos[0][i] && signos[1][i]){
            res.push_back('?');
        }else{
            if(signos[0][i]){ res.push_back('-');}
            else{ res.push_back('+');}
        }
    }
    return res;
}


int main() {
    int casos; // Cantidad de casos
    cin >> casos;


    for (int j = 0; j < casos; j++) {

        int n, total; // Cantidad de entredas y total
        cin >> n >> total;

        vector<int> libro(n,0);

        // Leer el libro
        for (int i = 0; i < n; i++) {
                cin >> libro[i];
        }
        vector<vector<bool>> signos (2,( vector<bool>(n,false))); //primera fila si es -, segunda si es +
        saldos(libro,-total,0,signos);

        vector<char> res = solucion(signos);

        for (int i = 0; i < res.size(); i++) {
            cout << res[i];
        }
    }
    return 0;
}
