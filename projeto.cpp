#include <iostream>
#include <string>
#include <set>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <limits>
#include <sstream>

using namespace std;

enum class Estado {
    EmUso,
    EmManutencao,
    Disponivel
};

struct Equipamento {
    int codigo;
    string nome;
    string setor;
    Estado estado;
};

string estadoParaTexto(int estadoInt) {
    switch (static_cast<Estado>(estadoInt)) {
        case Estado::EmUso:
            return "Em Uso";
        case Estado::EmManutencao:
            return "Em Manutencao";
        case Estado::Disponivel:
            return "Disponivel";
        default:
            return "Desconhecido";
    }
}

bool geradorDeCodigo(Equipamento& equipamento, set<int>& codigosUsados) {

    if (codigosUsados.size() >= 9000) {
        cout << "Todos os codigos foram utilizados!\n";
        return false;
    }

    int novoCodigo;

    do {
        novoCodigo = (rand() % 9000) + 1000;
    } while (codigosUsados.count(novoCodigo));

    codigosUsados.insert(novoCodigo);
    equipamento.codigo = novoCodigo;

    return true;
}

void SalvarDados(const Equipamento& eq) {

    ofstream arquivo("historico.txt", ios::app);

    if (arquivo.is_open()) {

        arquivo << eq.codigo << "|"
                << eq.nome << "|"
                << eq.setor << "|"
                << static_cast<int>(eq.estado) << "\n";

        arquivo.close();

    } else {
        cout << "Erro ao abrir o arquivo!\n";
    }
}

void lerHistorico() {

    ifstream arquivo("historico.txt");

    if (!arquivo.is_open()) {
        cout << "Nao ha nenhum registro!\n";
        return;
    }

    string linha;
    bool encontrouRegistro = false;

    cout << "\n--- Historico de Equipamentos ---\n";

    while (getline(arquivo, linha)) {
        if (linha.empty()) continue;

        istringstream leitura(linha);
        string codigoStr, nome, setor, estadoStr;

        if (getline(leitura, codigoStr, '|') &&
            getline(leitura, nome, '|') &&
            getline(leitura, setor, '|') &&
            getline(leitura, estadoStr)) {

            int estadoInt = stoi(estadoStr);

            cout << "Codigo: " << codigoStr
                 << " | Nome: " << nome
                 << " | Setor: " << setor
                 << " | Estado: " << estadoParaTexto(estadoInt) << "\n";

            encontrouRegistro = true;
        }
    }

    if (!encontrouRegistro) {
        cout << "Nenhum registro encontrado.\n";
    }

    cout << "---------------------------------\n";

    arquivo.close();
}

void buscarPorCodigo() {
    int codigoBuscado;
    cout << "\nDigite o codigo do equipamento (4 digitos): ";

    if (!(cin >> codigoBuscado)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Codigo invalido! Digite apenas numeros.\n";
        return;
    }

    ifstream arquivo("historico.txt");

    if (!arquivo.is_open()) {
        cout << "Nao ha nenhum registro no sistema!\n";
        return;
    }

    string linha;
    bool encontrado = false;

    while (getline(arquivo, linha)) {
        if (linha.empty()) continue;

        istringstream leitura(linha);
        string codigoStr, nome, setor, estadoStr;

        if (getline(leitura, codigoStr, '|') &&
            getline(leitura, nome, '|') &&
            getline(leitura, setor, '|') &&
            getline(leitura, estadoStr)) {

            if (stoi(codigoStr) == codigoBuscado) {
                int estadoInt = stoi(estadoStr);

                cout << "\n--- Equipamento Encontrado ---\n";
                cout << "Codigo: " << codigoStr << "\n";
                cout << "Nome: " << nome << "\n";
                cout << "Setor: " << setor << "\n";
                cout << "Estado: " << estadoParaTexto(estadoInt) << "\n";
                cout << "------------------------------\n";

                encontrado = true;
                break;
            }
        }
    }

    if (!encontrado) {
        cout << "\nNenhum equipamento encontrado com o codigo " << codigoBuscado << ".\n";
    }

    arquivo.close();
}

void carregarCodigos(set<int>& codigosUsados) {

    ifstream arquivo("historico.txt");

    string linha;

    while (getline(arquivo, linha)) {

        istringstream leitura(linha);

        int codigo;
        char separador;

        if (leitura >> codigo >> separador && separador == '|') {
            codigosUsados.insert(codigo);
        }
    }

    arquivo.close();
}

void RegistroDeMaquina(Equipamento& equipamento, set<int>& codigosUsados) {

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\nInsira os dados do cadastro\n";

    cout << "Nome: ";
    getline(cin, equipamento.nome);

    cout << "Setor: ";
    getline(cin, equipamento.setor);

    int opcaoDeEstado;

    do {
        cout << "Estado (1 - Em uso, 2 - Em manutencao, 3 - Disponivel): ";

        if (!(cin >> opcaoDeEstado)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            opcaoDeEstado = 0;
        }

        if (opcaoDeEstado < 1 || opcaoDeEstado > 3) {
            cout << "Opcao invalida! Tente novamente.\n";
        }

    } while (opcaoDeEstado < 1 || opcaoDeEstado > 3);

    switch (opcaoDeEstado) {

        case 1:
            equipamento.estado = Estado::EmUso;
            break;

        case 2:
            equipamento.estado = Estado::EmManutencao;
            break;

        case 3:
            equipamento.estado = Estado::Disponivel;
            break;
    }

    if (!geradorDeCodigo(equipamento, codigosUsados)) {
        return;
    }

    SalvarDados(equipamento);

    cout << "\nRegistrado com sucesso!\n";
    cout << "Codigo gerado: " << equipamento.codigo << "\n";
}

void suporteMenu(Equipamento& equipamento, set<int>& codigosUsados) {

    int opcao;

    do {

        cout << "\nSeja bem vindo ao Suporte\n";
        cout << "1 - Registrar equipamento\n";
        cout << "2 - Ler Historico\n";
        cout << "3 - Buscar equipamento por codigo\n";
        cout << "0 - Encerrar\n";
        cout << "Escolha uma opcao: ";

        if (!(cin >> opcao)) {

            if (cin.eof()) {
                break;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Entrada invalida!\n";
            continue;
        }

        switch (opcao) {

            case 1:
                RegistroDeMaquina(equipamento, codigosUsados);
                break;

            case 2:
                lerHistorico();
                break;

            case 3:
                buscarPorCodigo();
                break;

            case 0:
                cout << "Encerrando...\n";
                break;

            default:
                cout << "Opcao invalida!\n";
                break;
        }

    } while (opcao != 0);
}

int main() {

    srand(time(0));

    Equipamento eq1;

    set<int> codigosUsados;

    carregarCodigos(codigosUsados);

    suporteMenu(eq1, codigosUsados);

    return 0;
}
