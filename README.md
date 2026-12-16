# 🔎 Indexador e Buscador em PDFs com Trie Compacta (AEDS II)

![C++](https://img.shields.io/badge/C++-%2300599C.svg?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Data Structures](https://img.shields.io/badge/Estrutura_de_Dados-Trie_Compacta-27ae60?style=for-the-badge)
![Poppler](https://img.shields.io/badge/Poppler-PDF_Parser-e67e22?style=for-the-badge)
![UNIFEI](https://img.shields.io/badge/UNIFEI-AEDS_II-1f618d?style=for-the-badge)

Sistema de **indexação e busca textual em múltiplos documentos PDF** desenvolvido em **C++** utilizando uma estrutura de **Trie Compacta (`CompactTrie`)** e a biblioteca **Poppler** para extração de texto. Trabalho final da disciplina **Algoritmos e Estruturas de Dados II (AEDS II)** realizado no **semestre 2024.1** na **UNIFEI – Campus Itabira**.

> [!TIP]
> **📊 Apresentação do Projeto (Destaque):** Confira o passo a passo visual da arquitetura, funcionamento da Trie Compacta e resultados nos slides de defesa em [**`docs/Slide_AEDSII.pdf`**](docs/Slide_AEDSII.pdf) (e o relatório completo em [`docs/Trabalho_AEDSII.pdf`](docs/Trabalho_AEDSII.pdf)).

---

## 🎯 O que o projeto faz

1. **Extração de Texto de PDFs:** leitura automática de arquivos `.pdf` via biblioteca `poppler-cpp` (`poppler-document.h` / `poppler-page.h`).
2. **Normalização Linguística:** conversão para minúsculas, remoção de acentuação em português (`á`, `ç`, `õ`, etc.) e filtragem de caracteres não alfabéticos.
3. **Indexação com Trie Compacta (`CompactTrie`):** armazenamento eficiente de palavras junto à lista de ocorrências (`nomeDocumento` e `posição` exata no texto).
4. **Busca Rápida:** consulta de termos nos documentos indexados retornando os arquivos e posições onde ocorrem.

---

## 📁 Estrutura do Repositório

```text
Trabalho-AEDS2/
├── main.cpp                   # Implementação completa da Trie Compacta, normalização e parser PDF
├── docs/
│   ├── Trabalho_AEDSII.pdf    # Relatório técnico completo do trabalho
│   └── Slide_AEDSII.pdf       # Apresentação de defesa do projeto
├── samples/                   # Documentos PDF de exemplo para testes de indexação
├── TrabAeds2.sln / .vcxproj   # Arquivos de projeto Visual Studio
└── vcpkg.json                 # Gerenciamento de dependências (vcpkg)
```

> **Dica de uso:** Ao executar o programa e ser solicitado o caminho do diretório de PDFs, basta informar `./samples` para testar com os documentos de exemplo.

---

## ⚙️ Pré-requisitos para Compilação

- Compilador C++17+ (MSVC / Visual Studio ou `g++`)
- Biblioteca **Poppler C++** (`poppler-cpp`) — configurável via `vcpkg` ou gerenciador de pacotes do sistema

---

## 👥 Integrantes do Grupo

- **Itallo Lobo Carneiro Leite**
- **Pedro Fernandes Aguiar**
- **Robson Dias Carvalho Soares**

> Trabalho acadêmico realizado no **semestre 2024.1** — Algoritmos e Estruturas de Dados II (AEDS II) — UNIFEI Campus Itabira.
