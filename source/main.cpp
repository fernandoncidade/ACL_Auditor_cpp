// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (c) 2025-2026 Fernando Nillsson Cidade

#include "ui/MainWindow.hpp"
#include "ui/LegalAcceptanceDialog.hpp"
#include "ui/ThemeManager.hpp"
#include "utils/ApplicationPathUtils.hpp"
#include "utils/LogManager.hpp"
#include "language/GerenciadorTraducao.hpp"

#include <QApplication>
#include <QIcon>
#include <QDir>

#if defined(Q_OS_WIN)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <shobjidl.h>
#endif

int main(int argc, char* argv[]) {
#if defined(Q_OS_WIN)
    SetCurrentProcessExplicitAppUserModelID(L"ACLAuditor.NTFS.Security.v1");
#endif

    QApplication::setHighDpiScaleFactorRoundingPolicy(Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);

    QApplication app(argc, argv);
    app.setApplicationName(QStringLiteral("ACLAuditor"));
app.setApplicationVersion(QStringLiteral("2026.12.1.0"));
    app.setOrganizationName(QStringLiteral("ACLAuditor"));

    AclAuditor::Utils::LogManager::configure_logging();
    AclAuditor::Utils::LogManager::info(QStringLiteral("=== Iniciando ACL Auditor v2026.12.1.0 ==="));

    const QIcon appIcon = AclAuditor::Utils::ApplicationPathUtils::getAppIcon();
    if (!appIcon.isNull()) {
        app.setWindowIcon(appIcon);
    }

    // Initialize translation manager
    AclAuditor::Language::GerenciadorTraducao::instance().inicializar();

    // Initialize dynamic theme manager early so startup dialogs inherit the OS/app palette and live theme updates
    AclAuditor::UI::ThemeManager::instance().initialize(nullptr);

    bool acceptTermsByCli = qEnvironmentVariable("ACL_AUDITOR_ACCEPT_TERMS") == QStringLiteral("1");
    QString initialDir;
    for (int i = 1; i < argc; ++i) {
        const QString arg = QString::fromLocal8Bit(argv[i]);
        if (arg == QStringLiteral("--accept-terms")) {
            acceptTermsByCli = true;
        } else if (initialDir.isEmpty() && !arg.startsWith(QLatin1Char('-'))) {
            initialDir = arg;
        }
    }

    if (acceptTermsByCli) {
        AclAuditor::UI::LegalAcceptanceDialog::saveAcceptance();
    } else if (!AclAuditor::UI::LegalAcceptanceDialog::ensureAccepted()) {
        AclAuditor::Utils::LogManager::info(QStringLiteral("Termos de uso recusados pelo usuário. Encerrando aplicação."));
        return 0;
    }

    AclAuditor::UI::MainWindow mainWindow;
    mainWindow.show();

    // Initialize dynamic theme manager
    AclAuditor::UI::ThemeManager::instance().initialize(&mainWindow);

    // If a folder path was provided in command line (e.g. from Windows Explorer context menu)
    if (!initialDir.isEmpty() && QDir(initialDir).exists()) {
        mainWindow.openPathForAudit(initialDir);
    }

    return app.exec();
}
