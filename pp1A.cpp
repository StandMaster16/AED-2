#include <iostream>
#include <vector>
#include <list>

typedef unsigned int uint;
typedef unsigned int Vertex;

class GraphAL{
private:
    uint num_vertices;
    uint num_edges;
    std::list<Vertex> *adj;
public:

    GraphAL(uint num_items): num_vertices(num_items), num_edges(0) {
        adj = new std::list<Vertex>[num_vertices];
    }
    GraphAL(): num_vertices(0), num_edges(0) {}
    ~GraphAL(){
        delete[] adj;
        adj = nullptr;
    }
    void add_edge(Vertex u, Vertex v){
        try {
            if (u==v || u < 0 || v < 0 || u >= num_vertices || v>= num_vertices) throw std::invalid_argument("Vertice(s) invalido(s)");
        } catch (const std::invalid_argument& e){
            std::cout << "Erro: " << e.what() << std::endl;
        }
        adj[u].push_back(v);
        adj[v].push_back(u);
        num_edges++;
    }
    void remove_edge(Vertex u, Vertex v){
        adj[u].remove(v);
        adj[v].remove(u);
        num_edges--;
    }
    std::list<Vertex> get_adj(Vertex &u) const{
        try {
            if (u < 0 || u >= num_vertices) throw std::invalid_argument("Vertice(s) invalido(s)");
        } catch (const std::invalid_argument& e){
            std::cout << "Erro: " << e.what() << std::endl;
        }
        return adj[u];   
    }
    uint order() const{
        return num_vertices;
    }
    uint size() const{
        return num_edges;
    }
};

void Print_Adjancency_List(const GraphAL &g){
    std::cout << "num_vertices: " << g.order() << std::endl;
    std::cout << "num_edges: " << g.size() << std::endl;
    for (uint u=0; u < (g.order()); u++){
        std::cout << u << ": ";
        for (Vertex v: g.get_adj(u)){
            std::cout << v << ", ";
        }
        std::cout << std::endl;
    }
}

int main(){

    uint n=0, m=0, u=0, v=0;
    std::cin >> n;
    std::cin >> m;
    GraphAL graph(n);
    for(uint i=0; i < m; i++){
        std::cin >> u;
        std::cin >> v;
        graph.add_edge(u, v);
    }
    Print_Adjancency_List(graph);

    return 0;
}
