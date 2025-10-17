#include <iostream>
#include <vector>
#include <list>
#include <utility>

using Vertex = unsigned int;
using uint = unsigned int;
using Weight = float;
using VertexWeightPair = std::pair<Vertex, Weight>;

class WeightedGraphAL{
private:
    uint num_vertices;
    uint num_edges;
    std::list<VertexWeightPair> *adj;

public:

    WeightedGraphAL(uint);
    ~WeightedGraphAL();
    void add_edge(const Vertex&, const Vertex&, const Weight&);
    void remove_edge(const Vertex&, const Vertex&, const Weight&);
    std::list<VertexWeightPair> get_adj(const Vertex&) const;
    uint order() const;
    uint size() const;
    void Print_Adjacency_List(const WeightedGraphAL&);

};

WeightedGraphAL::WeightedGraphAL(uint num){
    num_vertices = num;
    num_edges = 0;
    adj = new std::list<VertexWeightPair>[num_vertices];
}

WeightedGraphAL::~WeightedGraphAL(){
    delete[] adj;
    adj = nullptr;
}

void WeightedGraphAL::add_edge(const Vertex& u, const Vertex& v, const Weight& w){
    try{
        if (u < 0 || v < 0 || u==v || u > num_vertices || v > num_vertices ) throw std::invalid_argument("Vertice(s) invalido(s)");
    } catch (const std::invalid_argument& e){
        std::cerr << "Erro: " << e.what() << std::endl;
    }
    adj[u].push_back({v, w});
    adj[v].push_back({u, w});
    num_edges++;
}

void WeightedGraphAL::remove_edge(const Vertex& u, const Vertex& v, const Weight& w){
    try{
        if(u < 0 || v < 0 || u==v || u > num_vertices || v > num_vertices) throw std::invalid_argument("Vertice(s) invalido(s)");
    } catch (const std::invalid_argument& e){
        std::cout << "Erro: " << e.what() << std::endl;
    }
    adj[u].remove({v, w});
    adj[v].remove({u, w});
}

std::list<VertexWeightPair> WeightedGraphAL::get_adj(const Vertex& u) const{
    try{
        if(u < 0 || u > num_vertices) throw std::invalid_argument("Vertice invalido");
    } catch (const std::invalid_argument& e){
        std::cout << "Erro: " << e.what() << std::endl;
    }
    return adj[u];
}

uint WeightedGraphAL::order() const{
    return num_vertices;
}

uint WeightedGraphAL::size() const{
    return num_edges;
}

void WeightedGraphAL::Print_Adjacency_List(const WeightedGraphAL& g){
    std::cout << "num_vertices: " << g.order() << std::endl;
    std::cout << "num_edges: " << g.size() << std::endl;
    for(uint i=0; i < g.order(); i++){
        std::cout << i << ": ";
        for(const auto& p: g.get_adj(i)){
            std::cout << "(" << p.first << ", " << p.second << "), ";
        }
        std::cout << std::endl;
    }
}

int main(){

    uint n=0, m=0, u=0, v=0;
    Weight w=0;
    std::cin >> n;
    std::cin >> m;
    WeightedGraphAL graph(n);
    for(uint i=0; i < m; i++){
        std::cin >> u;
        std::cin >> v;
        std::cin >> w;
        graph.add_edge(u, v, w);
    }
    graph.Print_Adjacency_List(graph);

}