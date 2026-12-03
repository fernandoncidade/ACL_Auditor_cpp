# Política de Segurança / Security Policy — ACL Auditor

<p align="center">
  <b>Selecione o idioma / Select language:</b><br>
  <a href="#ptbr">🇧🇷 Português (BR)</a> | <a href="#enus">🇺🇸 English (US)</a>
</p>

---

## <a id="ptbr"></a>🇧🇷 Português (BR)

<details>
<summary>Clique para expandir / recolher a política em português</summary><br>

# Política de Segurança

**Versão:** `2026.12.1.0`  
**Data:** `1 de dezembro de 2026`  
**Autor:** Fernando Nillsson Cidade  

## 1. Versões com Suporte Oficial

Atualizações e correções de segurança são fornecidas para os releases mais recentes:

| Versão | Suportada |
|:---:|:---:|
| `v2026.12.x` | :white_check_mark: |
| `< v2026.12` | :x: |

---

## 2. Reportando uma Vulnerabilidade

Levamos a segurança e a integridade do **ACL Auditor** muito a sério.

Se você identificou uma potencial vulnerabilidade de segurança (como falha no cálculo de acesso efetivo, estouro de buffer, injeção na geração de scripts ou alteração involuntária de permissões em disco):

1. **NÃO divulgue publicamente a vulnerabilidade através de issues ou discussões abertas.**
2. Submeta o reporte de forma privada através do recurso **GitHub Security Advisories** na aba [Security](https://github.com/fernandoncidade/ACL_Auditor_cpp/security/advisories/new) do repositório ou contate o mantenedor diretamente via e-mail (`linceu_lighthouse@outlook.com`).
3. Por favor, inclua em seu relato:
   - Descrição detalhada da vulnerabilidade;
   - Passo a passo para reprodução, comandos PowerShell ou amostras de SDDL;
   - Vetor de ataque e impacto potencial estimado;
   - Sugestões de correção ou mitigação, caso possua.

### Prazos e Processo de Resposta
- O mantenedor envidará os melhores esforços para analisar e confirmar o recebimento de reportes de vulnerabilidade em tempo hábil, considerando a natureza estritamente voluntária e educacional da manutenção do projeto.
- Realizaremos uma avaliação técnica inicial e estimaremos o prazo de correção.
- Após a correção, um patch de segurança será publicado e os créditos devidamente atribuídos em coordenação com o pesquisador.

---

## 3. Compromissos Arquiteturais de Segurança

- **100% Autônomo, Local e Offline:** A aplicação jamais envia caminhos de arquivos, nomes de usuários, SIDs ou vulnerabilidades encontradas através da rede.
- **Uso Exclusivamente em Sistemas Autorizados:** A GUI (`ACLAuditor.exe`) e a CLI (`acl-auditor-cli.exe`) destinam-se unicamente a sistemas próprios ou formalmente autorizados (Lei nº 12.737/2012, Art. 154-A do CP e CFAA).
- **Garantia Estrita de Somente Leitura:** Varreduras e auditorias não modificam descritores de segurança, permissões NTFS ou o estado do sistema.
- **Remediação Auxiliar Não-Destrutiva:** Scripts gerados têm caráter exclusivamente auxiliar e exigem conferência prévia, homologação e backup completo independente antes de execução em produção, além do backup `/save` e rotina `/restore`.

</details>

---

## <a id="enus"></a>🇺🇸 English (US)

<details>
<summary>Click to expand / collapse the policy in English</summary><br>

# Security Policy

**Version:** `2026.12.1.0`  
**Date:** `December 1, 2026`  
**Author:** Fernando Nillsson Cidade  

## 1. Supported Versions

Security updates are provided for the latest releases:

| Version | Supported |
|:---:|:---:|
| `v2026.12.x` | :white_check_mark: |
| `< v2026.12` | :x: |

---

## 2. Reporting a Vulnerability

We take the security and integrity of **ACL Auditor** very seriously.

If you believe you have discovered a security vulnerability in ACL Auditor (such as an incorrect effective-access calculation, buffer overflow, injection in script generation, or unintended modification of file permissions):

1. **Do NOT report security vulnerabilities through public GitHub issues or discussions.**
2. Report the vulnerability privately via **GitHub Security Advisory** under the repository's [Security tab](https://github.com/fernandoncidade/ACL_Auditor_cpp/security/advisories/new) or contact the maintainer directly via email (`linceu_lighthouse@outlook.com`).
3. Please include:
   - A detailed description of the vulnerability.
   - Exact steps to reproduce, sample files, or PowerShell / SDDL test cases.
   - The potential impact and attack vector.
   - Any suggested mitigations or patches.

### Response Time & Process
- The maintainer will make best efforts to acknowledge receipt and evaluate vulnerability reports in a timely manner, given the voluntary and educational nature of project maintenance.
- We will provide an initial assessment and estimated remediation timeline.
- Once fixed, a security release will be tagged and public disclosure coordinated with the reporter.

---

## 3. Core Architectural Security Commitments

- **100% Local-First & Offline:** The application never transmits audited files, SIDs, usernames, or vulnerability findings over the network.
- **Authorized Systems Only:** Both GUI (`ACLAuditor.exe`) and CLI (`acl-auditor-cli.exe`) are authorized strictly for owned or formally authorized environments (Brazilian Law No. 12,737/2012 / Penal Code Art. 154-A and U.S. CFAA).
- **Read-Only Guarantee:** Audits and scans do not modify file descriptors, DACLs, or system state.
- **Advisory Non-Destructive Remediation:** Generated scripts are strictly advisory and require administrator staging review and an independent complete backup before production execution, in addition to `/save` and `/restore` routines.

</details>
