//esta mal pero da bien de tiempo. el error esta en como lee la tabla
#include <iostream>
#include<vector>
using namespace std;
int mid;
int total;
vector<int> libro;
vector<vector<int>> datos;
vector<char> res;
vector<vector<bool>> signos;


int sum (vector<int> &v){
    int sol = 0;
    for (int i = 0; i<v.size() ;i++) {
        sol += libro[i];
    }
    return sol;
}

void saldos(int i, int t) {
    if (i == libro.size() - 1) {
        if(t - libro[i] == total){
            datos[i][mid + t - libro[i]] = 1;
            signos[0][i]=true;
        }else{
            datos[i][mid + t - libro[i]] = 0;
        }
        if (t + libro[i] == total){
            datos[i][mid + t + libro[i]] = 1;
             signos[1][i]=true;
        }else{
            datos[i][mid + t + libro[i]] = 0;
        return;
        }
    }else{

        if(datos[i][mid+t-libro[i]]== -1){
            saldos(i+1, t - libro[i]);
            if(datos[i+1][mid+t-libro[i]-libro[i+1]] || datos[i+1][mid+t-libro[i]+libro[i+1]]){
                datos[i][mid+t-libro[i]] = 1;
                signos[0][i]=true;
            }else{
                datos[i][mid+t-libro[i]] = 0;
            }
        }
        if(datos[i][mid+t+libro[i]]==-1){
            saldos(i+1, t + libro[i]);
            if(datos[i+1][mid+t+libro[i]-libro[i+1]] || datos[i+1][mid+t+libro[i]+libro[i+1]]){
                datos[i][mid+t+libro[i]] =1;
                signos[1][i]=true;
            }else{
                datos[i][mid+t+libro[i]] = 0;
            }
        }
        return;
    }
}

void solucion (int i,int t){
    if(i < libro.size()||res[i]=='?'){
        if(datos[i][mid+t-libro[i]]==1){
            if(res[i]=='#')
                res[i]='-';
            if(res[i]=='+')
                res[i]='?';
            solucion(i+1,t-libro[i]);
        }
        if(datos[i][mid+t+libro[i]]==1){
            if(res[i]=='#')
                res[i]='+';
            if(res[i]=='-')
                res[i]='?';
            solucion(i+1,t+libro[i]);
        }
    }
}
void resultado(){
    for (int i = 0; i <res.size();i++){
        if(signos[0][i]&&signos[1][i]){
            res[i]='?';
        }else if(signos[0][i]){
            res[i]='-';
        }else{
             res[i]='+';
        }
    }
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
        signos = vector<vector<bool>> (2,vector<bool>(n,false));
        mid = sum(libro);
        datos = vector<vector<int>> (n,vector<int>(2*mid+1,-1));
        res = vector<char>(n,'#');
        saldos(0,0);
        //solucion(0,0);
        resultado();


        for (char c:res) {
            cout << c;
        }
        cout << endl;
    }
    return 0;
}