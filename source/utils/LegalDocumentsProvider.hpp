// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (c) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QString>

namespace AclAuditor::Utils {

enum class LegalDocumentKind {
    About,
    History,
    Eula,
    Clc,
    Copyright,
    Notices,
    Privacy,
    Release
};

struct LoadedLegalDocument {
    QString content;
    bool isFallback{false};
};

class LegalDocumentsProvider {
public:
    static LoadedLegalDocument loadDocument(
        LegalDocumentKind kind,
        const QString& idioma,
        const QString& customAssetsDir = QString());

    static QString fallbackDocument(LegalDocumentKind kind, const QString& idioma);
};

} // namespace AclAuditor::Utils
