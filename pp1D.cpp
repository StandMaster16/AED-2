#include <iostream>
#include <vector>
#include <list>
#include <limits>
#include <optional>

using Vertex = unsigned int;
using uint = unsigned int;
using Weight = float;

class WeightedGraphAM{
private:
    uint num_vertices;
    uint num_edges;
    std::vector<std::vector<Weight>> adj;

public:

    WeightedGraphAM(uint);
    ~WeightedGraphAM(){} //adj se destroi automaticamente
    void add_edge(const Vertex&, const Vertex&, const Weight&);
    void remove_edge(const Vertex&, const Vertex&, const Weight&);
    std::list<Vertex> get_adj(const Vertex&) const;
    std::optional<Weight> get_weigth(const Vertex&, const Vertex&) const;
    std::vector<std::vector<Weight>> get_adj_matrix() const;
    uint order() const;
    uint size() const;

};

WeightedGraphAM::WeightedGraphAM(uint num){
    num_vertices = num;
    num_edges = 0;
    adj = std::vector<std::vector<Weight>>(num_vertices, std::vector<Weight>(num_vertices, std::numeric_limits<Weight>::infinity()));
}

void WeightedGraphAM::add_edge(const Vertex& u, const Vertex& v, const Weight& w){
    try{
        if (u < 0 || v < 0 || u == v || u > num_vertices || v > num_vertices) throw std::invalid_argument("Vertice(s) invalido(s)");
    } catch (const std::invalid_argument& e){
        std::cout << ("Erro: ") << e.what() << std::endl;
    }

    adj[u][v] = w;
    adj[v][u] = w;
    num_edges++;
}

void WeightedGraphAM::remove_edge(const Vertex& u, const Vertex& v, const Weight& w){
    try{
        if (u < 0 || v < 0 || u == v || u > num_vertices || v > num_vertices) throw std::invalid_argument("Vertice(s) invalido(s)");
    } catch (const std::invalid_argument& e){
        std::cout << ("Erro: ") << e.what() << std::endl;
    }

    adj[u][v] = std::numeric_limits<Weight>::infinity();
    adj[v][u] = std::numeric_limits<Weight>::infinity();
    num_edges--;
}

std::list<Vertex> WeightedGraphAM::get_adj(const Vertex& u) const{
    try{
        if (u < 0 || u > num_vertices) throw std::invalid_argument("Vertice invalido");
    } catch (const std::invalid_argument& e){
        std::cout << "Erro: " << e.what() << std::endl;
    }

    std::list<Vertex> adjacences;
    for(uint v=0; v < num_vertices; v++){
        if(adj[u][v] != std::numeric_limits<Weight>::infinity()) adjacences.push_back(v);
    }
    return adjacences;
}

std::optional<Weight> WeightedGraphAM::get_weigth(const Vertex& u, const Vertex& v) const{
    try{
        if (u < 0 || v < 0 || u == v || u > num_vertices || v > num_vertices) throw std::invalid_argument("Vertice(s) invalido(s)");
    } catch (const std::invalid_argument& e){
        std::cout << ("Erro: ") << e.what() << std::endl;
    }

    return adj[u][v];
}

std::vector<std::vector<Weight>> WeightedGraphAM::get_adj_matrix() const{
    return adj;
}

uint WeightedGraphAM::order() const{
    return num_vertices;
}

uint WeightedGraphAM::size() const{
    return num_edges;
}

void Print_Adjacency_Matrix(const WeightedGraphAM& g){
    std::vector<std::vector<Weight>> matrix = g.get_adj_matrix();  
    std::cout << "num_vertices: " << g.order() << std::endl;
    std::cout << "num_edges: " << g.size() << std::endl;

    for(uint i=0; i < g.order(); i++){
        for(uint j=0; j < g.order(); j++){
            std::cout << matrix[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

int main(){

    uint n=0, m=0, u=0, v=0;
    Weight w=0; 
    std::cin >> n;
    std::cin >> m;
    WeightedGraphAM graph(n);
    for(uint i=0; i < m; i++){
        std::cin >> u;
        std::cin >> v;
        std::cin >> w;
        if (graph.get_weigth(u, v) == std::numeric_limits<Weight>::infinity()) graph.add_edge(u, v, w);
    }
    Print_Adjacency_Matrix(graph);

    return 0;
}