#include <iostream>
#include <vector>
#include <list>

using uint = unsigned int;
using Vertex = unsigned int ;
using Weight = unsigned int;

class GraphAM{
private:
    uint num_vertices;
    uint num_edges;
    std::vector<std::vector<Weight>> adj;
public:

    GraphAM(): num_vertices(0), num_edges(0) {}
    GraphAM(uint num): num_vertices(num), num_edges(0), adj(num_vertices, std::vector<Weight>(num_vertices, 0)) {}
    ~GraphAM(){
        //Destruicao automatica de adj porque ele eh um vector e vectors fazem isso, se auto eliminam
    };
    void add_edge(const Vertex&, const Vertex&);
    void remove_edge(const Vertex&, const Vertex&);
    std::list<Vertex> get_adj(const Vertex&) const;
    std::vector<std::vector<Weight>> get_adj_matrix() const;
    void Print_Adjacency_Matrix(const GraphAM&);
    uint order() const;
    uint size() const;

};

void GraphAM::add_edge(const Vertex &u, const Vertex &v){
    try{
        if (u < 0 || v < 0 || u == v || u > num_vertices || v > num_vertices) throw std::invalid_argument("Vertice(s) invalido(s)");
    } catch (const std::invalid_argument& e){
        std::cout << "Erro: " << e.what() << std::endl;
    }
    adj[u][v] = 1;
    adj[v][u] = 1;
    num_edges++;
}

void GraphAM::remove_edge(const Vertex &u, const Vertex &v){
    try{
        if (u < 0 || u > num_vertices || v < 0 || v > num_vertices || u == v) throw std::invalid_argument("Vertice invalido");
    } catch (const std::invalid_argument& e){
        std::cout << "Erro: " << e.what() << std::endl;
    }
    adj[u][v] = 0;
    adj[v][u] = 0;
    num_edges--;
}

std::list<Vertex> GraphAM::get_adj(const Vertex &u) const{
    try{
        if (u > num_vertices) throw std::invalid_argument("Vertice invalido");
    } catch (const std::invalid_argument& e){
        std::cout << "Erro: " << e.what() << std::endl;
    }
    std::list<Vertex> list;
    for(uint i=0; i < num_vertices; i++){
        if (adj[u][i] == 1) list.push_back(i);
    }
    return list;
}

std::vector<std::vector<Weight>> GraphAM::get_adj_matrix() const{
    return adj;
}

uint GraphAM::order() const{
    return num_vertices;
}

uint GraphAM::size() const{
    return num_edges;
}

void GraphAM::Print_Adjacency_Matrix(const GraphAM &g){
    std::vector<std::vector<Weight>> matriz = g.get_adj_matrix();
    std::cout << "num_vertices: " << g.order() << std::endl;
    std::cout << "num_edges: " << g.size() << std::endl;
    for(uint i=0; i < g.order(); i++){
        for(uint j=0; j < g.order(); j++){
            std::cout << g.get_adj_matrix()[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

int main(){

    uint n=0, m=0, u=0, v=0;

    std::cin >> n;
    std::cin >> m;
    GraphAM graph(n);
    for(uint i=0; i < m; i++){
        std::cin >> u;
        std::cin >> v;
        graph.add_edge(u, v);
    }
    graph.Print_Adjacency_Matrix(graph);

}