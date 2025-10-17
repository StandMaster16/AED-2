#include <iostream>
#include <vector>
#include <list>
#include <utility>

using UintPair = std::pair<unsigned int, float>;
using uint = unsigned int;
using namespace std;

int main(){
    list<UintPair> *adj;
    uint num_vertices = 4;
    adj = new list<UintPair>[num_vertices];
    uint num_edges = 0, u=0, v=1;
    float w=1.5;

    adj[u].push_back({v, w});
    adj[v].push_back({u, w});
    num_edges++;
    v=2; 
    w=2.4;
    adj[u].push_back({v, w});
    adj[v].push_back({u, w});
    num_edges++;

    for(uint i=0; i < 3; i++){
        for(const auto& p: adj[i]){
            cout << "(" << p.first << ", " << p.second << ")" << " ";
        }
        cout << endl << "num_edges= " << num_edges << endl;
    }

    cout << endl;

    u = 0;
    v = 1;
    w = 1.5;
    
    adj[u].remove({v, w});
    adj[v].remove({u, w});
    num_edges--;

    for(uint i=0; i < 3; i++){
        for(auto& [a, b]: adj[i]){
            cout << "(" << a << ", " << b << ")" << " ";
        }
        cout << endl << "num_edges = " << num_edges << endl;
    }

    return 0;
}