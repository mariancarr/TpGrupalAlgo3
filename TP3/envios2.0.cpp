/*
5

4 4 3
1 2 15
2 3 4
3 4 7
2 4 8

3 3 3
1 3 12
1 2 12
2 3 12

3 3 3
1 3 3
1 2 4
2 3 5

4 4 2
1 2 15
2 4 7
2 3 4
3 4 7

4 4 5
1 2 2
1 3 7
2 4 5
3 4 2


 12,18,6,8,0
  */

#include <queue>
#include <iostream>
#include<vector>
#include <algorithm>
using namespace std;
int inf = 1e7;
vector<vector<int>> capacity;
vector<vector<int>> OGcap;
vector<vector<int>> adj;
int res=0;

//código de max flow sacado de https://cp-algorithms.com/graph/edmonds_karp.html (link que está en el campus)
int bfs(int s, int t, vector<int>& parent) {
    fill(parent.begin(), parent.end(), -1);
    parent[s] = -2;
    queue<pair<int, int>> q;
    q.push({s, inf});

    while (!q.empty()) {
        int cur = q.front().first;
        int flow = q.front().second;
        q.pop();

        for (int next : adj[cur]) {
            if (parent[next] == -1 && capacity[cur][next]) {
                parent[next] = cur;
                int new_flow = min(flow, capacity[cur][next]);
                if (next == t)
                    return new_flow;
                q.push({next, new_flow});
            }
        }
    }

    return 0;
}

int maxflow(int s, int t) {
    int flow = 0;
    vector<int> parent(t+1);
    int new_flow;

    while ((new_flow = bfs(s, t, parent))) {
        flow += new_flow;
        int cur = t;
        while (cur != s) {
            int prev = parent[cur];
            capacity[prev][cur] -= new_flow;
            capacity[cur][prev] += new_flow;
            cur = prev;
        }
    }

    return flow;
}
int divCapacidades(int mid,int esquinas){
    capacity = vector<vector<int>>(esquinas + 1, vector<int>(esquinas+1,0));
    for (int i = 0; i < adj.size(); i++) {
        for (int j = 0; j < adj[i].size(); j++) {
            capacity[i][adj[i][j]] = OGcap[i][adj[i][j]]/mid;
        }
    }
    return maxflow(1, esquinas);
}

void envios(int piso, int techo,int const compas,int esquinas){
    int mid = (piso + techo)/2; //cantidad de herramientas que carga 1 persona
    if (mid==0){
        res=0;
    }else{
        int max = divCapacidades(mid,esquinas);
        if(compas == max-(max%compas)){
            while(compas == max-(max%compas)){
                mid++;
                max = divCapacidades(mid ,esquinas);
            }
            mid--;
            res = mid*compas;
        }else if(compas>max){
            envios(piso,mid,compas,esquinas);
        }else{
            envios(mid,techo,compas,esquinas);
        }
    }
    return;
}

int main(){
    int n; // Cantidad de casos
    cin >> n;

    for (int c = 0; c < n; c++) {
        int  esquinas, calles, compas;
        cin >>esquinas>> calles >> compas;

        //lista adyacencia
        OGcap = vector<vector<int>>(esquinas + 1, vector<int>(esquinas+1,0));
        adj = vector<vector<int>>(esquinas + 1,vector<int>());
        int s, d, cant;
        for(int i = 0; i < calles; i++){
            cin >> s >> d >> cant;
            OGcap[s][d] = cant;
            adj[s].push_back(d);
        }
        capacity = vector<vector<int>>(esquinas + 1, vector<int>(esquinas+1,0));
        capacity=OGcap;

        int max=maxflow(1, esquinas);
        res = 0;
        if(max-(max%compas) ==compas)
            res=compas;
        else if (max>compas)
            envios(2,max/compas,compas,esquinas);

        cout << res << endl;

    }
    return 0;
}
