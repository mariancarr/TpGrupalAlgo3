#include <queue>
#include <stdlib.h>
#include <iostream>
#include<vector>
#include <algorithm>
using namespace std;
#define INF (unsigned)!((int)0)
vector<vector<int>> mFlow;
vector<vector<int>> capacity;
vector<vector<int>> adj;
int mini = INF;

int bfs(int s, int t, vector<int>& parent) {
    fill(parent.begin(), parent.end(), -1);
    parent[s] = -2;
    queue<pair<int, int>> q;
    q.push({s, INF});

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

    while (new_flow = bfs(s, t, parent)) {
        flow += new_flow;
        int cur = t;
        while (cur != s) {
            int prev = parent[cur];
            capacity[prev][cur] -= new_flow;
            capacity[cur][prev] += new_flow;
            if(prev == t ){
                mini = min(mini, capacity[prev][cur]);
            }

            if(cur == t ){
                mini = min(mini, capacity[cur][prev]);
            }

            mFlow[prev][cur] += new_flow;
            mFlow[cur][prev] -= new_flow;
            cur = prev;
        }
    }

    return flow;
}

int main(){
    int n; // Cantidad de casos
    cin >> n;

    for (int c = 0; c < n; c++) {
        int esquinas, calles, companeros;
        cin >> esquinas >> calles >> companeros;

        //lista adyacencia
        capacity = vector<vector<int>>(esquinas + 1, vector<int>(esquinas+1,-1));
        adj = vector<vector<int>>(esquinas + 1,vector<int>());
        mFlow = vector<vector<int>>(esquinas + 1,vector<int>(esquinas, 0));
        int s, d, cant;
        for(int i = 0; i < calles; i++){
            cin >> s >> d >> cant;
            capacity[s][d] = cant;
            capacity[d][s] = cant;
            adj[s].push_back(d);
            adj[d].push_back(s);
        }

        int maxi = maxflow(1, esquinas);
        int res;
        int mini = -10000;
        for(int k = 0; k < esquinas; k++){
            if(mFlow[esquinas][k] != 0){
                if(mFlow[esquinas][k] > mini) {
                    mini = mFlow[esquinas][k];
                }
            }
        }
        mini = abs(mini);
        for(int j = mini; j > 0;j--){
            res = j * companeros;
            if(res <= maxi){
                break;
            }
            else{
                res = 0;
            }
        }


        cout << res;
    }
    return 0;
}
