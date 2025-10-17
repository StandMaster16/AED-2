#include <iostream>
#include <list>
#include <vector>
#include <queue>

using Vertex = unsigned int;
using uint = unsigned int;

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


class BFS{
private:
    GraphAL graph;


};