# Licenciamento e Esclarecimento Comercial / Licensing & Commercial Model — ACL Auditor

<p align="center">
  <b>Selecione o idioma / Select language:</b><br>
  <a href="#ptbr">🇧🇷 Português (BR)</a> | <a href="#enus">🇺🇸 English (US)</a>
</p>

---

## <a id="ptbr"></a>🇧🇷 Português (BR)

<details>
<summary>Clique para expandir / recolher o documento de licenciamento em português</summary><br>

# ACL Auditor — Licenciamento, Termos de Código Aberto e Esclarecimento Comercial

**Versão:** `2026.12.1.0`  
**Data:** `1 de dezembro de 2026`  
**Licença do Código-Fonte:** GNU Affero General Public License v3.0 apenas (`GNU AGPL-3.0-only`)  
**Autor e Detentor dos Direitos Autorais:** Fernando Nillsson Cidade  

---

## 1. Visão Geral do Modelo de Licenciamento

O ACL Auditor adota um modelo transparente de **Duplo Licenciamento** que concilia a liberdade do ecossistema de software livre copyleft (`GNU AGPL-3.0-only`) com a edição comercial oficial distribuída na Microsoft Store:

| Componente | Licença | Usos Permitidos e Reservas |
|---|---|---|
| **Código-Fonte (C++, Headers, CMake)** | [GNU AGPL-3.0-only](../LICENSE) | 100% Livre sob `SPDX-License-Identifier: AGPL-3.0-only`: Uso, estudo, modificação, distribuição e contribuição sob termos copyleft da versão 3 da AGPLv3. |
| **Documentação Técnica (`docs/`, manuais) e Ativos Institucionais (`source/assets/`)** | Copyright Exclusivo do Autor (Reserva Prospectiva) | Reservados prospectivamente ao autor (Lei nº 9.610/1998 e AGPLv3 Seção 7(e)); versões pretéritas já publicadas no Git mantêm os termos vigentes à época (AGPLv3 Seção 2). Forks contam com fallback neutro embutido no código. |
| **Binários Compilados por Terceiros (via Código)** | GNU AGPL-3.0-only | Livres para compilar, executar, empacotar e redistribuir sob responsabilidade do desenvolvedor, substituindo identidade visual/textos institucionais reservados e cumprindo a AGPLv3. |
| **Binário Oficial da Microsoft Store** | EULA Próprio (Substitui SALT) + Exceção LGPLv3 | Regido pelo EULA próprio (que substitui o SALT conforme Seção 4.i do ADA); proibida revenda ou redistribuição comercial não autorizada; engenharia reversa vedada EXCETO para depuração de modificações nas DLLs Qt 6.12.0 sob LGPLv3 Seção 4 e casos legais (Lei 9.609/1998, Art. 6º). |
| **Bibliotecas de Terceiros (Qt 6.12.0, SQLite3)** | GNU LGPL v3 / Domínio Público | Vinculação dinâmica do Qt 6.12.0 com observância integral da LGPLv3 Seção 4; SQLite3 dedicado ao Domínio Público. |

---

## 2. Direitos de Código Aberto (GNU AGPL-3.0-only)

Todo o código-fonte do ACL Auditor — abrangendo a engine C++23 (`ACLAuditorEngine`), o utilitário CLI (`acl-auditor-cli`), os modelos virtualizados Qt 6.12.0, os widgets de interface, os recursos de internacionalização e os scripts/presets do CMake — está licenciado exclusivamente sob a versão 3 da Licença (**GNU Affero General Public License v3.0 only / `SPDX-License-Identifier: AGPL-3.0-only`**), sem extensão automática para versões futuras:

```text
// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (c) 2025-2026 Fernando Nillsson Cidade
//
// ACL Auditor — Windows NTFS & SMB Permission Auditor
// Este programa é um software livre: você pode redistribuí-lo e/ou modificá-lo
// exclusivamente sob os termos da versão 3 da GNU Affero General Public License
// conforme publicada pela Free Software Foundation (AGPL-3.0-only).
//
// Este programa é distribuído na esperança de que seja útil, mas SEM QUALQUER
// GARANTIA; sem mesmo a garantia implícita de COMERCIALIZAÇÃO ou ADEQUAÇÃO A UM
// DETERMINADO FIM. Veja o arquivo LICENSE (GNU AGPLv3) para mais detalhes.
```

Contribuições submetidas ao repositório oficial sujeitam-se à Concessão para Duplo Licenciamento (*Inbound Dual-License Grant*) descrita em [CONTRIBUTING.md](../CONTRIBUTING.md).

---

## 3. Separação Jurídica: Documentação em `docs/` e Materiais Institucionais em `source/assets/`

A documentação técnica em `docs/` (incluindo arquitetura, conformidade, modelo de segurança e política de privacidade), os manuais de usuário, a história do projeto, os ícones/identidade visual e os textos institucionais e regulatórios mantidos em `source/assets/` (`ABOUT`, `CLC`, `COPYRIGHT`, `EULA`, `NOTICES`, `PRIVACY_POLICY` e `RELEASE`) possuem regime jurídico distinto do código-fonte:

1. **Reserva Prospectiva de Copyright e Sinal Distintivo:** A partir desta revisão, novos textos técnicos (`docs/`), manuais, história, identidade visual e documentos institucionais em `source/assets/` permanecem sob copyright exclusivo de Fernando Nillsson Cidade (Lei nº 9.610/1998 e GNU AGPLv3 Seção 7(e)). O nome "ACL Auditor" é protegido como sinal distintivo em uso (Lei nº 9.279/1996, Art. 195).
2. **Não Retroatividade para Commits Anteriores (AGPLv3 Seção 2):** Reconhece-se expressamente que revisões anteriores já publicadas no histórico público do repositório Git permanecem regidas pelos termos então outorgados na data de cada publicação.
3. **Desacoplamento para Forks Comunitários:** Para viabilizar forks independentes sem depender dos materiais institucionais reservados do autor, o código-fonte inclui o provedor neutro `LegalDocumentsProvider`, que fornece modelos comunitários neutros em Português e Inglês sempre que os arquivos de `source/assets/` forem removidos ou substituídos em compilações de terceiros.

---

## 4. Binário Oficial da Microsoft Store, Substituição do SALT e Exceção GNU LGPLv3 (Seção 4)

Há uma distinção clara entre o **código-fonte aberto** e o **binário oficial comercializado pelo autor**:

- **Liberdade no Código-Fonte:** Qualquer pessoa é livre para inspecionar, auditar, compilar e modificar o código-fonte sob `GNU AGPL-3.0-only` (removendo os sinais distintivos e materiais institucionais reservados do autor em distribuições derivadas).
- **Edição Oficial da Microsoft Store e Substituição do SALT:** O pacote binário oficial compilado, empacotado e assinado digitalmente distribuído pelo autor (**Fernando Nillsson Cidade**) na Microsoft Store rege-se pelo EULA próprio do ACL Auditor, o qual substitui integralmente os Termos Padrão da Microsoft Store (SALT) conforme a Seção 4.i do *Microsoft Store App Developer Agreement (ADA)*. Terceiros **não possuem autorização** para revender ou redistribuir comercialmente o pacote oficial do autor.
- **Preservação Obrigatória da GNU LGPLv3 Seção 4:** É vedada a engenharia reversa, descompilação ou desmontagem do executável oficial, **EXCETO** para o exercício dos direitos assegurados pela Seção 4 da GNU LGPLv3 relativamente às 5 bibliotecas Qt 6.12.0 vinculadas dinamicamente (`Qt6Core`, `Qt6Gui`, `Qt6Widgets`, `Qt6Sql` e `Qt6PrintSupport`) — modificação, substituição, relinkagem e depuração estritamente necessária das modificações nessas bibliotecas — e nos casos imperativos da legislação (Lei nº 9.609/1998, Art. 6º). Como o pacote MSIX da Microsoft Store aplica verificação criptográfica de integridade (`uap10:PackageIntegrity`), o usuário pode exercer na prática essa substituição extraindo o pacote para instalação não assinada ou recompilando diretamente a partir do código-fonte aberto no GitHub.
- **Compilação Própria Permitida:** Terceiros que desejem distribuir suas próprias compilações devem gerá-las a partir do código-fonte aberto, utilizando sua própria identidade visual, documentação e certificado de assinatura, assumindo integralmente a responsabilidade legal por suas distribuições.

---

## 5. Licenças de Terceiros e Higiene de Propriedade Intelectual

1. **Framework Qt (Qt 6.12.0):** Licenciado sob a **GNU LGPL v3**. O ACL Auditor vincula dinamicamente os 5 módulos (`Core`, `Gui`, `Widgets`, `Sql`, `PrintSupport`), cumprindo integralmente a Seção 4 da LGPLv3.
2. **SQLite3:** Dedicado formalmente ao **Domínio Público**.
3. **SDK de Segurança do Windows:** APIs padrão Win32 estritamente somente leitura (`advapi32`, `authz`, `netapi32`, `bcrypt`, `dwmapi`) fornecidas nativamente pelo sistema operacional.
4. **Higiene de Licenças:** `source/assets/LICENSES/` preserva cópia *verbatim* da GNU AGPLv3 (idêntica a `LICENSE`), GNU LGPLv3 e declarações pertinentes, sem licenças obsoletas ou alheias à base C++23/Qt 6.12.0.

</details>

---

## <a id="enus"></a>🇺🇸 English (US)

<details>
<summary>Click to expand / collapse the licensing document in English</summary><br>

# ACL Auditor — Licensing, Open Source Terms & Commercial Clarification

**Version:** `2026.12.1.0`  
**Date:** `December 1, 2026`  
**Source Code License:** GNU Affero General Public License v3.0 only (`GNU AGPL-3.0-only`)  
**Author & Copyright Owner:** Fernando Nillsson Cidade  

---

## 1. Overview of the Licensing Model

ACL Auditor adopts a transparent **Dual-Licensing** model balancing open-source copyleft freedom (`GNU AGPL-3.0-only`) with the official commercial edition distributed via the Microsoft Store:

| Component | License | Permitted Uses & Reservations |
|---|---|---|
| **Source Code (C++, Headers, CMake)** | [GNU AGPL-3.0-only](../LICENSE) | 100% Free under `SPDX-License-Identifier: AGPL-3.0-only`: Study, audit, modify, compile, distribute, and contribute under AGPLv3 version 3 copyleft terms. |
| **Technical Docs (`docs/`, manuals) & Institutional Assets (`source/assets/`)** | Author's Exclusive Copyright (Prospective Reservation) | Prospectively reserved to the author (Brazilian Law 9,610/1998 & AGPLv3 Sec. 7(e)); prior versions published in Git history keep terms granted at publication (AGPLv3 Sec. 2). Forks have built-in neutral fallback templates. |
| **Self-Compiled Binaries (from Source)** | GNU AGPL-3.0-only | Free to compile, run, package, and distribute under developer responsibility, replacing reserved branding/institutional texts and complying with AGPLv3. |
| **Official Microsoft Store Binary** | Custom EULA (Supersedes SALT) + LGPLv3 Exception | Governed by custom EULA (superseding SALT under ADA Sec. 4.i); unauthorized commercial resale prohibited; reverse engineering prohibited EXCEPT for debugging modified Qt 6.12.0 DLLs under LGPLv3 Sec. 4 and mandatory statutory law (Law 9,609/1998 Art. 6). |
| **Third-Party Libraries (Qt 6.12.0, SQLite3)** | GNU LGPL v3 / Public Domain | Dynamic linking of Qt 6.12.0 honoring LGPLv3 Section 4; SQLite3 dedicated to the Public Domain. |

---

## 2. Source Code Open Source Rights (GNU AGPL-3.0-only)

The complete source code of ACL Auditor — including the core C++23 engine (`ACLAuditorEngine`), the CLI tool (`acl-auditor-cli`), the virtualized Qt 6.12.0 models, the UI widgets, translation files, and CMake scripts/presets — is licensed exclusively under version 3 of the **GNU Affero General Public License v3.0 only (`SPDX-License-Identifier: AGPL-3.0-only`)**, without automatic extension to later versions:

```text
// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (c) 2025-2026 Fernando Nillsson Cidade
//
// ACL Auditor — Windows NTFS & SMB Permission Auditor
// This program is free software: you can redistribute it and/or modify it
// strictly under version 3 of the GNU Affero General Public License as
// published by the Free Software Foundation (AGPL-3.0-only).
//
// This program is distributed in the hope that it will be useful, but WITHOUT
// ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
// FITNESS FOR A PARTICULAR PURPOSE. See the LICENSE (GNU AGPLv3) file.
```

External contributions submitted to the official repository are subject to the Inbound Dual-License Grant set forth in [CONTRIBUTING.md](../CONTRIBUTING.md).

---

## 3. Legal Separation: Technical Documentation (`docs/`) & Institutional Materials (`source/assets/`)

Technical documentation in `docs/` (architecture, compliance, security model, privacy policy), user manuals, project history, logos/visual identity, and institutional/regulatory documents under `source/assets/` (`ABOUT`, `CLC`, `COPYRIGHT`, `EULA`, `NOTICES`, `PRIVACY_POLICY`, and `RELEASE`) carry a distinct legal status from the open-source codebase:

1. **Prospective Reservation of Copyright & Distinctive Sign:** Prospectively from this revision, new technical documentation (`docs/`), manuals, project history, visual identity, and institutional assets in `source/assets/` remain under the exclusive copyright of Fernando Nillsson Cidade (Brazilian Law 9,610/1998 and GNU AGPLv3 Section 7(e)). The name "ACL Auditor" is protected as a distinctive sign in use (Brazilian Law 9,279/1996, Art. 195).
2. **Non-Retroactivity for Prior Git Commits (AGPLv3 Section 2):** Prior versions already published in the public Git repository history remain governed by the license terms granted at the time of publication.
3. **Community Fork Decoupling:** To allow independent third-party forks to build cleanly without relying on reserved institutional texts, the codebase includes `LegalDocumentsProvider`, which automatically supplies neutral English and Portuguese community-build templates whenever `source/assets/` institutional files are absent or replaced.

---

## 4. Official Microsoft Store Binary, SALT Replacement & GNU LGPLv3 Section 4 Exception

There is a clear legal distinction between the **open-source code** and the **author's official commercial binary**:

- **Freedom in Source Code:** Anyone may inspect, audit, compile, and modify the source code under `GNU AGPL-3.0-only` (removing the author's distinctive branding and reserved institutional assets in derived distributions).
- **Official Microsoft Store Edition & SALT Replacement:** The official binary compiled, packaged, and digitally signed by the author (**Fernando Nillsson Cidade**) on the Microsoft Store is governed by the ACL Auditor EULA, which supersedes the Microsoft Standard Application License Terms (SALT) under Section 4.i of the Microsoft Store App Developer Agreement (ADA). Unauthorized third-party commercial resale or redistribution of the author's official package is prohibited.
- **Mandatory GNU LGPLv3 Section 4 Preservation:** Reverse engineering, decompilation, or disassembly of the official executable is prohibited, **EXCEPT** to exercise rights guaranteed by Section 4 of the GNU LGPLv3 regarding the 5 dynamically linked Qt 6.12.0 libraries (`Qt6Core`, `Qt6Gui`, `Qt6Widgets`, `Qt6Sql`, and `Qt6PrintSupport`) — modification, replacement, relinking, and reverse engineering strictly necessary to debug modifications to those libraries — and where mandatorily permitted by law (Brazilian Law 9,609/1998, Art. 6). Because the Microsoft Store MSIX enforces package integrity (`uap10:PackageIntegrity`), users can practically exercise this substitution by extracting the MSIX package for unsigned installation or recompiling directly from the open-source GitHub repository.
- **Custom Community Builds:** Third parties distributing derivative builds must compile their own binaries from the open-source codebase, provide their own visual branding, documentation, and signing certificate, and assume full legal responsibility for their distributions.

---

## 5. Third-Party Licenses & IP Hygiene

1. **Qt Framework (Qt 6.12.0):**
   - Licensed under **GNU LGPL v3**.
   - ACL Auditor dynamically links all 5 Qt modules (`Core`, `Gui`, `Widgets`, `Sql`, `PrintSupport`), fully honoring LGPLv3 Section 4.
   - Upstream notices and source code links are preserved in `source/assets/LICENSES/` and `source/assets/NOTICES/`.
2. **SQLite3:**
   - Dedicated to the **Public Domain** for local, offline snapshot persistence.
3. **Windows Security SDK:**
   - Standard strictly read-only Win32 system APIs (`advapi32`, `authz`, `netapi32`, `bcrypt`, `dwmapi`) provided natively by Microsoft Windows.
4. **License Directory Hygiene:** `source/assets/LICENSES/` preserves a verbatim copy of GNU AGPLv3 (identical to `LICENSE`), GNU LGPLv3, and relevant upstream texts, free of obsolete or unrelated licenses.

</details>
