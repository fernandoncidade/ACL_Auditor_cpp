# Guia de Contribuição / Contributing Guide — ACL Auditor

<p align="center">
  <b>Selecione o idioma / Select language:</b><br>
  <a href="#ptbr">🇧🇷 Português (BR)</a> | <a href="#enus">🇺🇸 English (US)</a>
</p>

---

## <a id="ptbr"></a>🇧🇷 Português (BR)

<details>
<summary>Clique para expandir / recolher as instruções em português</summary><br>

# Contribuindo com o ACL Auditor

**Versão:** `2026.12.1.0`  
**Data:** `1 de dezembro de 2026`  
**Autor:** Fernando Nillsson Cidade  

Antes de tudo, agradecemos seu interesse em contribuir com o **ACL Auditor**! Seu apoio torna a auditoria de segurança do Windows mais transparente, robusta e acessível para todos.

> [!NOTE]
> **Sobre o Desenvolvimento, Suporte e Contribuições Externas:**  
> Este projeto é concebido, desenvolvido e mantido primariamente como uma iniciativa pessoal e educacional pelo autor, que é iniciante e está em processo contínuo de aprendizado em programação.  
> O envio de sugestões, abertura de *Issues* e submissão de *Pull Requests (PRs)* são sempre bem-vindos! No entanto, ressalta-se que a análise de código, interação em tópicos técnicos e incorporação de contribuições são realizadas no próprio ritmo do autor e de forma estritamente voluntária. Caso um chamado ou PR demore para ser respondido ou não venha a ser incorporado à branch principal, por favor não reaja com alarde ou frustração. Conforme estabelecido pela licença **GNU AGPL-3.0-only**, você possui total liberdade para criar um *Fork* independente deste repositório e evoluir suas próprias ideias e versões.

---

## Concessão para Duplo Licenciamento (Inbound Dual-License Grant / CLA)

Ao submeter qualquer contribuição (código-fonte, correção, teste ou tradução) ao repositório oficial `ACL_Auditor_cpp`, o colaborador mantém sua titularidade autoral e a liberdade de distribuí-la sob **GNU AGPL-3.0-only**, concedendo simultaneamente a **Fernando Nillsson Cidade** licença mundial, perpétua, irrevogável, não exclusiva, gratuita e sublicenciável para incorporar, compilar, distribuir e comercializar a contribuição tanto sob **GNU AGPL-3.0-only** quanto no pacote oficial proprietário distribuído na Microsoft Store ou em contratos corporativos sob medida.

Caso você não concorde com esta concessão de duplo licenciamento, não submeta Pull Requests ou patches para o repositório oficial — você permanece livre para manter seu próprio fork independente sob os termos da GNU AGPL-3.0-only.

---

## 1. Código de Conduta

Ao participar deste projeto, você concorda em cumprir nosso [Código de Conduta](CODE_OF_CONDUCT.md). Trate todos os colaboradores com respeito, cortesia e profissionalismo.

---

## 2. Formas de Contribuir

Você pode colaborar com o ACL Auditor de várias maneiras:
- **Relatar Bugs:** Submeta relatórios de bugs claros e reproduzíveis.
- **Sugerir Funcionalidades:** Proponha novas ideias, checagens de conformidade ou melhorias de fluxo de trabalho.
- **Melhorar a Documentação:** Esclareça instruções de compilação, documente cenários do Active Directory ou corrija pontuações.
- **Enviar Pull Requests:** Implemente correções, novas heurísticas de risco, melhorias no CLI ou traduções.
- **Traduções (i18n):** Ajude a localizar o ACL Auditor para idiomas adicionais (como Alemão, Espanhol ou Francês).

---

## 3. Configuração do Ambiente de Desenvolvimento

### 3.1. Pré-requisitos
- **Sistema Operacional:** Windows 10 / 11 x64 ou Windows Server 2022+
- **Compilador:**
  - Microsoft Visual C++ (MSVC) 14.52+ do Visual Studio 2026 / Build Tools 18 (toolset v145) ou Visual Studio 2022+
  - Ou MinGW-w64 GCC 15.1.0+ (`x86_64-w64-mingw32`)
- **CMake:** Versão 3.28 ou superior
- **Qt:** Qt 6.12.0+ (`Core`, `Gui`, `Widgets`, `Sql`, `PrintSupport`, `Test`)
- **Ferramenta de Build:** Ninja 1.13+ (recomendado)

### 3.2. Compilando com Presets do CMake
Disponibilizamos presets pré-configurados no arquivo `CMakePresets.json`:

```powershell
# Clonar o repositório
git clone https://github.com/fernandoncidade/ACL_Auditor_cpp.git
cd ACL_Auditor_cpp

# Configurar e compilar a aplicação com MSVC
cmake --preset host-qt6-msvc-release
cmake --build --preset host-qt6-msvc-release --parallel

# Configurar, compilar e executar a suíte completa de testes (11 alvos)
cmake --preset suite-msvc-release
cmake --build --preset suite-msvc-release --parallel
ctest --preset suite-msvc-release --output-on-failure
```

Ou com MinGW:

```powershell
cmake --preset host-qt6-mingw-release
cmake --build --preset host-qt6-mingw-release --parallel

cmake --preset suite-mingw-release
cmake --build --preset suite-mingw-release --parallel
ctest --preset suite-mingw-release --output-on-failure
```

*(Também é possível utilizar os scripts CMake em `cmake/run_msvc.cmake` e `cmake/run_mingw.cmake` via `cmake -DACTION=RunSuite -P cmake/run_msvc.cmake`.)*

### 3.3. Compilação Manual (sem Presets)
Caso o Qt esteja instalado em um diretório personalizado, aponte a variável `CMAKE_PREFIX_PATH`:

```powershell
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="C:/Qt/6.12.0/msvc2022_64"
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

---

## 4. Padrões de Código e Arquitetura

- **Padrão da Linguagem:** C++23 (`set(CMAKE_CXX_STANDARD 23)`). Utilize recursos modernos de C++ (RAII, smart pointers, structured binding, concepts onde vantajoso).
- **Integridade da Arquitetura:**
  - O núcleo de segurança em `source/engine/` deve permanecer estritamente independente de Widgets do Qt (`QtWidgets`), dependendo apenas de `QtCore`, `QtSql` e APIs Win32.
  - Todas as operações de inspeção de arquivos devem ser **estritamente somente leitura**. Nunca solicite handles de escrita em alvos durante varreduras.
  - Qualquer lógica de remediação deve obrigatoriamente gerar backup prévio (`icacls /save`) e script de reversão imediata (`icacls /restore`).
- **Codificação de Arquivos e Cabeçalho SPDX:** UTF-8 sem BOM (exceto onde ferramentas específicas do Windows exijam), com indentação de 4 espaços. Todo novo arquivo `.cpp`, `.hpp` ou script CMake deve iniciar com os identificadores:
  ```cpp
  // SPDX-License-Identifier: AGPL-3.0-only
  // Copyright (c) 2025-2026 Fernando Nillsson Cidade
  ```
- **Convenções de Nomenclatura:**
  - Classes e Estruturas: `PascalCase` (ex: `EffectiveAccessCalculator`, `AceEntry`).
  - Métodos e Funções: `camelCase` (ex: `calculateEffectiveAccess`).
  - Funções Win32: Utilizar explicitamente as versões de caracteres largos `W` (ex: `GetNamedSecurityInfoW`).

---

## 5. Como Submeter um Pull Request

1. Faça um **Fork** do repositório e crie uma branch a partir de `main`:
   ```bash
   git checkout -b feature/minha-melhoria
   ```
2. Realize seus **Commits** com mensagens claras e semânticas:
   - `feat: adiciona exportação CSV no utilitário CLI`
   - `fix: corrige expansão de grupos aninhados no Active Directory`
   - `docs: atualiza instruções de build para MSVC`
3. Execute e valide os testes:
   ```powershell
   ctest --output-on-failure
   ```
4. Envie a branch para o seu fork e abra um **Pull Request** apontando para a branch `main`.

</details>

---

## <a id="enus"></a>🇺🇸 English (US)

<details>
<summary>Click to expand / collapse the instructions in English</summary><br>

# Contributing to ACL Auditor

**Version:** `2026.12.1.0`  
**Date:** `December 1, 2026`  
**Author:** Fernando Nillsson Cidade  

First off, thank you for considering contributing to **ACL Auditor**! Your help makes Windows security auditing more transparent, robust, and accessible for everyone.

> [!NOTE]
> **About Project Development, Support, and External Contributions:**  
> This project is designed, developed, and maintained primarily as a personal and educational initiative by the author, who is a beginner and in an ongoing learning journey in software engineering.  
> Feedback, suggestions, *Issues*, and *Pull Requests (PRs)* are always welcomed from the community! However, please be aware that reviewing technical inquiries, code submissions, and upstream merges is carried out strictly at the author's own pace on a voluntary basis. If a ticket or PR is not answered promptly or is not merged into the mainline branch, please do not react with alarm or frustration. Under the terms of the **GNU AGPL-3.0-only** License, you have complete freedom to create an independent *Fork* of this repository to evolve your own ideas and customized builds.

---

## Dual-License Contribution Grant (Inbound Dual-License Grant / CLA)

By submitting any contribution (source code, bug fix, test, or translation) to the official `ACL_Auditor_cpp` repository, the contributor retains copyright ownership and the freedom to distribute the contribution under **GNU AGPL-3.0-only**, while simultaneously granting **Fernando Nillsson Cidade** a worldwide, perpetual, irrevocable, non-exclusive, royalty-free, and sublicensable license to incorporate, compile, distribute, and commercialize the contribution both under **GNU AGPL-3.0-only** and within the official proprietary package distributed on the Microsoft Store or under bespoke corporate agreements.

If you do not agree to this Inbound Dual-License Grant, please do not submit Pull Requests or patches to the official repository — you remain completely free to maintain your own independent fork under GNU AGPL-3.0-only.

---

## 1. Code of Conduct

By participating in this project, you agree to abide by our [Code of Conduct](CODE_OF_CONDUCT.md). Please treat all contributors with respect, courtesy, and professionalism.

---

## 2. Ways to Contribute

You can contribute to ACL Auditor in many ways:
- **Reporting Bugs:** Submit clear, reproducible issue reports.
- **Requesting Features:** Propose ideas, compliance mappings, or workflow improvements.
- **Improving Documentation:** Clarify build instructions, document Active Directory edge cases, or fix typos.
- **Submitting Pull Requests:** Implement bug fixes, new risk heuristics, CLI features, or translations.
- **Translations:** Help localize ACL Auditor into additional languages (e.g., German, Spanish, French).

---

## 3. Development Environment Setup

### 3.1. Prerequisites
- **OS:** Windows 10 / 11 x64 or Windows Server 2022+
- **Compiler:** 
  - Microsoft Visual C++ (MSVC) 14.52+ from Visual Studio 2026 / Build Tools 18 (v145 toolset) or Visual Studio 2022+
  - Or MinGW-w64 GCC 15.1.0+ (`x86_64-w64-mingw32`)
- **CMake:** Version 3.28 or higher
- **Qt:** Qt 6.12.0+ (Core, Gui, Widgets, Sql, PrintSupport, Test)
- **Build Tool:** Ninja 1.13+ recommended

### 3.2. Building with CMake Presets
We provide pre-configured presets in `CMakePresets.json`:

```powershell
# Clone the repository
git clone https://github.com/fernandoncidade/ACL_Auditor_cpp.git
cd ACL_Auditor_cpp

# Configure and build the application with MSVC
cmake --preset host-qt6-msvc-release
cmake --build --preset host-qt6-msvc-release --parallel

# Configure, build, and run the complete test suite (11 targets)
cmake --preset suite-msvc-release
cmake --build --preset suite-msvc-release --parallel
ctest --preset suite-msvc-release --output-on-failure
```

Or with MinGW:

```powershell
cmake --preset host-qt6-mingw-release
cmake --build --preset host-qt6-mingw-release --parallel

cmake --preset suite-mingw-release
cmake --build --preset suite-mingw-release --parallel
ctest --preset suite-mingw-release --output-on-failure
```

*(You can also invoke the pure CMake runners `cmake -DACTION=RunSuite -P cmake/run_msvc.cmake` or `cmake/run_mingw.cmake`.)*

### 3.3. Building without Presets (Manual Configuration)
If Qt is installed in a custom location, point `CMAKE_PREFIX_PATH` to your Qt installation:

```powershell
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="C:/Qt/6.12.0/msvc2022_64"
cmake --build build --config Release
ctest --test-dir build --output-on-failure
```

---

## 4. Coding Standards

- **Language Standard:** C++23 (`set(CMAKE_CXX_STANDARD 23)`). Use modern C++ practices (RAII, smart pointers, structured binding, concepts where beneficial).
- **Architecture Integrity:**
  - The security engine in `source/engine/` must remain independent of Qt Widgets (`QtWidgets`). It should only depend on `QtCore`, `QtSql`, and Win32 APIs.
  - All file inspection operations must remain **strictly read-only**. Never take write handles to file targets during scanning.
  - Any remediation logic must support backup (`icacls /save`) and rollback (`icacls /restore`).
- **Formatting & SPDX Header:** UTF-8 file encoding without BOM (except where Windows tools specifically require it), 4-space indentation. Every new `.cpp`, `.hpp`, or CMake script must begin with:
  ```cpp
  // SPDX-License-Identifier: AGPL-3.0-only
  // Copyright (c) 2025-2026 Fernando Nillsson Cidade
  ```
- **Naming Conventions:**
  - Classes and Structs: `PascalCase` (e.g., `EffectiveAccessCalculator`, `AceEntry`).
  - Methods and Functions: `camelCase` (e.g., `calculateEffectiveAccess`).
  - Win32 API calls: Explicitly use wide-character `W` functions (e.g., `GetNamedSecurityInfoW`, not `GetNamedSecurityInfoA`).

---

## 5. Submitting a Pull Request

1. **Fork** the repository and create your branch from `main`:
   ```bash
   git checkout -b feature/my-cool-feature
   ```
2. **Commit** your changes with meaningful messages:
   - `feat: add JSON export to CLI tool`
   - `fix: resolve nested group expansion issue`
   - `docs: update troubleshooting guide for MSVC`
3. **Verify** that tests pass:
   ```powershell
   ctest --output-on-failure
   ```
4. **Push** to your fork and submit a Pull Request targeting the `main` branch.

</details>
