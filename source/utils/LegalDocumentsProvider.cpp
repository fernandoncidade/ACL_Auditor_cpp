// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (c) 2025-2026 Fernando Nillsson Cidade

#include "LegalDocumentsProvider.hpp"
#include "ApplicationPathUtils.hpp"

#include <QDir>
#include <QFile>
#include <QStringList>

namespace AclAuditor::Utils {
namespace {

QStringList candidateFilesForKind(LegalDocumentKind kind, bool isEn) {
    switch (kind) {
    case LegalDocumentKind::About:
        return isEn
            ? QStringList{QStringLiteral("ABOUT/ABOUT_en_US.txt"), QStringLiteral("ABOUT/ABOUT.txt")}
            : QStringList{QStringLiteral("ABOUT/ABOUT_pt_BR.txt"), QStringLiteral("ABOUT/ABOUT.txt")};
    case LegalDocumentKind::History:
        return isEn
            ? QStringList{QStringLiteral("ABOUT/History_APP_en_US.txt"), QStringLiteral("ABOUT/History_APP.txt")}
            : QStringList{QStringLiteral("ABOUT/History_APP_pt_BR.txt"), QStringLiteral("ABOUT/History_APP.txt")};
    case LegalDocumentKind::Eula:
        return isEn
            ? QStringList{QStringLiteral("EULA/EULA_en_US.txt")}
            : QStringList{QStringLiteral("EULA/EULA_pt_BR.txt")};
    case LegalDocumentKind::Clc:
        return isEn
            ? QStringList{QStringLiteral("CLC/CLC_en_US.txt")}
            : QStringList{QStringLiteral("CLC/CLC_pt_BR.txt")};
    case LegalDocumentKind::Copyright:
        return isEn
            ? QStringList{QStringLiteral("COPYRIGHT/COPYRIGHT_en_US.txt"),
                          QStringLiteral("COPYRIGHT/COPYRIGHT AND TRADEMARK NOTICE_en_US.txt")}
            : QStringList{QStringLiteral("COPYRIGHT/COPYRIGHT_pt_BR.txt"),
                          QStringLiteral("COPYRIGHT/AVISO DE COPYRIGHT E MARCA REGISTRADA_pt_BR.txt")};
    case LegalDocumentKind::Notices:
        return isEn
            ? QStringList{QStringLiteral("NOTICES/NOTICE_en_US.txt"), QStringLiteral("NOTICES/NOTICE.txt")}
            : QStringList{QStringLiteral("NOTICES/NOTICE_pt_BR.txt"), QStringLiteral("NOTICES/NOTICE.txt")};
    case LegalDocumentKind::Privacy:
        return isEn
            ? QStringList{QStringLiteral("PRIVACY_POLICY/Privacy_Policy_en_US.txt"),
                          QStringLiteral("PRIVACY_POLICY/Privacy_Policy.txt")}
            : QStringList{QStringLiteral("PRIVACY_POLICY/Privacy_Policy_pt_BR.txt"),
                          QStringLiteral("PRIVACY_POLICY/Privacy_Policy.txt")};
    case LegalDocumentKind::Release:
        return isEn
            ? QStringList{QStringLiteral("RELEASE/RELEASE NOTES_en_US.txt"),
                          QStringLiteral("RELEASE/RELEASE_NOTES.txt")}
            : QStringList{QStringLiteral("RELEASE/RELEASE NOTES_pt_BR.txt"),
                          QStringLiteral("RELEASE/RELEASE_NOTES.txt")};
    }
    return {};
}

QString readTextFileUtf8(const QString& fullPath) {
    if (!QFile::exists(fullPath)) {
        return QString();
    }
    QFile file(fullPath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return QString();
    }
    return QString::fromUtf8(file.readAll());
}

} // namespace

LoadedLegalDocument LegalDocumentsProvider::loadDocument(
    LegalDocumentKind kind,
    const QString& idioma,
    const QString& customAssetsDir) {
    const bool isEn = idioma.startsWith(QStringLiteral("en"), Qt::CaseInsensitive);
    const QString assetsDir = customAssetsDir.isEmpty()
        ? ApplicationPathUtils::getAssetsDirPath()
        : customAssetsDir;

    if (!assetsDir.isEmpty() && QDir(assetsDir).exists()) {
        const QStringList candidates = candidateFilesForKind(kind, isEn);
        for (const QString& relPath : candidates) {
            const QString content = readTextFileUtf8(QDir(assetsDir).filePath(relPath));
            if (!content.trimmed().isEmpty()) {
                return LoadedLegalDocument{content, false};
            }
        }
    }

    return LoadedLegalDocument{fallbackDocument(kind, idioma), true};
}

QString LegalDocumentsProvider::fallbackDocument(LegalDocumentKind kind, const QString& idioma) {
    const bool isEn = idioma.startsWith(QStringLiteral("en"), Qt::CaseInsensitive);

    if (isEn) {
        switch (kind) {
        case LegalDocumentKind::About:
            return QStringLiteral(
                "COMMUNITY / INDEPENDENT OPEN-SOURCE BUILD NOTICE\n\n"
                "This binary was compiled independently from open-source C++23 / Qt 6.12.0 code "
                "licensed under GNU Affero General Public License v3.0 only (GNU AGPL-3.0-only), "
                "separate from the author's official packaged Microsoft Store release.\n\n"
                "Operational Guarantees:\n"
                "- Strictly read-only NTFS, SCM service, and SMB share inspection.\n"
                "- Authorized systems only: do not scan third-party systems without documented permission.\n"
                "- Remediation scripts (.ps1 / .bat) are strictly advisory; review in staging and create an "
                "independent backup prior to execution.\n"
                "- Local-First operation with zero telemetry.");
        case LegalDocumentKind::History:
            return QStringLiteral(
                "COMMUNITY BUILD — PROJECT OVERVIEW\n\n"
                "Reserved institutional project history texts are omitted in this independent build. "
                "This executable derives from the open-source NTFS & SMB permission auditing engine "
                "released under GNU AGPL-3.0-only.");
        case LegalDocumentKind::Eula:
            return QStringLiteral(
                "INDEPENDENT OPEN-SOURCE BUILD TERMS (GNU AGPL-3.0-only)\n\n"
                "This build is distributed independently under the GNU Affero General Public License "
                "v3.0 only (GNU AGPL-3.0-only), not under the official Microsoft Store EULA.\n\n"
                "1. NO WARRANTY: This open-source build is provided WITHOUT WARRANTY to the extent permitted by law.\n"
                "2. AUTHORIZED USE ONLY: Use this utility strictly on systems and shares you own or have "
                "documented formal authorization to inspect.\n"
                "3. ADVISORY REMEDIATION SCRIPTS: Generated PowerShell and icacls scripts are advisory only; "
                "staging validation and independent backups are the operator's sole responsibility.\n"
                "4. THIRD-PARTY LIBRARIES: Dynamically links Qt 6.12.0 under GNU LGPL v3 (Section 4 preserved) "
                "and uses SQLite in the Public Domain.");
        case LegalDocumentKind::Clc:
            return QStringLiteral(
                "COMMUNITY BUILD — LICENSING NOTE\n\n"
                "The open-source codebase is governed by GNU AGPL-3.0-only. "
                "This independent community build is maintained by its own distributor under AGPL-3.0-only "
                "and does not represent an official commercial Microsoft Store package.");
        case LegalDocumentKind::Copyright:
            return QStringLiteral(
                "OPEN-SOURCE CODE LICENSE & COPYRIGHT NOTICE\n\n"
                "Source Code License: GNU Affero General Public License v3.0 only (GNU AGPL-3.0-only).\n"
                "Copyright (C) 2025-2026 Fernando Nillsson Cidade and contributors.\n\n"
                "Reserved institutional branding and documentation files are omitted in this neutral community fallback. "
                "Distributors of independent forks must apply their own visual identity and attribution notices "
                "in accordance with GNU AGPL-3.0-only Section 7.");
        case LegalDocumentKind::Notices:
            return QStringLiteral(
                "THIRD-PARTY SOFTWARE NOTICES (COMMUNITY BUILD)\n\n"
                "- Qt 6.12.0 (Core, Gui, Widgets, Sql, PrintSupport): GNU Lesser General Public License v3 (LGPLv3). "
                "Users are free to modify, replace, relink, and debug modified Qt libraries per LGPLv3 Section 4.\n"
                "- SQLite3: Dedicated to the Public Domain.\n"
                "- Windows SDK APIs (advapi32, authz, netapi32, bcrypt, dwmapi): Invoked strictly read-only.");
        case LegalDocumentKind::Privacy:
            return QStringLiteral(
                "LOCAL-FIRST PRIVACY NOTICE (COMMUNITY BUILD)\n\n"
                "- All filesystem ACL, service, and SMB audits execute 100% locally and offline.\n"
                "- Persistent snapshots and settings are saved only under %LOCALAPPDATA%.\n"
                "- The open-source engine contains zero telemetry, zero ads, and zero cloud transmission.\n"
                "- Organizations auditing third-party/employee SIDs act as Data Controller under applicable law.");
        case LegalDocumentKind::Release:
            return QStringLiteral(
                "COMMUNITY BUILD RELEASE INFORMATION\n\n"
                "Reserved official release notes are omitted in this independent build. "
                "Refer to the distributor's own changelog and source commit history under GNU AGPL-3.0-only.");
        }
    }

    switch (kind) {
    case LegalDocumentKind::About:
        return QStringLiteral(
            "AVISO DE COMPILAÇÃO COMUNITÁRIA / CÓDIGO ABERTO INDEPENDENTE\n\n"
            "Este binário foi compilado de forma independente a partir do código aberto em C++23 / Qt 6.12.0 "
            "licenciado sob GNU Affero General Public License v3.0 apenas (GNU AGPL-3.0-only), "
            "distinto do pacote oficial distribuído pelo autor na Microsoft Store.\n\n"
            "Garantias Operacionais:\n"
            "- Inspeção estritamente somente leitura de NTFS, serviços SCM e compartilhamentos SMB.\n"
            "- Uso exclusivo em sistemas próprios ou formalmente autorizados.\n"
            "- Scripts de remediação (.ps1 / .bat) têm caráter exclusivamente auxiliar; revise em homologação "
            "e realize backup completo independente antes de executar.\n"
            "- Arquitetura Local-First com zero telemetria.");
    case LegalDocumentKind::History:
        return QStringLiteral(
            "COMPILAÇÃO COMUNITÁRIA — VISÃO GERAL\n\n"
            "Os textos institucionais reservados da história do projeto foram omitidos nesta compilação independente. "
            "Este executável deriva do motor aberto de auditoria NTFS e SMB sob GNU AGPL-3.0-only.");
    case LegalDocumentKind::Eula:
        return QStringLiteral(
            "TERMOS DE COMPILAÇÃO INDEPENDENTE DE CÓDIGO ABERTO (GNU AGPL-3.0-only)\n\n"
            "Esta compilação é distribuída de forma independente sob a licença GNU Affero General Public License "
            "v3.0 apenas (GNU AGPL-3.0-only), não configurando a edição comercial oficial da Microsoft Store.\n\n"
            "1. SEM GARANTIAS: Fornecido sem garantias contratuais adicionais além das imperativas por lei.\n"
            "2. USO AUTORIZADO: Utilize estritamente em sistemas e redes de sua propriedade ou com autorização formal.\n"
            "3. SCRIPTS DE REMEDIAÇÃO: Os scripts PowerShell e icacls gerados são auxiliares; revisão em homologação "
            "e backup prévio independente são deveres exclusivos do operador.\n"
            "4. TERCEIROS: Vinculação dinâmica ao Qt 6.12.0 sob GNU LGPL v3 (Seção 4 preservada) e SQLite em Domínio Público.");
    case LegalDocumentKind::Clc:
        return QStringLiteral(
            "COMPILAÇÃO COMUNITÁRIA — NOTA DE LICENCIAMENTO\n\n"
            "O código-fonte aberto rege-se pela GNU AGPL-3.0-only. "
            "Esta compilação comunitária independente é mantida por seu respectivo distribuidor e não representa "
            "o pacote comercial oficial da Microsoft Store.");
    case LegalDocumentKind::Copyright:
        return QStringLiteral(
            "AVISO DE LICENÇA DE CÓDIGO ABERTO E COPYRIGHT\n\n"
            "Licença do Código-Fonte: GNU Affero General Public License v3.0 apenas (GNU AGPL-3.0-only).\n"
            "Copyright (C) 2025-2026 Fernando Nillsson Cidade e colaboradores.\n\n"
            "Materiais institucionais e sinais distintivos reservados foram omitidos neste modelo neutro comunitário. "
            "Distribuidores de forks independentes devem aplicar sua própria identidade visual e avisos adequados "
            "nos termos da Seção 7 da GNU AGPL-3.0-only.");
    case LegalDocumentKind::Notices:
        return QStringLiteral(
            "AVISOS DE COMPONENTES DE TERCEIROS (COMPILAÇÃO COMUNITÁRIA)\n\n"
            "- Qt 6.12.0 (Core, Gui, Widgets, Sql, PrintSupport): GNU Lesser General Public License v3 (LGPLv3). "
            "Fica assegurado o direito de modificar, substituir, relinkar e depurar bibliotecas Qt modificadas nos termos da Seção 4 da LGPLv3.\n"
            "- SQLite3: Dedicado ao Domínio Público.\n"
            "- APIs nativas do Windows SDK (advapi32, authz, netapi32, bcrypt, dwmapi): Invocadas em modo somente leitura.");
    case LegalDocumentKind::Privacy:
        return QStringLiteral(
            "AVISO DE PRIVACIDADE LOCAL-FIRST (COMPILAÇÃO COMUNITÁRIA)\n\n"
            "- Todas as auditorias NTFS, de serviços e SMB ocorrem 100% localmente e offline.\n"
            "- Snapshots e preferências são gravados apenas em %LOCALAPPDATA%.\n"
            "- O motor aberto não contém telemetria, anúncios nem envio externo de dados.\n"
            "- Organizações que auditam SIDs corporativos ou de terceiros atuam como Controladoras nos termos da LGPD/GDPR.");
    case LegalDocumentKind::Release:
        return QStringLiteral(
            "INFORMAÇÕES DA VERSÃO (COMPILAÇÃO COMUNITÁRIA)\n\n"
            "As notas de lançamento institucionais reservadas foram omitidas nesta compilação independente. "
            "Consulte o histórico de alterações do respectivo distribuidor sob a GNU AGPL-3.0-only.");
    }

    return QString();
}

} // namespace AclAuditor::Utils
