# Política de Privacidade / Privacy Policy — ACL Auditor

<p align="center">
  <b>Selecione o idioma / Select language:</b><br>
  <a href="#ptbr">🇧🇷 Português (BR)</a> | <a href="#enus">🇺🇸 English (US)</a>
</p>

---

## <a id="ptbr"></a>🇧🇷 Português (BR)

<details>
<summary>Clique para expandir / recolher a Política de Privacidade em português</summary><br>

# Política de Privacidade do ACL Auditor

**Versão:** `2026.12.1.0`  
**Última atualização:** `1 de dezembro de 2026`  
**Titular / Responsável:** Fernando Nillsson Cidade  
**Contato:** `linceu_lighthouse@outlook.com`  

A sua privacidade e a segurança das suas informações corporativas são pilares fundamentais deste projeto. Esta Política de Privacidade explica com clareza quais informações o **ACL Auditor** ("Software") processa localmente e como essas informações permanecem sob seu controle exclusivo e irrestrito.

Ao utilizar o ACL Auditor, você concorda com as práticas transparentes descritas neste documento.

---

## 1. Princípio Fundamental: Arquitetura Local-First e Privacidade Absoluta

O ACL Auditor foi concebido sob o princípio de Privacidade Local (*Local-First*) e Segurança por Design (*Security by Design*). Todas as análises, varreduras de permissões, mapeamentos de herança e cálculos de direitos de acesso efetivo ocorrem de maneira **100% offline**, executados unicamente na memória e no processador do seu computador local. O código do Software não coleta, não envia e não sincroniza metadados auditados com servidores remotos, nuvem ou terceiros.

---

## 2. Informações Processadas Localmente pelo Software

Para desempenhar suas finalidades de auditoria e segurança, o Software acessa e inspeciona estritamente em âmbito local:

- **Metadados de Arquivos e Permissões NTFS:** caminhos de sistema, nomes de arquivos e pastas, atributos, datas (criação, modificação, último acesso), DACLs, SACLs, ACEs e SIDs. O Software **NÃO** inspeciona, não indexa e não lê o conteúdo interno de seus documentos ou arquivos auditados.
- **Informações de Contas e Grupos de Usuários:** resolução local de SIDs locais e de domínio (Active Directory) para nomes de contas e grupos aninhados por meio das APIs nativas do Windows NT.
- **Configurações de Serviços do Windows (SCM) e Compartilhamentos SMB:** enumeração de serviços locais e compartilhamentos de rede ativos na máquina auditada para identificar caminhos sem aspas ou divergências entre compartilhamento e NTFS físico.
- **Informações Básicas do Sistema Operacional:** exclusivamente para renderização visual adequada (DWM Mica, tema claro/escuro, resolução e idioma selecionado).

---

## 3. Finalidade, Base Legal e Papel de Controlador de Dados (LGPD / GDPR)

As informações processadas localmente pelo ACL Auditor destinam-se exclusivamente a:
- Mapeamento visual e cálculo da cadeia causal de herança de permissões NTFS;
- Identificação de vulnerabilidades locais (diretórios graváveis por usuários comuns, vetores de Binary Planting / DLL Hijacking, privilégios excessivos e SIDs órfãos);
- Comparação temporal (*Diff*) entre snapshots locais para detecção de alterações ou escalada de privilégios;
- Geração local de relatórios técnicos/executivos (PDF, HTML, CSV, JSON) e roteiros de remediação auditáveis (`.ps1` e `.bat`).

**Base Legal e Controlador de Dados:** O processamento ocorre localmente sob o legítimo interesse do Usuário na proteção e governança de seus sistemas (LGPD Art. 7º, IX / GDPR Art. 6(1)(f)) e na execução do contrato de licenciamento do software (LGPD Art. 7º, V / GDPR Art. 6(1)(b)). Quando utilizado para auditar diretórios de terceiros, estações corporativas, contas de colaboradores ou SIDs no Active Directory, o cliente ou a organização usuária atua exclusivamente como **Controlador de Dados Pessoais** (LGPD Art. 5º, VI / GDPR Art. 4(7)), atuando o Software apenas como ferramenta técnica local sem qualquer acesso pelo desenvolvedor.

---

## 4. Armazenamento Local, Integridade Criptográfica e Compartilhamento

- **Armazenamento Local:** Snapshots, preferências, registro de idioma e confirmação de aceite dos termos são gravados exclusivamente no perfil local do usuário em `%LOCALAPPDATA%\ACLAuditor`.
- **Integridade Criptográfica:** O Software utiliza Windows CNG (`BCrypt`) para calcular hashes SHA-256 locais para snapshots e evidências.
- **Compartilhamento:** O Software não transmite nem comercializa dados. Qualquer exportação ou envio de relatórios a auditores ou terceiros constitui ato deliberado e exclusivo do Usuário.

---

## 5. Direitos do Usuário e Desinstalação Limpa (Art. 18 da LGPD / GDPR / Política 10.2.7)

Você mantém controle total sobre seus dados locais e pode, a qualquer momento:
- Selecionar exatamente quais unidades, pastas ou serviços auditar;
- Excluir snapshots e limpar históricos diretamente na interface;
- Remover a pasta `%LOCALAPPDATA%\ACLAuditor` manualmente;
- Exportar relatórios em formatos abertos;
- Desinstalar o Software a qualquer momento pelos Aplicativos Instalados do Windows. Para excluir dados residuais de histórico ou snapshots após a desinstalação padrão ou MSIX, remova manualmente a pasta `%LOCALAPPDATA%\ACLAuditor` (em conformidade com a Política 10.2.7 da Microsoft Store).

---

## 6. Ausência de Telemetria no Aplicativo e Diagnósticos da Plataforma Microsoft Store

O ACL Auditor opera sob rigorosa política de **Zero Telemetria Própria**. O aplicativo não contém rastreadores publicitários, não monitora hábitos de uso e não transmite *crash dumps* ou metadados auditados para servidores do autor. Logs gerados pelo programa permanecem exclusivamente locais na pasta do usuário.

**Nota de Transparência sobre a Microsoft Store (ADA Seção 9.b):** Nas edições instaladas pela Microsoft Store, a própria plataforma Microsoft/Windows poderá coletar dados agregados de relatório de falhas e telemetria de loja (*Error Reporting Data* e *App Analytics*), exclusivamente conforme as configurações de privacidade do Windows definidas pelo usuário e os termos da Microsoft (Microsoft Store App Developer Agreement, Seção 9.b), sem conceder ao autor acesso aos diretórios, contas ou arquivos auditados.

---

## 7. Operação Somente Leitura e Privacidade de Menores

- **Somente Leitura por Padrão:** O aplicativo nunca modifica permissões NTFS automaticamente. Scripts de remediação são sugestões em texto legível que exigem conferência prévia pelo administrador.
- **Menores de Idade:** O Software é uma ferramenta profissional de TI e governança, não destinada a crianças menores de 13 anos.

---

## 8. Conformidade com a Microsoft Store e Contato

Esta Política de Privacidade atende às Políticas da Microsoft Store (Seção 10.5 e Subseção 10.5.1 para pacotes Desktop Bridge / `runFullTrust`) e ao ADA (Seção 9.b).

**Contato do Desenvolvedor:**  
Fernando Nillsson Cidade  
E-mail: `linceu_lighthouse@outlook.com`  
Repositório Oficial: https://github.com/fernandoncidade/ACL_Auditor_cpp

</details>

---

## <a id="enus"></a>🇺🇸 English (US)

<details>
<summary>Click to expand / collapse the Privacy Policy in English</summary><br>

# ACL Auditor Privacy Policy

**Version:** `2026.12.1.0`  
**Last updated:** `December 1, 2026`  
**Owner / Controller Notice Contact:** Fernando Nillsson Cidade  
**Contact Email:** `linceu_lighthouse@outlook.com`  

Your privacy and the security of your corporate infrastructure data are foundational pillars of this project. This Privacy Policy explains clearly what metadata **ACL Auditor** ("Software") inspects locally and how it remains under your exclusive and unrestricted control.

By using ACL Auditor, you agree to the transparent privacy practices described in this document.

---

## 1. Fundamental Principle: Local-First Architecture and Absolute Privacy

ACL Auditor is engineered under Local Privacy and Security by Design principles. All analyses, permission scans, inheritance mappings, and effective-access computations execute **100% offline** within the memory and processor of your local machine. The application codebase does not collect, upload, or synchronize audited metadata with remote servers, cloud providers, or third parties.

---

## 2. Information Processed Locally by the Software

To fulfill its auditing functions, the Software locally inspects:

- **Filesystem Metadata and NTFS Permissions:** system paths, file and folder names, attributes, timestamps, DACLs, SACLs, ACEs, and SIDs. The Software **DOES NOT** inspect, index, or read the confidential internal contents of your audited documents or files.
- **User Account and Group Information:** local resolution of local and Active Directory domain SIDs and nested group hierarchies via native Windows NT security APIs.
- **Windows Service (SCM) Configurations and SMB Shares:** local service definitions and active SMB network shares to detect unquoted paths, writable binaries, and share-vs-NTFS discrepancies.
- **Basic Operating System Information:** solely for accurate UI rendering (Windows 11 DWM Mica, dark/light mode, display scaling, and selected language).

---

## 3. Purpose, Legal Grounds, and Data Controller Role (GDPR / LGPD)

Metadata inspected locally by ACL Auditor is used strictly to:
- Visually map and causally explain NTFS permission inheritance;
- Identify local security vulnerabilities (world-writable directories, Binary Planting / DLL Hijacking surfaces, excessive privileges, and orphaned SIDs);
- Perform temporal baseline diff comparisons locally to detect permission drift or privilege escalation;
- Export local technical/executive reports (PDF, HTML, CSV, JSON) and auditable remediation scripts (`.ps1` and `.bat`).

**Legal Grounds and Data Controller Role:** Processing takes place locally under the User's legitimate interest in safeguarding IT infrastructure (GDPR Art. 6(1)(f) / Brazilian LGPD Art. 7, IX) and performing the license agreement (GDPR Art. 6(1)(b) / LGPD Art. 7, V). When auditing third-party directories, corporate workstations, employee accounts, or Active Directory SIDs, the customer or user organization acts exclusively as the **Data Controller** (GDPR Art. 4(7) / LGPD Art. 5, VI), while the Software acts solely as an offline local tool with zero developer access.

---

## 4. Local Storage, Cryptographic Integrity, and Sharing

- **Local Storage:** Baseline snapshots, preferences, language settings, and terms acceptance records are stored strictly within the user's local profile at `%LOCALAPPDATA%\ACLAuditor`.
- **Cryptographic Integrity:** ACL Auditor leverages native Windows CNG (`BCrypt`) locally to generate SHA-256 evidence hashes.
- **Third-Party Sharing:** The Software collects, shares, monetizes, and transmits zero data. Sharing any exported report externally is an action executed solely and deliberately by the User.

---

## 5. User Rights and Clean Uninstallation (GDPR / LGPD Art. 18 / Policy 10.2.7)

You maintain full sovereignty over your local data and may at any time:
- Choose precisely which drives, folders, or services to audit;
- Clear audit history or delete captured snapshots directly in the UI;
- Manually delete `%LOCALAPPDATA%\ACLAuditor`;
- Export reports in open formats of your choice;
- Uninstall the Software anytime via Windows Installed Apps. To remove optional residual history or snapshots after a standard or MSIX uninstall, manually delete `%LOCALAPPDATA%\ACLAuditor` (Microsoft Store Policy 10.2.7).

---

## 6. Zero Application Telemetry and Microsoft Store Platform Diagnostics

ACL Auditor enforces a strict **Zero Application Telemetry** policy. The application codebase contains no analytics trackers, does not monitor usage habits, displays no advertisements, and transmits no crash dumps or audited metadata to developer-controlled servers. Any local diagnostic logs remain strictly inside the user's local data directory.

**Microsoft Store Platform Transparency Notice (ADA Section 9.b):** For packages distributed via the Microsoft Store, Microsoft/Windows may collect optional aggregated Error Reporting Data and App Analytics strictly subject to the User's Windows privacy settings and Microsoft's terms (Microsoft Store App Developer Agreement, Section 9.b), without granting the developer access to audited files, paths, or accounts.

---

## 7. Read-Only Default and Children's Privacy

- **Read-Only Mode:** The application never silently or automatically alters filesystem permissions. Remediation scripts are plain-text suggestions requiring preliminary inspection and execution by a qualified administrator.
- **Children's Privacy:** ACL Auditor is a specialized IT governance tool intended for IT professionals and organizations, not directed at children under age 13.

---

## 8. Microsoft Store Compliance and Contact

This Privacy Policy satisfies Microsoft Store Policies (Section 10.5 and Subsection 10.5.1 for Desktop Bridge / `runFullTrust` applications) and ADA (Section 9.b).

**Developer Contact:**  
Fernando Nillsson Cidade  
Email: `linceu_lighthouse@outlook.com`  
Official Repository: https://github.com/fernandoncidade/ACL_Auditor_cpp

</details>
