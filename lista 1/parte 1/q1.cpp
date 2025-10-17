#include <iostream>
#include <vector>
using namespace std;

int main(){

    vector<string> brinquedos;
    string entrada;
    while (entrada != "fim"){
        cout << "Digite o nome do brinquedo (fim para finalizar)" << endl;
        getline(cin, entrada);
        brinquedos.push_back(entrada);
    }
    cout << "\nNomes dos brinquedos" << endl;
    for(int i=0; i < (brinquedos.size()-1); i++){
        cout << i+1 << ". " << brinquedos[i] << endl;
    }

    return 0;
}