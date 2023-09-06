#include <iostream>
#include<vector>
using namespace std;

int mid;
int total;
vector<int> libro;
vector<vector<int>> datos;
vector<char> res;
vector<int> suma;

vector<int> sum (vector<int> &v){ //sumas parciales de los elem de libro desde i a n
    vector<int> sol (v.size(),0);
    sol[v.size()-1]= v[v.size()-1];
    for (int i = v.size()-2; i>-1 ;i--) {
        sol[i] = sol[i+1]+v[i];
    }
    return sol;
}


void saldos(int i, int t) {
    if (i == libro.size() - 1) {
        if(t - libro[i] == total)
            datos[i][mid + t - libro[i]] = 1;
        else
            datos[i][mid + t - libro[i]] = 0;

        if (t + libro[i] == total)
            datos[i][mid + t + libro[i]] = 1;
        else
            datos[i][mid + t + libro[i]] = 0;
        return;

    }else if((t<total && t+suma[i]<total)||(t>total && t-suma[i]>total)){ //  si sumando o restando todo lo que queda no alcanza lo corta
        datos[i][mid+t-libro[i]] = 0;
        datos[i][mid+t+libro[i]] = 0;
        return;
    }else{
        if(datos[i][mid+t-libro[i]]== -1){
            saldos(i+1, t - libro[i]);
            if(datos[i+1][mid+t-libro[i]-libro[i+1]] || datos[i+1][mid+t-libro[i]+libro[i+1]])
                datos[i][mid+t-libro[i]] = 1;
            else
                datos[i][mid+t-libro[i]] = 0;
        }
        if(datos[i][mid+t+libro[i]]==-1){
            saldos(i+1, t + libro[i]);
            if(datos[i+1][mid+t+libro[i]-libro[i+1]] || datos[i+1][mid+t+libro[i]+libro[i+1]])
                datos[i][mid+t+libro[i]] = 1;
            else
                datos[i][mid+t+libro[i]] = 0;
        }

        return;
    }
}

void solucion (int i,int t){
    if(i < libro.size()||res[i]=='?'){
        if(datos[i][mid+t-libro[i]]){
            if(res[i]=='#')
                res[i]='-';
            if(res[i]=='+')
                res[i]='?';
            solucion(i+1,t-libro[i]);
        }
        if(datos[i][mid+t+libro[i]]){
            if(res[i]=='#')
                res[i]='+';
            if(res[i]=='-')
                res[i]='?';
            solucion(i+1,t+libro[i]);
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
        suma=sum(libro);
        mid = suma[0];
        datos = vector<vector<int>> (n,vector<int>(2*mid+1,-1));
        res = vector<char>(n,'#');
        saldos(0,0);
        solucion(0,0);



        for (char c:res) {
            cout << c;
        }
        cout << endl;
    }
    return 0;
}

