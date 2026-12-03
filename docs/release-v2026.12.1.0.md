# Notas de Lançamento / Release Notes — v2026.12.1.0

<p align="center">
  <b>Selecione o idioma / Select language:</b><br>
  <a href="#ptbr">🇧🇷 Português (BR)</a> | <a href="#enus">🇺🇸 English (US)</a>
</p>

---

## <a id="ptbr"></a>🇧🇷 Português (BR)

<details>
<summary>Clique para expandir / recolher as notas de versão em português</summary><br>

# ACL Auditor — Release v2026.12.1.0

**ACL Auditor v2026.12.1.0**

**Tag de Versão:** `v2026.12.1.0`  
**Data de Publicação:** 1 de dezembro de 2026  
**Autor:** Fernando Nillsson Cidade  
**Download Direto:** [Baixar Última Versão no GitHub](https://github.com/fernandoncidade/ACL_Auditor_cpp/releases/latest) | [Instalar via Microsoft Store](https://apps.microsoft.com/detail/9NX5XZLL8WXW)  

---

## 1. Artefatos de Instalação e Hashes Criptográficos

Valide a integridade do pacote baixado antes da execução utilizando o cmdlet nativo do PowerShell:

```powershell
Get-FileHash -Path ".\ACLAuditor-v2026.12.1.0-x64-Setup.exe" -Algorithm SHA256
```

| Nome do Artefato | Formato | Arquitetura Alvo | Descrição |
|---|---|:---:|---|
| `ACLAuditor-v2026.12.1.0-x64-Setup.exe` | Instalador Inno Setup | x64 (MSVC / MinGW) | Instalador gráfico completo com integração ao Windows Explorer e atalhos na Área de Trabalho. |
| `ACLAuditor-v2026.12.1.0-x64-Portable.zip` | Arquivo ZIP Portátil | x64 | Versão portátil sem instalação. Descompacte e execute em qualquer máquina sem privilégios de administrador. |
| `Source code (zip)` | Arquivo ZIP | Qualquer | Código-fonte completo em C++23 e Qt 6.12.0. |
| `Source code (tar.gz)` | Arquivo Tarball | Qualquer | Código-fonte completo em C++23 e Qt 6.12.0. |

---

## 2. Destaques da Versão

- **Migração para C++23 e Qt 6.12.0:** Compilações puras e independentes em **MSVC 14.52** (Windows SDK `10.0.28000.0`) e **MinGW-w64 GCC 15.1.0** com Ninja, incluindo links estáticos/dinâmicos enxutos de runtime.
- **Estabilidade de Modelos e Log Interno:** Correção de sincronização de layout (`layoutAboutToBeChanged` / `layoutChanged`) nos modelos virtualizados (`AclTreeModel`, `AceTableModel`, `RiskTableModel`, `DiffTableModel`) e eliminação de deadlock no registro inicial de logs (`LogManager`).
- **Suíte Completa de Testes e Automação em CMake Puro:** Nova suíte QtTest/CTest com **11 alvos modulares** em `tests/` (`build/build_suite_msvc` e `build/build_suite_mingw`), automação integral em `cmake/*.cmake` e distribuições/instaladores Inno Setup enxutos sem embutir `vc_redist.x64.exe` (usando apenas as DLLs locais do runtime VC145).
- **Explicador Visual de Acesso Efetivo:** Responde formalmente *"Por que este usuário específico consegue acessar este arquivo?"*, simulando o token de segurança, grupos diretos, grupos universais (`Everyone`, `Authenticated Users`) e herança da pasta raiz.
- **Scanner Heurístico de Riscos:** Identifica diretórios World-Writable, vetores de Binary Planting / DLL Hijacking (`.exe`, `.dll`, `.sys`, `.ps1`), privilégios excessivos (`WRITE_DAC`, `WRITE_OWNER`) e SIDs órfãos.
- **Auditoria de Serviços Windows e Compartilhamentos SMB:** Inspeciona o Service Control Manager em busca de Unquoted Service Paths e binários com permissões fracas; audita permissões de rede SMB cruzando-as com as DACLs NTFS locais.
- **Snapshots Locais em SQLite e Diff Temporal:** Snapshots com assinatura SHA-256 armazenados em `%LOCALAPPDATA%/ACLAuditor`. Comparador de deltas automatizado para detectar elevações de privilégio e desvios de conformidade.
- **Relatórios Executivos Multi-Formato:** Dashboards em HTML interativo, PDFs executivos em A4 com sumário técnico e espaço para assinatura, planilhas CSV estruturadas (UTF-8 BOM) e JSON para SIEM.
- **Remediação Não-Destrutiva com Rollback Garantido:** Scripts em PowerShell e batch com backup obrigatório (`icacls /save`) e script de restauração imediata (`icacls /restore`).
- **Integração com o Windows Explorer:** Menu de contexto registrado em `HKCU`, dispensando elevação de administrador para instalação.
- **Conformidade Jurídica, Primeiro Uso e Privacidade Online:** Nova janela modal de aceite expresso de Termos e Privacidade na primeira execução (`LegalAcceptanceDialog`, com suporte a `--accept-terms`), avisos de uso autorizado e operação somente leitura no `acl-auditor-cli.exe` (`"legalNotice"` em JSON e banner em texto/`stderr`), cabeçalhos `SPDX-License-Identifier: AGPL-3.0-only`, provedor neutro de fallback para forks (`LegalDocumentsProvider`), publicação da Política de Privacidade online (`docs/privacy-policy.md`) e adequação integral do EULA/LGPLv3 Seção 4 e cláusulas consumeristas.

---

## 3. Requisitos de Sistema

- **Sistema Operacional:** Windows 11, Windows 10, Windows Server 2022 / 2019 (64-bit x64).
- **Privilégios:** Modo de usuário padrão para arquivos comuns e compartilhamentos; privilégios de Administrador (`SeSecurityPrivilege`) para diretórios protegidos do sistema (como `C:\System Volume Information`).
- **Memória:** Mínimo de 256 MB RAM (consumo típico < 85 MB).
- **Espaço em Disco:** ~55 MB após instalado.

---

## 4. Problemas Conhecidos e Soluções

- **Diretórios Protegidos do Sistema:** Acessar `C:\System Volume Information` sem privilégios de administrador retorna o erro Win32 `ERROR_ACCESS_DENIED`. Solução: Clique com o botão direito no `ACLAuditor.exe` e selecione *Executar como Administrador*.
- **Latência em Compartilhamentos de Rede WAN:** Varreduras em compartilhamentos remotos através de conexões de alta latência podem demandar mais tempo. Solução: Execute a ferramenta CLI localmente no servidor de arquivos.

---

## 5. Instruções de Desinstalação

- **Versão com Instalador:** Abra Configurações do Windows -> **Aplicativos** -> **Aplicativos Instalados**, localize **ACL Auditor** e clique em **Desinstalar**. Alternativamente, execute `unins000.exe` na pasta de instalação.
- **Versão Portátil:** Basta excluir a pasta descompactada.
- **Remoção do Menu de Contexto do Explorer:** Se ativado, abra o ACL Auditor, desmarque a opção nas configurações ou execute:
  ```powershell
  Remove-Item -Recurse -Force "HKCU:\Software\Classes\Directory\shell\AclAuditor"
  ```

---

## 6. Termos de Licenciamento e Distribuição do Binário

- **Código-Fonte Aberto (`GNU AGPL-3.0-only`):** O código-fonte desta versão é livre para estudo, modificação e compilação própria sob os termos copyleft da versão 3 da AGPLv3 (`SPDX-License-Identifier: AGPL-3.0-only`). Contribuições oficiais observam o *Inbound Dual-License Grant* em `CONTRIBUTING.md`.
- **Documentação (`docs/`, manuais) e Ativos Institucionais (`source/assets/`):** Reservados prospectivamente ao autor (Lei nº 9.610/1998 e AGPLv3 Seção 7(e)), mantendo-se os termos já outorgados para versões pretéritas no Git (AGPLv3 Seção 2). Forks contam com fallback comunitário neutro embutido no código.
- **Binário Oficial da Microsoft Store e Exceção LGPLv3:** O binário pré-compilado e assinado oficialmente pelo autor (**Fernando Nillsson Cidade**) na Microsoft Store rege-se pelo EULA próprio (que substitui o SALT conforme ADA Seção 4.i), sendo vedada revenda comercial não autorizada por terceiros; a engenharia reversa é vedada **exceto** para depuração de modificações nas bibliotecas Qt 6.12.0 dinâmicas nos limites da GNU LGPLv3 Seção 4 e nos casos imperativos de lei.

</details>

---

## <a id="enus"></a>🇺🇸 English (US)

<details>
<summary>Click to expand / collapse the release notes in English</summary><br>

# ACL Auditor — Release v2026.12.1.0

**ACL Auditor v2026.12.1.0**

**Release Tag:** `v2026.12.1.0`  
**Publication Date:** December 1, 2026  
**Author:** Fernando Nillsson Cidade  
**Direct Download:** [Download Latest Release from GitHub](https://github.com/fernandoncidade/ACL_Auditor_cpp/releases/latest) | [Install via Microsoft Store](https://apps.microsoft.com/detail/9NX5XZLL8WXW)  

---

## 1. Release Assets & Cryptographic Hashes

Verify your downloaded package before running installation scripts using PowerShell's built-in `Get-FileHash`:

```powershell
Get-FileHash -Path ".\ACLAuditor-v2026.12.1.0-x64-Setup.exe" -Algorithm SHA256
```

| Asset Name | Format | Target Architecture | Description |
|---|---|:---:|---|
| `ACLAuditor-v2026.12.1.0-x64-Setup.exe` | Inno Setup Installer | x64 (MSVC / MinGW) | Full graphical installer with Explorer shell integration and desktop shortcuts. |
| `ACLAuditor-v2026.12.1.0-x64-Portable.zip` | Portable ZIP | x64 | Zero-install standalone archive. Unzip and run anywhere without admin rights. |
| `Source code (zip)` | ZIP Archive | Any | Complete C++23 / Qt 6.12.0 source code. |
| `Source code (tar.gz)` | Tarball | Any | Complete C++23 / Qt 6.12.0 source code. |

---

## 2. Release Highlights

- **C++23 & Qt 6.12.0 Platform Migration:** Clean, standalone builds on pure **MSVC 14.52** (Windows SDK `10.0.28000.0`) and **MinGW-w64 GCC 15.1.0** with Ninja.
- **Model & Logging Reliability Fixes:** Corrected `layoutAboutToBeChanged` / `layoutChanged` layout notifications across all virtualized models (`AclTreeModel`, `AceTableModel`, `RiskTableModel`, `DiffTableModel`) and resolved an initialization deadlock in `LogManager`.
- **11-Target Automated Test Suite & Pure CMake Tooling:** Added a comprehensive QtTest/CTest suite in `tests/` (including the migrated end-to-end engine regression target), migrated automation scripts to pure CMake (`cmake/*.cmake`), and streamlined clean external distributions and Inno Setup installers using app-local VC145 CRT DLLs without bundling `vc_redist.x64.exe`.
- **Visual Causal Effective Access Explainer:** Instantly answers *"Why does this user have permission?"* by evaluating the Windows token hierarchy, direct groups, nested/universal groups (`Everyone`, `Authenticated Users`), and DACL inheritance origin.
- **Automated Heuristic Risk Scanner:** Pinpoints World-Writable folders, Binary Planting / DLL Hijacking vectors (`.exe`, `.dll`, `.sys`, `.ps1`), excessive privileges (`WRITE_DAC`, `WRITE_OWNER`), and orphaned SIDs.
- **Windows Services & SMB Network Shares Auditor:** Scans Service Control Manager for Unquoted Service Paths and weak binary DACLs; audits SMB share permissions against underlying NTFS DACLs.
- **Local SQLite Snapshots & Temporal Diff:** Cryptographic SHA-256 fingerprinted snapshots saved locally in `%LOCALAPPDATA%/ACLAuditor`. Automated delta comparison highlights privilege escalations and compliance drift.
- **Multi-Format Executive Reporting:** Interactive HTML dashboards, formatted executive PDF (A4 with signature lines), CSV, and SIEM JSON.
- **Non-Destructive Remediation with Safe Rollback:** Generates `.ps1` and `.bat` remediation scripts enforcing preliminary backups (`icacls /save`) and guaranteed instant rollback routines (`icacls /restore`).
- **Windows Explorer Integration:** Right-click context menu integration registered in `HKCU`, requiring no administrator elevation.
- **Legal Compliance, Onboarding & Online Privacy:** Added a first-run clickwrap Terms & Privacy acceptance dialog (`LegalAcceptanceDialog`, with `--accept-terms` support), authorized-use and read-only compliance notices in `acl-auditor-cli.exe` (`"legalNotice"` JSON field and text/`stderr` banner), `SPDX-License-Identifier: AGPL-3.0-only` source headers, neutral community fallback provider (`LegalDocumentsProvider`), canonical online Privacy Policy (`docs/privacy-policy.md`), and updated EULA with explicit GNU LGPLv3 Section 4 exception and mandatory consumer safeguards.

---

## 3. System Requirements

- **Operating System:** Windows 11, Windows 10, Windows Server 2022 / 2019 (64-bit x64).
- **Permissions:** Standard user privileges for user files, personal folders, and network shares; Administrator elevation with `SeSecurityPrivilege` required for protected OS folders (e.g., `C:\System Volume Information`).
- **Memory:** Minimum 256 MB RAM (typical footprint < 85 MB).
- **Disk Space:** ~55 MB installed.

---

## 4. Known Issues & Workarounds

- **Protected System Folders:** Accessing `C:\System Volume Information` without Administrator elevation returns Win32 `ERROR_ACCESS_DENIED`. Workaround: Right-click `ACLAuditor.exe` and select *Run as administrator*.
- **Large Network Latency:** Scanning network shares over high-latency WAN connections may take longer. Workaround: Use the localized directory scan or run the headless CLI directly on the file server.

---

## 5. Uninstallation Instructions

- **Installer Version:** Open Windows Settings -> **Apps** -> **Installed Apps**, locate **ACL Auditor**, and click **Uninstall**. Alternatively, run `unins000.exe` in the application install directory.
- **Portable Version:** Simply delete the extracted folder.
- **Explorer Context Menu Removal:** If enabled, launch ACL Auditor, uncheck *Explorer Context Menu Integration* in Settings, or run:
  ```powershell
  Remove-Item -Recurse -Force "HKCU:\Software\Classes\Directory\shell\AclAuditor"
  ```

---

## 6. Licensing & Binary Distribution Terms

- **Open Source Code (`GNU AGPL-3.0-only`):** The source code for this release is freely available for study, modification, and custom builds under AGPLv3 version 3 copyleft terms (`SPDX-License-Identifier: AGPL-3.0-only`). Official PRs follow the Inbound Dual-License Grant in `CONTRIBUTING.md`.
- **Documentation (`docs/`, manuals) & Institutional Assets (`source/assets/`):** Prospectively reserved to the author (Brazilian Law 9,610/1998 & AGPLv3 Section 7(e)), while prior Git commits retain terms granted at publication (AGPLv3 Section 2). Independent forks automatically rely on neutral built-in fallback templates.
- **Official Microsoft Store Binary & LGPLv3 Exception:** The official binary compiled, digitally signed, and packaged by the author (**Fernando Nillsson Cidade**) on the Microsoft Store is governed by its custom EULA (superseding SALT under ADA Section 4.i); unauthorized third-party commercial resale is prohibited, and reverse engineering is prohibited **except** for debugging modified dynamic Qt 6.12.0 libraries under GNU LGPLv3 Section 4 and mandatory statutory exceptions.

</details>
