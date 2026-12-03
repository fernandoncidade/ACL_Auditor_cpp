// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (c) 2025-2026 Fernando Nillsson Cidade

#pragma once

#include <QDialog>
#include <QPalette>
#include <QString>

class QCheckBox;
class QComboBox;
class QFrame;
class QLabel;
class QPushButton;
class QShowEvent;
class QTabWidget;
class QTextBrowser;

namespace AclAuditor::UI {

/**
 * @brief Diálogo modal de boas-vindas e aceite expresso (Clickwrap) na primeira execução.
 * Apresenta resumo executivo dos termos de uso autorizado, arquitetura somente leitura,
 * natureza auxiliar dos scripts de remediação, Política de Privacidade e EULA completo.
 */
class LegalAcceptanceDialog : public QDialog {
    Q_OBJECT

public:
    explicit LegalAcceptanceDialog(QWidget* parent = nullptr);
    ~LegalAcceptanceDialog() override = default;

    static QString currentTermsVersion();
    static QString acceptanceFilePath();
    static bool hasAcceptedCurrentTerms();
    static bool saveAcceptance(const QString& version = currentTermsVersion());
    static bool ensureAccepted(QWidget* parent = nullptr);

    void retranslateUi(const QString& idioma = QString());

    QCheckBox* acceptCheckBox() const { return m_acceptCheckBox; }
    QPushButton* acceptButton() const { return m_acceptBtn; }
    QPushButton* declineButton() const { return m_declineBtn; }
    QTabWidget* tabWidget() const { return m_tabWidget; }

public slots:
    void applyTheme(bool isDark);
    void onIdiomaAlterado(const QString& idioma);

protected:
    void changeEvent(QEvent* event) override;
    void showEvent(QShowEvent* event) override;

private:
    void setupUi();
    void carregarDocumentos(const QString& idioma);
    void configurarBrowser(QTextBrowser* browser);
    void aplicarTextoBrowser(QTextBrowser* browser, const QString& texto, bool isDark, const QPalette& pal);
    void atualizarLinkRodape(bool isDark);
    QString renderizarDocumentoHtml(const QString& plainText, const QPalette& pal);

    QLabel* m_titleLabel{nullptr};
    QLabel* m_subtitleLabel{nullptr};
    QLabel* m_versionLabel{nullptr};
    QLabel* m_languageLabel{nullptr};
    QComboBox* m_languageCombo{nullptr};

    QFrame* m_summaryFrame{nullptr};
    QLabel* m_summaryTitleLabel{nullptr};
    QLabel* m_summaryBodyLabel{nullptr};

    QTabWidget* m_tabWidget{nullptr};
    QTextBrowser* m_browserEula{nullptr};
    QTextBrowser* m_browserPrivacy{nullptr};

    QFrame* m_consentFrame{nullptr};
    QCheckBox* m_acceptCheckBox{nullptr};
    QLabel* m_siteLabel{nullptr};
    QPushButton* m_declineBtn{nullptr};
    QPushButton* m_acceptBtn{nullptr};

    QString m_textEula;
    QString m_textPrivacy;
    bool m_isDark{false};
};

} // namespace AclAuditor::UI
