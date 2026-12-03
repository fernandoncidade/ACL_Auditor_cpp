// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (c) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QWidget>
#include <QString>

namespace AclAuditor::UI {

class Win32DwmHelper {
public:
    static bool isSystemDarkMode();
    static void applyTitleBarTheme(QWidget* widget, bool isDark);
    static void applyMicaAndDarkMode(QWidget* widget);
    static QString getProcessMemoryUsageString();
};

} // namespace AclAuditor::UI
