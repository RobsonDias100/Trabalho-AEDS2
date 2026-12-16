#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include <memory>
#include <poppler/cpp/poppler-document.h>
#include <poppler/cpp/poppler-page.h>
#include <algorithm>
#include <cctype>
#include <sstream>
#include <locale>
#include <codecvt>
#include <locale>
#include <codecvt>
#include <cwctype>
#include <cctype>
#include <string>
#include <cctype>
#include <algorithm>
#include <set> // Adicionado para usar std::set
#include <functional>




// Função para normalizar o texto
std::string normalizarTexto(const std::string& texto) {
    std::unordered_map<char, char> mapaAcentos = {
        {'á', 'a'}, {'â', 'a'}, {'à', 'a'}, {'ã', 'a'}, {'ä', 'a'}, {'å', 'a'},
        {'é', 'e'}, {'ê', 'e'}, {'è', 'e'}, {'ë', 'e'},
        {'í', 'i'}, {'î', 'i'}, {'ì', 'i'}, {'ï', 'i'},
        {'ó', 'o'}, {'ô', 'o'}, {'ò', 'o'}, {'õ', 'o'}, {'ö', 'o'},
        {'ú', 'u'}, {'û', 'u'}, {'ù', 'u'}, {'ü', 'u'},
        {'ý', 'y'}, {'ÿ', 'y'},
        {'ñ', 'n'},
        {'ç', 'c'}
    };

    std::string normalizado;
    normalizado.reserve(texto.length());

    for (unsigned char c : texto) {
        if (std::isalpha(c)) {
            normalizado += std::tolower(c);
        }
        else if (mapaAcentos.find(c) != mapaAcentos.end()) {
            normalizado += mapaAcentos[c];
        }
        else {
            // Substituir qualquer caractere não alfabético (incluindo números) por um espaço
            if (!normalizado.empty() && normalizado.back() != ' ') {
                normalizado += ' ';
            }
        }
    }

    // Remover quaisquer espaços finais
    while (!normalizado.empty() && normalizado.back() == ' ') {
        normalizado.pop_back();
    }

    return normalizado;
}

// Estrutura de um nó da Trie
struct Ocorrencia {
    std::string nomeDocumento;
    int posicao;
    Ocorrencia(const std::string& doc, int pos) : nomeDocumento(doc), posicao(pos) {}
};

struct TrieNode {
    std::string palavra;
    std::list<Ocorrencia> ocorrencias;
    std::vector<TrieNode*> filhos;

    TrieNode() : filhos(27, nullptr) {}
};

// Classe Trie Compacta
class CompactTrie {
public:
    CompactTrie() {
        raiz = new TrieNode();
    }

    void inserir(const std::string& palavra, const std::string& nomeDoc, int posicao) {
        TrieNode* no = raiz;
        for (char c : palavra) {
            int indice = c - 'a';
            if (!no->filhos[indice]) {
                no->filhos[indice] = new TrieNode();
            }
            no = no->filhos[indice];
        }
        no->palavra = palavra;
        no->ocorrencias.push_back(Ocorrencia(nomeDoc, posicao));
    }

    TrieNode* buscar(const std::string& palavra) {
        TrieNode* no = raiz;
        for (char c : palavra) {
            int indice = c - 'a';
            if (!no->filhos[indice]) {
                return nullptr;
            }
            no = no->filhos[indice];
        }
        return no->palavra == palavra ? no : nullptr;
    }
    TrieNode* getRaiz() const {
        return raiz;
    }
private:
    TrieNode* raiz;
};

// Função para ler um arquivo PDF
std::string lerPDF(const std::string& nomeArquivo) {
    std::unique_ptr<poppler::document> doc(poppler::document::load_from_file(nomeArquivo));
    if (!doc.get()) {
        std::cerr << "ERRO: Não foi possível carregar o arquivo - " << nomeArquivo << std::endl;
        return "";
    }
    const int numPaginas = doc->pages();
    std::string texto;
    for (int i = 0; i < numPaginas; ++i) {
        std::unique_ptr<poppler::page> pg(doc->create_page(i));
        if (pg.get()) {
            texto += pg->text().to_latin1();
        }
    }
    return texto;
}

void buscarPalavra(CompactTrie& trie, const std::string& palavra) {
    TrieNode* no = trie.buscar(palavra);
    if (no) {
        // Mapa para contar ocorrências por documento
        std::map<std::string, int> contagem;

        // Contar ocorrências
        for (const auto& ocorrencia : no->ocorrencias) {
            contagem[ocorrencia.nomeDocumento]++;
        }

        // Vetor para armazenar os resultados
        std::vector<std::pair<std::string, int>> resultados(contagem.begin(), contagem.end());

        // Ordenar resultados pelo número de ocorrências em ordem decrescente
        std::sort(resultados.begin(), resultados.end(), [](const auto& a, const auto& b) {
            return a.second > b.second;
            });

        // Exibir resultados ordenados
        for (const auto& [doc, ocorrencias] : resultados) {
            std::cout << "Documento: " << doc << ", Ocorrências: " << ocorrencias << std::endl;
        }
    }
    else {
        std::cout << "Palavra não encontrada." << std::endl;
    }
}
void criarArquivoInvertido(const CompactTrie& trie, const std::string& nomeArquivo) {
    std::map<std::string, int> arquivoInvertido;

    // Função para percorrer a Trie e preencher o arquivo invertido
    std::function<void(TrieNode*)> percorrerTrie = [&](TrieNode* no) {
        if (no && !no->palavra.empty()) {
            arquivoInvertido[no->palavra] += no->ocorrencias.size();
        }
        if (no) {
            for (auto filho : no->filhos) {
                if (filho) percorrerTrie(filho);
            }
        }
        };

    percorrerTrie(trie.getRaiz());

    // Escrever o arquivo invertido
    std::ofstream outFile(nomeArquivo);
    if (!outFile.is_open()) {
        std::cerr << "Erro ao abrir o arquivo para escrita: " << nomeArquivo << std::endl;
        return;
    }

    for (const auto& [palavra, contagem] : arquivoInvertido) {
        outFile << palavra << "\t" << contagem << "\n";
    }

    outFile.close();
    std::cout << "Arquivo invertido criado: " << nomeArquivo << std::endl;
}

// Estrutura para armazenar o resultado da busca
struct ResultadoBusca {
    std::string documento;
    int scoreRelevancia;
    bool emOrdem;
    std::vector<int> posicoes;
    int totalOcorrencias; // Adicionando campo para total de ocorrências
};


void buscarFrase(CompactTrie& trie, const std::string& frase) {
    std::istringstream iss(frase);
    std::string palavra;
    std::vector<std::string> palavras;
    while (iss >> palavra) {
        palavras.push_back(palavra);
    }
    if (palavras.empty()) {
        std::cout << "Frase vazia." << std::endl;
        return;
    }

    std::vector<std::map<std::string, std::vector<int>>> ocorrenciasPalavras;

    // Obter ocorrências de todas as palavras
    for (const auto& palavra : palavras) {
        TrieNode* no = trie.buscar(palavra);
        if (!no) {
            std::cout << "Frase não encontrada." << std::endl;
            return;
        }
        
        std::map<std::string, std::vector<int>> ocorrenciasDestaPalavra;
        for (const auto& ocorrencia : no->ocorrencias) {
            ocorrenciasDestaPalavra[ocorrencia.nomeDocumento].push_back(ocorrencia.posicao);
        }
        
        ocorrenciasPalavras.push_back(ocorrenciasDestaPalavra);
    }

    // Encontrar documentos contendo todas as palavras
    std::set<std::string> documentosComuns;
    for (const auto& [doc, _] : ocorrenciasPalavras[0]) {
        bool todasPalavrasPresentes = true;
        for (size_t i = 1; i < ocorrenciasPalavras.size(); ++i) {
            if (ocorrenciasPalavras[i].find(doc) == ocorrenciasPalavras[i].end()) {
                todasPalavrasPresentes = false;
                break;
            }
        }
        if (todasPalavrasPresentes) {
            documentosComuns.insert(doc);
        }
    }

    std::vector<ResultadoBusca> resultados;

    // Calcular relevância para cada documento
    for (const auto& doc : documentosComuns) {
        ResultadoBusca resultado;
        resultado.documento = doc;
        resultado.scoreRelevancia = 0;
        resultado.emOrdem = false;
        resultado.totalOcorrencias = 0;

        // Verificar ocorrências em ordem
        for (int pos : ocorrenciasPalavras[0][doc]) {
            bool emOrdem = true;
            int distancia = 0;
            for (size_t i = 1; i < palavras.size(); ++i) {
                auto it = std::lower_bound(ocorrenciasPalavras[i][doc].begin(), ocorrenciasPalavras[i][doc].end(), pos + i);
                if (it == ocorrenciasPalavras[i][doc].end() || *it > pos + i) {
                    emOrdem = false;
                    break;
                }
                distancia += *it - (pos + i);
            }
            if (emOrdem) {
                resultado.emOrdem = true;
                resultado.posicoes.push_back(pos);
                resultado.scoreRelevancia = std::max(resultado.scoreRelevancia, 1000000 - distancia);
            }
        }

        // Se não encontrado em ordem, calcular relevância baseada nas ocorrências das palavras
        if (!resultado.emOrdem) {
            int totalOcorrencias = 0;
            for (size_t i = 0; i < palavras.size(); ++i) {
                int ocorrenciaPalavra = ocorrenciasPalavras[i][doc].size();
                totalOcorrencias += ocorrenciaPalavra;
                resultado.scoreRelevancia += ocorrenciaPalavra * (palavras.size() - i);
            }
            resultado.totalOcorrencias = totalOcorrencias;
            resultado.scoreRelevancia = totalOcorrencias * 1000 + resultado.scoreRelevancia;
        }
        else {
            resultado.totalOcorrencias = resultado.posicoes.size();
        }

        resultados.push_back(resultado);
    }

    // Ordenar resultados
    std::sort(resultados.begin(), resultados.end(), [](const ResultadoBusca& a, const ResultadoBusca& b) {
        if (a.emOrdem != b.emOrdem) return a.emOrdem > b.emOrdem;
        if (a.scoreRelevancia != b.scoreRelevancia) return a.scoreRelevancia > b.scoreRelevancia;
        return a.totalOcorrencias > b.totalOcorrencias;
    });

    // Exibir resultados
    if (resultados.empty()) {
        std::cout << "Frase não encontrada." << std::endl;
    }
    else {
        for (const auto& resultado : resultados) {
            std::cout << "Documento: " << resultado.documento
                << ", Relevância: " << (resultado.emOrdem ? "Alta" : "Baixa")
                << ", Score: " << resultado.scoreRelevancia
                << ", Ocorrências: " << resultado.totalOcorrencias << std::endl;
        }
    }
}


int main() {
    CompactTrie trie;
    // Processar PDFs e construir a trie como antes
    std::string diretorio;
    std::cout << "Digite o caminho do diretório: ";
    std::cin >> diretorio;
   // diretorio = "C:\\Users\\itall\\source\\repos\\TrabAeds2";

    std::map<std::string, int> contagemAlfabeto;
    int totalArquivos = 0;

    for (const auto& entrada : std::filesystem::directory_iterator(diretorio)) {
        if (entrada.path().extension() == ".pdf") {
            totalArquivos++;
            std::string texto = lerPDF(entrada.path().string());
            std::string textoNormalizado = normalizarTexto(texto);

            std::filesystem::path caminhoArquivoTxt = entrada.path();
            caminhoArquivoTxt.replace_extension(".txt");
            std::ofstream outFile(caminhoArquivoTxt.string());
            outFile << textoNormalizado;
            outFile.close();

            std::istringstream iss(textoNormalizado);
            std::string palavra;
            int posicao = 0;
            while (iss >> palavra) {
                trie.inserir(palavra, caminhoArquivoTxt.filename().string(), posicao++);
            }
            std::cout << entrada.path() << " processado." << std::endl;
        }

    }
    criarArquivoInvertido(trie, "arquivoInvertido.txt");
    std::cout << "Total de arquivos processados: " << totalArquivos << std::endl;
    while (true) {
        std::cout << "1. Busca por palavra\n2. Busca por frase\n3. Sair\nEscolha uma opção: ";
        int opcao;
        std::cin >> opcao;

        if (opcao == 3) break;

        std::cout << "Digite a palavra/frase: ";
        std::string consulta;
        std::cin.ignore();
        std::getline(std::cin, consulta);
        std::string consultaNormalizada = normalizarTexto(consulta);

        if (opcao == 1) {
            buscarPalavra(trie, consultaNormalizada);
        }
        else if (opcao == 2) {
            buscarFrase(trie, consultaNormalizada);
        }
    }
    return 0;
}