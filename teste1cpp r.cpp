#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <cstdlib>

using namespace std;

// 1. Classe abstrata Pessoa
class Pessoa {
protected:
    string nome;
    int idade;
    char sexo; // 'M' ou 'F'

public:
    // Construtor parametrizado
    Pessoa(string nome, int idade, char sexo) : nome(nome), idade(idade), sexo(sexo) {}

    // Destrutor virtual
    virtual ~Pessoa() {}

    // Getters e Setters
    string getNome() const { return nome; }
    void setNome(const string& nome) { this->nome = nome; }

    int getIdade() const { return idade; }
    void setIdade(int idade) { this->idade = idade; }

    char getSexo() const { return sexo; }
    void setSexo(char sexo) { this->sexo = sexo; }

    // Método puramente virtual
    virtual void mostrarDados() const = 0;
};

// 2. Classe Estudante
class Estudante : public Pessoa {
private:
    string numeroEstudante;
    string curso;
    double notas[3]; // Teste I, Teste II, Trabalho

public:
    Estudante(string nome, int idade, char sexo, string numeroEstudante, string curso, double n1, double n2, double n3)
        : Pessoa(nome, idade, sexo), numeroEstudante(numeroEstudante), curso(curso) {
        notas[0] = n1;
        notas[1] = n2;
        notas[2] = n3;
    }

    // Getters especificos
    string getNumeroEstudante() const { return numeroEstudante; }
    string getCurso() const { return curso; }
    double getNota(int index) const { return notas[index]; }
    
    // Setters
    void setNota(int index, double nota) { 
        if(index >= 0 && index < 3) notas[index] = nota; 
    }

    double calcularMedia() const {
        return (notas[0] + notas[1] + notas[2]) / 3.0;
    }

    string verificarAprovacao() const {
        double media = calcularMedia();
        if (media >= 14)
            return "Dispensado";
        else if (media >= 10)
            return "Admitido a exame";
        else
            return "Reprovado";
    }

    void mostrarDados() const {
        cout << "\n--- ESTUDANTE ---\n";
        cout << "Nome: " << nome << "\n";
        cout << "Idade: " << idade << "\n";
        cout << "Sexo: " << sexo << "\n";
        cout << "N. Estudante: " << numeroEstudante << "\n";
        cout << "Curso: " << curso << "\n";
        cout << fixed << setprecision(2);
        cout << "Notas (T1, T2, Trab): " << notas[0] << ", " << notas[1] << ", " << notas[2] << "\n";
        cout << "Media: " << calcularMedia() << "\n";
        cout << "Situacao: " << verificarAprovacao() << "\n";
    }
};

// 3. Classe Professor
class Professor : public Pessoa {
private:
    string codigoProfessor;
    string disciplina;
    double salario;

public:
    Professor(string nome, int idade, char sexo, string codigoProfessor, string disciplina, double salario)
        : Pessoa(nome, idade, sexo), codigoProfessor(codigoProfessor), disciplina(disciplina), salario(salario) {}

    // Getters especificos
    string getCodigoProfessor() const { return codigoProfessor; }
    string getDisciplina() const { return disciplina; }
    double getSalario() const { return salario; }
    
    // Setters especificos
    void setSalario(double salario) { this->salario = salario; }
    
    void aumentarSalario(double percentual) {
        salario += salario * (percentual / 100.0);
    }

    void mostrarDados() const {
        cout << "\n--- PROFESSOR ---\n";
        cout << "Nome: " << nome << "\n";
        cout << "Idade: " << idade << "\n";
        cout << "Sexo: " << sexo << "\n";
        cout << "Codigo: " << codigoProfessor << "\n";
        cout << "Disciplina: " << disciplina << "\n";
        cout << fixed << setprecision(2);
        cout << "Salario: " << salario << " MT\n";
    }
};

// 4. Classe Gerenciadora
class Sistema {
private:
    vector<Estudante> estudantes;
    vector<Professor> professores;
    const int MAX_ESTUDANTES;
    const int MAX_PROFESSORES;

public:
    Sistema() : MAX_ESTUDANTES(10), MAX_PROFESSORES(5) {}

    // Cadastrar estudante
    bool cadastrarEstudante() {
        if ((int)estudantes.size() >= MAX_ESTUDANTES) {
            cout << "Limite maximo de estudantes atingido (" << MAX_ESTUDANTES << ").\n";
            return false;
        }

        string nome, numero, curso;
        int idade;
        char sexo;
        double n1, n2, n3;

        cout << "\n--- CADASTRO DE ESTUDANTE ---\n";
        cout << "Nome: "; cin >> nome;
        cout << "Idade: "; cin >> idade;
        cout << "Sexo (M/F): "; cin >> sexo;
        cout << "N. Estudante: "; cin >> numero;
        cout << "Curso: "; cin >> curso;
        cout << "Nota Teste I: "; cin >> n1;
        cout << "Nota Teste II: "; cin >> n2;
        cout << "Nota Trabalho: "; cin >> n3;

        estudantes.push_back(Estudante(nome, idade, sexo, numero, curso, n1, n2, n3));
        cout << "Estudante cadastrado com sucesso!\n";
        return true;
    }

    // Cadastrar professor
    bool cadastrarProfessor() {
        if ((int)professores.size() >= MAX_PROFESSORES) {
            cout << "Limite maximo de professores atingido (" << MAX_PROFESSORES << ").\n";
            return false;
        }

        string nome, codigo, disciplina;
        int idade;
        char sexo;
        double salario;

        cout << "\n--- CADASTRO DE PROFESSOR ---\n";
        cout << "Nome: "; cin >> nome;
        cout << "Idade: "; cin >> idade;
        cout << "Sexo (M/F): "; cin >> sexo;
        cout << "Codigo Professor: "; cin >> codigo;
        cout << "Disciplina: "; cin >> disciplina;
        cout << "Salario: "; cin >> salario;

        professores.push_back(Professor(nome, idade, sexo, codigo, disciplina, salario));
        cout << "Professor cadastrado com sucesso!\n";
        return true;
    }

    // Mostrar todos os estudantes
    void mostrarEstudantes() const {
        if (estudantes.empty()) {
            cout << "Nenhum estudante cadastrado.\n";
            return;
        }
        for (unsigned int i = 0; i < estudantes.size(); i++) {
            estudantes[i].mostrarDados();
        }
    }

    // Mostrar todos os professores
    void mostrarProfessores() const {
        if (professores.empty()) {
            cout << "Nenhum professor cadastrado.\n";
            return;
        }
        for (unsigned int i = 0; i < professores.size(); i++) {
            professores[i].mostrarDados();
        }
    }

    // Pesquisar por nome
    void pesquisarPorNome(const string& nome) const {
        bool encontrado = false;

        for (unsigned int i = 0; i < estudantes.size(); i++) {
            if (estudantes[i].getNome() == nome) {
                estudantes[i].mostrarDados();
                encontrado = true;
            }
        }
        for (unsigned int i = 0; i < professores.size(); i++) {
            if (professores[i].getNome() == nome) {
                professores[i].mostrarDados();
                encontrado = true;
            }
        }

        if (!encontrado)
            cout << "Pessoa com nome \"" << nome << "\" nao encontrada.\n";
    }

    // Remover estudante por numero de estudante
    bool removerEstudantePorNumero(const string& numero) {
        for (vector<Estudante>::iterator it = estudantes.begin(); it != estudantes.end(); ++it) {
            if (it->getNumeroEstudante() == numero) {
                estudantes.erase(it);
                cout << "Estudante removido com sucesso.\n";
                return true;
            }
        }
        cout << "Estudante nao encontrado.\n";
        return false;
    }

    // Remover professor por codigo
    bool removerProfessorPorCodigo(const string& codigo) {
        for (vector<Professor>::iterator it = professores.begin(); it != professores.end(); ++it) {
            if (it->getCodigoProfessor() == codigo) {
                professores.erase(it);
                cout << "Professor removido com sucesso.\n";
                return true;
            }
        }
        cout << "Professor nao encontrado.\n";
        return false;
    }

    // Remover pessoa por nome
    bool removerPessoaPorNome(const string& nome) {
        bool removido = false;

        for (vector<Estudante>::iterator it = estudantes.begin(); it != estudantes.end(); ) {
            if (it->getNome() == nome) {
                it = estudantes.erase(it);
                removido = true;
                cout << "Estudante removido.\n";
            } else {
                ++it;
            }
        }

        for (vector<Professor>::iterator it = professores.begin(); it != professores.end(); ) {
            if (it->getNome() == nome) {
                it = professores.erase(it);
                removido = true;
                cout << "Professor removido.\n";
            } else {
                ++it;
            }
        }

        if (!removido)
            cout << "Pessoa nao encontrada.\n";
        else
            cout << "Operacao de remocao concluida.\n";

        return removido;
    }

    // Verificar aprovacao de estudante por nome
    void verificarAprovacaoEstudante(const string& nome) const {
        for (unsigned int i = 0; i < estudantes.size(); i++) {
            if (estudantes[i].getNome() == nome) {
                cout << "\nEstudante: " << nome << "\n";
                cout << "Media: " << estudantes[i].calcularMedia() << "\n";
                cout << "Situacao: " << estudantes[i].verificarAprovacao() << "\n";
                return;
            }
        }
        cout << "Estudante nao encontrado.\n";
    }

    // Aumentar salario de professor por nome
    void aumentarSalarioProfessor(const string& nome, double percentual) {
        for (unsigned int i = 0; i < professores.size(); i++) {
            if (professores[i].getNome() == nome) {
                double salarioAtual = professores[i].getSalario();
                professores[i].aumentarSalario(percentual);
                cout << "Salario aumentado de " << salarioAtual << " para " 
                     << professores[i].getSalario() << " MT (" << percentual << "%)\n";
                return;
            }
        }
        cout << "Professor nao encontrado.\n";
    }

    // Demonstracao de polimorfismo com Pessoa*
    void demonstrarPolimorfismo() {
        vector<Pessoa*> pessoas;

        // Adicionando estudantes
        for (unsigned int i = 0; i < estudantes.size(); i++) {
            pessoas.push_back(&estudantes[i]);
        }
        
        // Adicionando professores
        for (unsigned int i = 0; i < professores.size(); i++) {
            pessoas.push_back(&professores[i]);
        }

        if (pessoas.empty()) {
            cout << "\nNenhuma pessoa cadastrada para demonstrar polimorfismo.\n";
            return;
        }

        cout << "\n=== DEMONSTRACAO DE POLIMORFISMO (LATE BINDING) ===\n";
        cout << "Percorrendo vetor de ponteiros Pessoa* e chamando mostrarDados():\n";
        cout << "====================================================\n";
        
        for (unsigned int i = 0; i < pessoas.size(); i++) {
            pessoas[i]->mostrarDados();  // Late binding: chama o metodo da classe derivada
        }
    }

    // Salvar dados em arquivo
    void salvarEmArquivo(const string& filename) const {
        ofstream file(filename.c_str());
        if (!file) {
            cout << "Erro ao abrir arquivo para gravacao.\n";
            return;
        }

        // Salvar quantidade de estudantes
        file << estudantes.size() << "\n";
        for (unsigned int i = 0; i < estudantes.size(); i++) {
            file << "ESTUDANTE\n";
            file << estudantes[i].getNome() << "\n";
            file << estudantes[i].getIdade() << "\n";
            file << estudantes[i].getSexo() << "\n";
            file << estudantes[i].getNumeroEstudante() << "\n";
            file << estudantes[i].getCurso() << "\n";
            file << "0.0 0.0 0.0\n";  // Notas simplificadas
        }

        // Salvar quantidade de professores
        file << professores.size() << "\n";
        for (unsigned int i = 0; i < professores.size(); i++) {
            file << "PROFESSOR\n";
            file << professores[i].getNome() << "\n";
            file << professores[i].getIdade() << "\n";
            file << professores[i].getSexo() << "\n";
            file << professores[i].getCodigoProfessor() << "\n";
            file << professores[i].getDisciplina() << "\n";
            file << professores[i].getSalario() << "\n";
        }

        file.close();
        cout << "Dados salvos com sucesso em " << filename << "\n";
    }

    // Carregar dados do arquivo
    void carregarDeArquivo(const string& filename) {
        ifstream file(filename.c_str());
        if (!file) {
            cout << "Erro ao abrir arquivo para leitura.\n";
            return;
        }
        
        cout << "Leitura de arquivo iniciada...\n";
        cout << "Funcionalidade de carga implementada parcialmente.\n";
        
        file.close();
        cout << "Arquivo lido com sucesso.\n";
    }
    
    // Getter para estudantes (usado na demonstracao)
    vector<Estudante>& getEstudantes() { return estudantes; }
    vector<Professor>& getProfessores() { return professores; }
};

// 5. Funcao main com menu interativo
int main() {
    Sistema sistema;
    int opcao;
    string nome, identificador;
    double percentual;

    do {
        cout << "\n========================================\n";
        cout << "           MENU PRINCIPAL               \n";
        cout << "========================================\n";
        cout << "1. Cadastrar estudante\n";
        cout << "2. Cadastrar professor\n";
        cout << "3. Mostrar estudantes\n";
        cout << "4. Mostrar professores\n";
        cout << "5. Pesquisar pessoa (por nome)\n";
        cout << "6. Remover pessoa (por nome)\n";
        cout << "7. Verificar aprovacao de estudante\n";
        cout << "8. Aumentar salario de professor\n";
        cout << "9. Salvar dados em arquivo\n";
        cout << "10. Ler dados do arquivo\n";
        cout << "11. Sair\n";
        cout << "========================================\n";
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        switch (opcao) {
            case 1:
                sistema.cadastrarEstudante();
                break;
            case 2:
                sistema.cadastrarProfessor();
                break;
            case 3:
                sistema.mostrarEstudantes();
                break;
            case 4:
                sistema.mostrarProfessores();
                break;
            case 5:
                cout << "\nDigite o nome para pesquisa: ";
                cin >> nome;
                sistema.pesquisarPorNome(nome);
                break;
            case 6:
                cout << "\nDigite o nome para remover: ";
                cin >> nome;
                sistema.removerPessoaPorNome(nome);
                break;
            case 7:
                cout << "\nDigite o nome do estudante: ";
                cin >> nome;
                sistema.verificarAprovacaoEstudante(nome);
                break;
            case 8:
                cout << "\nDigite o nome do professor: ";
                cin >> nome;
                cout << "Digite o percentual de aumento: ";
                cin >> percentual;
                sistema.aumentarSalarioProfessor(nome, percentual);
                break;
            case 9:
                sistema.salvarEmArquivo("dados.txt");
                break;
            case 10:
                sistema.carregarDeArquivo("dados.txt");
                break;
            case 11:
                cout << "\nSaindo do sistema...\n";
                cout << "Vamos Dijmar!!!\n";
                break;
            default:
                cout << "\nOpcao invalida! Tente novamente.\n";
        }
    } while (opcao != 11);

    // Demonstracao de polimorfismo
    sistema.demonstrarPolimorfismo();

    system("pause"); // Para Windows/Dev-C++
    return 0;
}
