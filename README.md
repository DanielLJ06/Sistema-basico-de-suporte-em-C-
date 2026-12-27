# 🖥️ Sistema de Gerenciamento de Equipamentos de Suporte (C++)

![C++](https://shields.io)
![Status](https://shields.io)
![Interface](https://shields.io)

Aplicação de linha de comando (CLI) desenvolvida em **C++** para simular o controle de inventário, diagnóstico e rastreabilidade de equipamentos em um ambiente de suporte técnico de TI.

O projeto foi construído com foco em **integridade de dados**, **prevenção de falhas de entrada** e **persistência em arquivo**, simulando cenários reais de atendimento e consulta de ativos.

---

## 📋 Funcionalidades

* **Cadastro de Equipamentos:** Registro completo contendo nome da máquina, setor alocado e status operacional (`Em Uso`, `Em Manutenção` ou `Disponível`).
* **Geração de IDs Únicos:** Atribuição automática de códigos numéricos de 4 dígitos (`1000` a `9999`), verificando registros anteriores para impedir colisões.
* **Histórico Formatado:** Leitura e tratamento (*parsing*) dos registros salvos para exibição limpa e estruturada no terminal.
* **Busca Direta por Código:** Consulta otimizada de um ativo específico pelo seu identificador único, encerrando a leitura assim que o registro é localizado.
* **Persistência Automática:** Armazenamento contínuo em arquivo local (`historico.txt`) sem sobrescrever dados anteriores.

---

## 🛠️ Arquitetura e Conceitos Aplicados

Este projeto aplica recursos fundamentais da biblioteca padrão do C++ (STL) e boas práticas de engenharia de software:

| Recurso / Biblioteca | Aplicação no Projeto |
| :--- | :--- |
| **`<fstream>`** (`ifstream` / `ofstream`) | Persistência de dados em modo *append* (`ios::app`) e leitura sequencial de registros delimitados por pipe (`\|`). |
| **`<set>`** (`std::set`) | Carregamento dos IDs existentes na inicialização do sistema, garantindo busca rápida e unicidade antes de gerar novos códigos. |
| **`enum class`** | Tipagem forte e segura para representar os estados do equipamento (`EmUso`, `EmManutencao`, `Disponivel`), evitando números mágicos. |
| **`<sstream>`** (`std::istringstream`) | Tokenização e fatiamento de strings linha a linha com `std::getline` e conversão segura de tipos com `std::stoi`. |
| **`<limits>`** (`std::numeric_limits`) | Blindagem do buffer de entrada (`cin.clear()` e `cin.ignore()`) para evitar loops infinitos ou falhas caso o usuário digite caracteres inválidos. |

---

## 📁 Estrutura de Arquivos

```text
sistema-suporte-cpp/
├── main.cpp          # Código-fonte principal da aplicação
├── historico.txt     # Base de dados local gerada automaticamente
└── README.md         # Documentação do projeto
```

### Formato de Armazenamento (`historico.txt`)
Os registros são persistidos no formato delimitado por `|`, facilitando a leitura estruturada e a portabilidade dos dados:
```text
4821|Notebook Dell Latitude|TI|0
1934|Monitor Samsung 24|Financeiro|2
7502|Impressora HP LaserJet|RH|1
```
*(Legenda de status salvo: `0` = Em Uso | `1` = Em Manutenção | `2` = Disponível)*

---

## 🚀 Como Compilar e Executar

### Pré-requisitos
* Compilador C++ com suporte a **C++11 ou superior** (`g++`, `clang++` ou `MSVC`).

### Passo a passo

1. **Clone o repositório:**
   ```bash
   git clone https://github.com
   cd sistema-suporte-cpp
   ```

2. **Compile o projeto:**
   ```bash
   g++ -std=c++11 main.cpp -o suporte
   ```

3. **Execute a aplicação:**
   * **Linux / macOS:**
     ```bash
     ./suporte
     ```
   * **Windows (CMD / PowerShell):**
     ```cmd
     suporte.exe
     ```

---

## 💻 Demonstração no Terminal

```text
Seja bem vindo ao Suporte
1 - Registrar equipamento
2 - Ler Historico
3 - Buscar equipamento por codigo
0 - Encerrar
Escolha uma opcao: 2

--- Historico de Equipamentos ---
Codigo: 4821 | Nome: Notebook Dell Latitude | Setor: TI | Estado: Em Uso
Codigo: 1934 | Nome: Monitor Samsung 24 | Setor: Financeiro | Estado: Disponivel
---------------------------------

Seja bem vindo ao Suporte
1 - Registrar equipamento
2 - Ler Historico
3 - Buscar equipamento por codigo
0 - Encerrar
Escolha uma opcao: 3

Digite o codigo do equipamento (4 digitos): 4821

--- Equipamento Encontrado ---
Codigo: 4821
Nome: Notebook Dell Latitude
Setor: TI
Estado: Em Uso
------------------------------
```

---

## 🔮 Próximos Passos (Melhorias Futuras)

* [ ] Adicionar opção para atualizar o status de um equipamento já cadastrado (ex: mover de *Em Manutenção* para *Disponível*).
* [ ] Implementar registro de data e hora (*timestamp*) nas movimentações para auditoria de suporte.
* [ ] Refatorar as estruturas para Orientação a Objetos utilizando classes (`Equipamento` e `SistemaSuporte`).

---

## 👤 Autor

Desenvolvido por **[Seu Nome]** — Estudante de Computação focado em desenvolvimento de software, resolução de problemas e infraestrutura.

* **GitHub:** [https://github.com](https://github.com)
* **LinkedIn:** [https://linkedin.com](https://linkedin.com)
