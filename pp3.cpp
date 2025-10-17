#include <iostream>
#include <cmath>
#include <vector>
#include <list>
#include <utility>
#include <limits>

constexpr int INF = std::numeric_limits<int>::max();
constexpr Vertex NIL = std::numeric_limits<Vertex>::max();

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

    WeightedGraphAL(): num_vertices(0), num_edges(0) {}
    WeightedGraphAL(uint);
    ~WeightedGraphAL();
    void add_edge(const Vertex&, const Vertex&, const Weight&);
    void remove_edge(const Vertex&, const Vertex&, const Weight&);
    std::list<VertexWeightPair> get_adj(const Vertex&) const;
    uint order() const;
    uint size() const;
    void Print_Adjacency_List(const WeightedGraphAL&);
    std::list<VertexWeightPair> get_adj_list() {return *adj;};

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

template <typename T>
class Queue{
private:
    std::list<T> *qlist;
    int num_itens;

public:

    Queue(): num_itens(0){ qlist = new list<T>() };
    ~Queue();
    void enqueue(T);
    void dequeue();
    T front();
    int size();
    bool empty();

};

template <typename T>
Queue<T>::~Queue(){
    delete[] qlist;
    qlist = nullptr;
}

template <typename T>
void Queue<T>::enqueue(T item){
    qlist->push_back(item);
    num_itens++;

}

template <typename T>
void Queue<T>::dequeue(){
    qlist->pop_front();
    num_itens--;
}

template<typename T>
T Queue<T>::front(){
    return qlist->front();
}

template<typename T>
bool Queue<T>::empty(){
    if(num_itens == 0) return true;
    return false;
}

enum class Color{ WHITE, GRAY, BLACK };

class BFS{
private:
    WeightedGraphAL graph;
    std::vector<int> distance;
    std::vector<Color> color;
    std::vector<VertexWeightPair> parent;
    std::vector<VertexWeightPair> order;

public:
    BFS(WeightedGraphAL& g): graph(g), distance(g.order(), INF), color(g.order(), Color::WHITE), parent(g.order(), NIL) {}
    void runBFS(const VertexWeightPair&);
    int getDistance(const VertexWeightPair&);

};

void BFS::runBFS(const VertexWeightPair& s){
    for(size_t i=0; i < distance.size(); i++){
        distance[i] = INF;
        color[i] = Color::WHITE;
        parent[i] = NIL;
    }
    order.clear();
    color[s.first] = Color::GRAY;
    distance[s.first] = 0;
    parent[s.first] = NIL;

    Queue<VertexWeightPair> q;
    q.enqueue(s);

    while(!q.empty()){
        VertexWeightPair u = q.front();
        q.dequeue();
        for (VertexWeightPair v: graph.get_adj(u.first)){
            if (color[v.first] == Color::WHITE){
                color[v.first] = Color::GRAY;
                distance[v.first] = distance[u.first] + 1;
                parent[v.first] = u;
                order.push_back(v);
                q.enqueue(v);
            }
        }
        color[u.first] = Color::BLACK;
    }
}

int BFS::getDistance(const VertexWeightPair& v){
    return distance[v.first];
}

class Min_Heap_PQ{
private:
    std::vector<VertexWeightPair> A;
    uint num_items;

public:
    
    Min_Heap_PQ(){}
    Min_Heap_PQ(std::vector<VertexWeightPair> a){
        A = a;
        build_min_heap();
    }
    uint parent(uint i);
    uint left(uint i);
    uint right(uint i);
    void min_heapfy(uint i);
    void build_min_heap();
    VertexWeightPair minimum();
    VertexWeightPair extract_min();
    void decrease_key(uint i, VertexWeightPair);
    void insert(VertexWeightPair x);

};

uint Min_Heap_PQ::parent(uint i){
    return (i-1)/2;
}

uint Min_Heap_PQ::left(uint i){
    return 2*i+1;
}

uint Min_Heap_PQ::right(uint i){
    return (2*i)+2;
}

void Min_Heap_PQ::min_heapfy(uint i){
    uint l = left(i);
    uint r = right(i);
    uint smallest;

    if (l <= num_items && A[l].second < A[i].second) smallest = l;
    else smallest = i;
    if (r <= num_items && A[r].second < A[smallest].second) smallest = r;
    if (smallest != i){
        VertexWeightPair temp = A[i];
        A[i] = A[smallest];
        A[smallest] = temp;
        min_heapfy(smallest);
    }
}

void Min_Heap_PQ::build_min_heap(){
    num_items = A.size();
    for (int i=(A.size()/2)-1; i >= 0; i--){
        min_heapfy(i);
    }
}

VertexWeightPair Min_Heap_PQ::minimum(){
    return A[0];
}

VertexWeightPair Min_Heap_PQ::extract_min(){
    if (num_items < 1) throw std::underflow_error("Heap underflow");
    VertexWeightPair min = A[0];
    A[0] = A[num_items-1];
    num_items--;
    A.pop_back();
    min_heapfy(0);
    return min;
}

void Min_Heap_PQ::decrease_key(uint i, VertexWeightPair x){
    if (x.second > A[i].second) throw std::invalid_argument("Nova Chave tem peso maior que o atual");
    A[i] = x;
    while (i > 0 && A[parent(i)].second > A[i].second){
        VertexWeightPair temp = A[i];
        A[i] = A[parent(i)];
        A[parent(i)] = temp;
        i = parent(i);
    }
}

void Min_Heap_PQ::insert(VertexWeightPair x){
    num_items++;
    A.push_back({x.first, INF});
    decrease_key(num_items-1, x);
}

class Dijkstra{
private:
    WeightedGraphAL graph;
    VertexWeightPair source;
    Min_Heap_PQ queue;
    std::vector<VertexWeightPair> visited;
    std::vector<int> distance;
    std::vector<int> parent;

public:

    Dijkstra(){}
    Dijkstra(WeightedGraphAL g, VertexWeightPair s): graph(g), source(s), distance(g.order(), INF), parent(g.order(), NIL){ distance[source.first] = 0;}
    void insert(VertexWeightPair& u){ queue.insert(u); }
    void relax(VertexWeightPair& u, VertexWeightPair& v, Weight w);
    void runDijkstra(Weight& w, VertexWeightPair& s);

};

void Dijkstra::relax(VertexWeightPair& u, VertexWeightPair& v, Weight w){
    if (distance[v.first] > (distance[u.first]+w)){
        distance[v.first] = distance[u.first]+w;
        parent[v.first] = u.first;
    }
}

void Dijkstra::runDijkstra(Weight& w, VertexWeightPair& s){
    for (int i=0; i < graph.size(); i++){
        queue.insert({i, (graph.get_adj(i)).second})
    }
}

int main(){

}