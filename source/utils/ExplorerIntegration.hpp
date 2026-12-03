// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (c) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QString>

namespace AclAuditor::Utils {

class ExplorerIntegration {
public:
    static bool isContextMenuRegistered();
    static bool registerContextMenu();
    static bool unregisterContextMenu();
};

} // namespace AclAuditor::Utils
