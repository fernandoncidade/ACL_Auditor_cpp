// SPDX-License-Identifier: AGPL-3.0-only
// Copyright (c) 2025-2026 Fernando Nillsson Cidade

#include "LegalAcceptanceDialog.hpp"
#include "../language/GerenciadorTraducao.hpp"
#include "../utils/ApplicationPathUtils.hpp"
#include "../utils/LegalDocumentsProvider.hpp"
#include "ThemeManager.hpp"
#include "Win32DwmHelper.hpp"

#include <QCheckBox>
#include <QColor>
#include <QComboBox>
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QEvent>
#include <QFile>
#include <QFileInfo>
#include <QFrame>
#include <QHBoxLayout>
#include <QIcon>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QPaintEvent>
#include <QPainter>
#include <QPainterPath>
#include <QPen>
#include <QPushButton>
#include <QRegularExpression>
#include <QResizeEvent>
#include <QScrollBar>
#include <QShowEvent>
#include <QSignalBlocker>
#include <QStandardPaths>
#include <QTabWidget>
#include <QTextBrowser>
#include <QTextDocument>
#include <QVBoxLayout>

namespace AclAuditor::UI {
namespace {

QString renderClickableDocumentBody(const QString& text) {
    if (text.isEmpty()) {
        return QStringLiteral("<p><i>%1</i></p>")
            .arg(Language::GerenciadorTraducao::trText("Informação não disponível.").toHtmlEscaped());
    }

    static const QRegularExpression urlRegex(QStringLiteral(R"(https?://[^\s<>"']+)"));

    QString html;
    int lastPos = 0;
    auto matchIt = urlRegex.globalMatch(text);
    while (matchIt.hasNext()) {
        auto match = matchIt.next();
        html += text.mid(lastPos, match.capturedStart() - lastPos).toHtmlEscaped();
        const QString url = match.captured(0);
        html += QStringLiteral("<a href=\"") + url.toHtmlEscaped() + QStringLiteral("\">")
            + url.toHtmlEscaped() + QStringLiteral("</a>");
        lastPos = match.capturedEnd();
    }
    html += text.mid(lastPos).toHtmlEscaped();

    return QStringLiteral(
        "<div style=\"white-space: pre-wrap; font-family: 'Segoe UI', Tahoma, sans-serif; "
        "font-size: 10pt; line-height: 1.5;\">") + html + QStringLiteral("</div>");
}

class ThemedCheckBox final : public QCheckBox {
public:
    explicit ThemedCheckBox(QWidget* parent = nullptr)
        : QCheckBox(parent) {
        setAttribute(Qt::WA_Hover, true);
        setMouseTracking(true);
        setAutoFillBackground(false);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Minimum);
    }

    void setDarkMode(bool isDark) {
        m_isDark = isDark;
        setProperty("darkTheme", isDark);

        QPalette p = palette();
        const QColor textCol = isDark ? QColor(QStringLiteral("#f0f2f5"))
                                      : QColor(QStringLiteral("#0f172a"));
        p.setColor(QPalette::WindowText, textCol);
        p.setColor(QPalette::Text, textCol);
        p.setColor(QPalette::ButtonText, textCol);
        setPalette(p);
        update();
    }

    bool hasHeightForWidth() const override {
        return true;
    }

    int heightForWidth(int width) const override {
        const int availWidth = qMax(120, width - kBoxSize - kSpacing - 4);
        const QRect br = fontMetrics().boundingRect(
            QRect(0, 0, availWidth, 10000),
            Qt::AlignLeft | Qt::AlignVCenter | Qt::TextWordWrap,
            text());
        return qMax(kBoxSize, br.height()) + kPaddingV * 2;
    }

    QSize sizeHint() const override {
        const int w = width() > 0 ? width() : 680;
        return QSize(w, heightForWidth(w));
    }

    QSize minimumSizeHint() const override {
        return QSize(240, heightForWidth(240));
    }

protected:
    void resizeEvent(QResizeEvent* event) override {
        QCheckBox::resizeEvent(event);
        updateGeometry();
    }

    bool hitButton(const QPoint& pos) const override {
        return rect().contains(pos);
    }

    bool event(QEvent* e) override {
        switch (e->type()) {
        case QEvent::HoverEnter:
        case QEvent::HoverMove:
            if (!m_hovered) {
                m_hovered = true;
                update();
            }
            break;
        case QEvent::HoverLeave:
        case QEvent::Leave:
            if (m_hovered) {
                m_hovered = false;
                update();
            }
            break;
        default:
            break;
        }
        return QCheckBox::event(e);
    }

    void paintEvent(QPaintEvent*) override {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing, true);
        painter.setRenderHint(QPainter::TextAntialiasing, true);

        const QRectF r = rect();
        const qreal boxY = (r.height() - kBoxSize) * 0.5;
        const QRectF boxRect(2.0, boxY, kBoxSize, kBoxSize);

        const bool checked = isChecked();
        const bool pressed = isDown();
        const bool hovered = m_hovered || underMouse();

        QColor fillColor;
        QColor borderColor;
        if (checked) {
            if (m_isDark) {
                fillColor = pressed ? QColor(QStringLiteral("#0063b1"))
                                    : (hovered ? QColor(QStringLiteral("#1a88e1"))
                                               : QColor(QStringLiteral("#0078d7")));
            } else {
                fillColor = pressed ? QColor(QStringLiteral("#0052a3"))
                                    : (hovered ? QColor(QStringLiteral("#0073e6"))
                                               : QColor(QStringLiteral("#0066cc")));
            }
            borderColor = fillColor;
        } else {
            if (m_isDark) {
                fillColor = pressed ? QColor(QStringLiteral("#1e293b"))
                                    : (hovered ? QColor(QStringLiteral("#252c38"))
                                               : QColor(QStringLiteral("#18191b")));
                borderColor = pressed ? QColor(QStringLiteral("#0078d7"))
                                      : (hovered ? QColor(QStringLiteral("#38bdf8"))
                                                 : QColor(QStringLiteral("#64748b")));
            } else {
                fillColor = pressed ? QColor(QStringLiteral("#e0f2fe"))
                                    : (hovered ? QColor(QStringLiteral("#f0f9ff"))
                                               : QColor(QStringLiteral("#ffffff")));
                borderColor = pressed ? QColor(QStringLiteral("#0052a3"))
                                      : (hovered ? QColor(QStringLiteral("#0066cc"))
                                                 : QColor(QStringLiteral("#64748b")));
            }
        }

        painter.setPen(QPen(borderColor, 1.5));
        painter.setBrush(fillColor);
        painter.drawRoundedRect(boxRect, 4.0, 4.0);

        if (hasFocus()) {
            const QColor focusColor = m_isDark ? QColor(QStringLiteral("#38bdf8"))
                                               : QColor(QStringLiteral("#0066cc"));
            painter.setPen(QPen(focusColor, 1.25));
            painter.setBrush(Qt::NoBrush);
            painter.drawRoundedRect(boxRect.adjusted(-1.5, -1.5, 1.5, 1.5), 5.0, 5.0);
        }

        if (checked) {
            QPainterPath checkPath;
            checkPath.moveTo(boxRect.left() + kBoxSize * 0.24, boxRect.top() + kBoxSize * 0.53);
            checkPath.lineTo(boxRect.left() + kBoxSize * 0.43, boxRect.top() + kBoxSize * 0.72);
            checkPath.lineTo(boxRect.left() + kBoxSize * 0.78, boxRect.top() + kBoxSize * 0.30);

            painter.setPen(QPen(QColor(QStringLiteral("#ffffff")), 2.1, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            painter.setBrush(Qt::NoBrush);
            painter.drawPath(checkPath);
        }

        const QColor textColor = m_isDark ? QColor(QStringLiteral("#f0f2f5"))
                                          : QColor(QStringLiteral("#0f172a"));
        painter.setPen(textColor);
        painter.setFont(font());
        const QRect textRect(kBoxSize + kSpacing, 0, qMax(1, width() - kBoxSize - kSpacing), height());
        painter.drawText(textRect, Qt::AlignLeft | Qt::AlignVCenter | Qt::TextWordWrap, text());
    }

private:
    static constexpr int kBoxSize = 18;
    static constexpr int kSpacing = 10;
    static constexpr int kPaddingV = 4;

    bool m_isDark{false};
    bool m_hovered{false};
};

} // namespace

QString LegalAcceptanceDialog::currentTermsVersion() {
    const QString appVer = QCoreApplication::applicationVersion().trimmed();
    return appVer.isEmpty() ? QStringLiteral("2026.12.1.0") : appVer;
}

QString LegalAcceptanceDialog::acceptanceFilePath() {
    QString configDir = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
    if (configDir.isEmpty()) {
        configDir = QDir::homePath() + QStringLiteral("/.ACLAuditor");
    }
    return configDir + QStringLiteral("/legal_acceptance.json");
}

bool LegalAcceptanceDialog::hasAcceptedCurrentTerms() {
    const QString path = acceptanceFilePath();
    if (!QFile::exists(path)) {
        return false;
    }

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }

    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (!doc.isObject()) {
        return false;
    }

    const QJsonObject obj = doc.object();
    return obj.value(QStringLiteral("accepted")).toBool(false)
        && obj.value(QStringLiteral("termsVersion")).toString() == currentTermsVersion();
}

bool LegalAcceptanceDialog::saveAcceptance(const QString& version) {
    const QString filePath = acceptanceFilePath();
    const QString dirPath = QFileInfo(filePath).absolutePath();
    if (!QDir().mkpath(dirPath)) {
        return false;
    }

    QFile file(filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return false;
    }

    QJsonObject obj;
    obj[QStringLiteral("accepted")] = true;
    obj[QStringLiteral("termsVersion")] = version;
    obj[QStringLiteral("acceptedAtUtc")] = QDateTime::currentDateTimeUtc().toString(Qt::ISODate);

    const qint64 written = file.write(QJsonDocument(obj).toJson(QJsonDocument::Indented));
    file.close();
    return written > 0;
}

bool LegalAcceptanceDialog::ensureAccepted(QWidget* parent) {
    if (hasAcceptedCurrentTerms()) {
        return true;
    }

    LegalAcceptanceDialog dialog(parent);
    return dialog.exec() == QDialog::Accepted;
}

LegalAcceptanceDialog::LegalAcceptanceDialog(QWidget* parent)
    : QDialog(parent),
      m_isDark(ThemeManager::instance().isDark()) {
    setWindowIcon(Utils::ApplicationPathUtils::getAppIcon());
    resize(880, 700);
    setMinimumSize(740, 560);
    setWindowFlags(Qt::Window | Qt::WindowTitleHint | Qt::WindowSystemMenuHint
                   | Qt::WindowMinMaxButtonsHint | Qt::WindowCloseButtonHint);
    setWindowModality(Qt::ApplicationModal);

    Win32DwmHelper::applyTitleBarTheme(this, m_isDark);

    setupUi();

    const QString currentLang = Language::GerenciadorTraducao::instance().obter_idioma_atual();
    carregarDocumentos(currentLang);
    retranslateUi(currentLang);

    connect(&Language::GerenciadorTraducao::instance(), &Language::GerenciadorTraducao::idioma_alterado,
            this, &LegalAcceptanceDialog::onIdiomaAlterado);
    connect(&ThemeManager::instance(), &ThemeManager::themeChanged,
            this, &LegalAcceptanceDialog::applyTheme);

    applyTheme(m_isDark);
}

void LegalAcceptanceDialog::showEvent(QShowEvent* event) {
    QDialog::showEvent(event);
    Win32DwmHelper::applyTitleBarTheme(this, m_isDark);
}

void LegalAcceptanceDialog::setupUi() {
    auto* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(18, 18, 18, 18);
    mainLayout->setSpacing(10);

    // 1. Cabeçalho Principal (Ícone + Título + Versão + Seletor de Idioma)
    auto* topLayout = new QHBoxLayout();
    auto* iconLabel = new QLabel(this);
    const QIcon icon = Utils::ApplicationPathUtils::getAppIcon();
    if (!icon.isNull()) {
        iconLabel->setPixmap(icon.pixmap(64, 64));
    }
    topLayout->addWidget(iconLabel, 0, Qt::AlignTop);

    auto* titleLayout = new QVBoxLayout();
    titleLayout->setSpacing(2);
    m_titleLabel = new QLabel(this);
    QFont titleFont = m_titleLabel->font();
    titleFont.setPointSize(16);
    titleFont.setBold(true);
    m_titleLabel->setFont(titleFont);
    titleLayout->addWidget(m_titleLabel);

    m_subtitleLabel = new QLabel(this);
    m_subtitleLabel->setWordWrap(true);
    titleLayout->addWidget(m_subtitleLabel);

    m_versionLabel = new QLabel(this);
    titleLayout->addWidget(m_versionLabel);
    topLayout->addLayout(titleLayout, 1);

    auto* langOuterLayout = new QVBoxLayout();
    langOuterLayout->setSpacing(0);
    auto* langLayout = new QHBoxLayout();
    langLayout->setSpacing(6);
    m_languageLabel = new QLabel(this);
    langLayout->addWidget(m_languageLabel);

    m_languageCombo = new QComboBox(this);
    m_languageCombo->setMinimumWidth(190);
    m_languageCombo->addItem(QStringLiteral("Português (Brasil)"), QStringLiteral("pt_BR"));
    m_languageCombo->addItem(QStringLiteral("English (United States)"), QStringLiteral("en_US"));
    connect(m_languageCombo, &QComboBox::currentIndexChanged, this, [this](int index) {
        if (index < 0) return;
        const QString code = m_languageCombo->itemData(index).toString();
        if (!code.isEmpty()) {
            Language::GerenciadorTraducao::instance().definir_idioma(code);
        }
    });
    langLayout->addWidget(m_languageCombo);
    langOuterLayout->addLayout(langLayout);
    langOuterLayout->addStretch();
    topLayout->addLayout(langOuterLayout);

    mainLayout->addLayout(topLayout);

    // 2. Cartão de Resumo Executivo de Conformidade e Segurança
    m_summaryFrame = new QFrame(this);
    m_summaryFrame->setObjectName(QStringLiteral("summaryCard"));
    m_summaryFrame->setFrameShape(QFrame::StyledPanel);
    auto* summaryLayout = new QVBoxLayout(m_summaryFrame);
    summaryLayout->setContentsMargins(14, 12, 14, 12);
    summaryLayout->setSpacing(6);

    m_summaryTitleLabel = new QLabel(m_summaryFrame);
    m_summaryTitleLabel->setWordWrap(true);
    summaryLayout->addWidget(m_summaryTitleLabel);

    m_summaryBodyLabel = new QLabel(m_summaryFrame);
    m_summaryBodyLabel->setWordWrap(true);
    m_summaryBodyLabel->setTextFormat(Qt::RichText);
    summaryLayout->addWidget(m_summaryBodyLabel);

    mainLayout->addWidget(m_summaryFrame);

    // 3. Abas com EULA e Política de Privacidade completos (estilo nativo Qt Windows 11)
    m_tabWidget = new QTabWidget(this);
    m_browserEula = new QTextBrowser(this);
    configurarBrowser(m_browserEula);
    m_tabWidget->addTab(m_browserEula, QString());

    m_browserPrivacy = new QTextBrowser(this);
    configurarBrowser(m_browserPrivacy);
    m_tabWidget->addTab(m_browserPrivacy, QString());

    mainLayout->addWidget(m_tabWidget, 1);

    // 4. Cartão de aceite expresso obrigatório
    m_consentFrame = new QFrame(this);
    m_consentFrame->setObjectName(QStringLiteral("consentCard"));
    m_consentFrame->setFrameShape(QFrame::StyledPanel);
    auto* consentLayout = new QVBoxLayout(m_consentFrame);
    consentLayout->setContentsMargins(12, 10, 12, 10);

    m_acceptCheckBox = new ThemedCheckBox(m_consentFrame);
    m_acceptCheckBox->setChecked(false);
    m_acceptCheckBox->setAutoFillBackground(false);
    QFont cbFont = m_acceptCheckBox->font();
    cbFont.setWeight(QFont::Medium);
    m_acceptCheckBox->setFont(cbFont);
    consentLayout->addWidget(m_acceptCheckBox);

    mainLayout->addWidget(m_consentFrame);

    // 5. Rodapé com link oficial e botões padronizados
    auto* btnLayout = new QHBoxLayout();
    m_siteLabel = new QLabel(this);
    m_siteLabel->setOpenExternalLinks(true);
    btnLayout->addWidget(m_siteLabel);
    btnLayout->addStretch();

    m_declineBtn = new QPushButton(this);
    m_declineBtn->setMinimumWidth(145);
    m_declineBtn->setAutoDefault(false);
    connect(m_declineBtn, &QPushButton::clicked, this, &QDialog::reject);
    btnLayout->addWidget(m_declineBtn);

    m_acceptBtn = new QPushButton(this);
    m_acceptBtn->setEnabled(false);
    m_acceptBtn->setDefault(true);
    m_acceptBtn->setMinimumWidth(180);
    connect(m_acceptCheckBox, &QCheckBox::toggled, m_acceptBtn, &QPushButton::setEnabled);
    connect(m_acceptBtn, &QPushButton::clicked, this, [this]() {
        saveAcceptance(currentTermsVersion());
        accept();
    });
    btnLayout->addWidget(m_acceptBtn);

    mainLayout->addLayout(btnLayout);
}

void LegalAcceptanceDialog::configurarBrowser(QTextBrowser* browser) {
    if (!browser) return;
    browser->setReadOnly(true);
    browser->setOpenExternalLinks(true);
    browser->setAcceptRichText(true);
}

void LegalAcceptanceDialog::carregarDocumentos(const QString& idioma) {
    m_textEula = Utils::LegalDocumentsProvider::loadDocument(Utils::LegalDocumentKind::Eula, idioma).content;
    m_textPrivacy = Utils::LegalDocumentsProvider::loadDocument(Utils::LegalDocumentKind::Privacy, idioma).content;

    const QPalette& pal = palette();
    aplicarTextoBrowser(m_browserEula, m_textEula, m_isDark, pal);
    aplicarTextoBrowser(m_browserPrivacy, m_textPrivacy, m_isDark, pal);
}

QString LegalAcceptanceDialog::renderizarDocumentoHtml(const QString& plainText, const QPalette& pal) {
    const QString bgColor = pal.color(QPalette::Base).name();
    const QString textColor = pal.color(QPalette::Text).name();
    const QString linkColor = pal.color(QPalette::Link).name();

    return QStringLiteral(
        "<html><head><style>"
        "body { background-color: %1; color: %2; margin: 10px; font-family: 'Segoe UI', Tahoma, sans-serif; }"
        "a { color: %3; text-decoration: underline; }"
        "</style></head><body>%4</body></html>"
    ).arg(bgColor, textColor, linkColor, renderClickableDocumentBody(plainText));
}

void LegalAcceptanceDialog::aplicarTextoBrowser(
    QTextBrowser* browser,
    const QString& texto,
    bool isDark,
    const QPalette& pal) {
    if (!browser) return;

    const int scrollVal = browser->verticalScrollBar() ? browser->verticalScrollBar()->value() : 0;

    browser->setPalette(pal);
    if (browser->viewport()) {
        browser->viewport()->setPalette(pal);
    }
    browser->setStyleSheet(isDark
        ? QStringLiteral("QTextBrowser { background-color: #18191b; color: #f0f2f5; border: 1px solid #3c4046; border-radius: 4px; }")
        : QStringLiteral("QTextBrowser { background-color: #ffffff; color: #212529; border: 1px solid #ced4da; border-radius: 4px; }"));
    if (browser->document()) {
        browser->document()->clear();
    }
    browser->setHtml(renderizarDocumentoHtml(texto, pal));

    if (browser->verticalScrollBar()) {
        browser->verticalScrollBar()->setValue(scrollVal);
    }
}

void LegalAcceptanceDialog::atualizarLinkRodape(bool isDark) {
    if (!m_siteLabel) {
        return;
    }
    const QString linkColor = isDark ? QStringLiteral("#50a0ff") : QStringLiteral("#0066cc");
    m_siteLabel->setText(
        QStringLiteral("<a href=\"https://github.com/fernandoncidade/ACL_Auditor_cpp\" "
                       "style=\"color: %1; text-decoration: none;\">%2</a>")
            .arg(linkColor, Language::GerenciadorTraducao::trText("Site Oficial & Documentação").toHtmlEscaped()));
}

void LegalAcceptanceDialog::retranslateUi(const QString& idioma) {
    const QString lang = idioma.isEmpty()
        ? Language::GerenciadorTraducao::instance().obter_idioma_atual()
        : idioma;
    const bool isEn = lang.startsWith(QStringLiteral("en"), Qt::CaseInsensitive);

    if (m_languageCombo) {
        const QSignalBlocker blocker(m_languageCombo);
        const int idx = m_languageCombo->findData(lang);
        if (idx >= 0) {
            m_languageCombo->setCurrentIndex(idx);
        }
    }

    setWindowTitle(Language::GerenciadorTraducao::trText("Termos de Uso, Privacidade e Uso Seguro — ACL Auditor"));
    m_titleLabel->setText(Language::GerenciadorTraducao::trText("Bem-vindo ao ACL Auditor"));
    m_subtitleLabel->setText(Language::GerenciadorTraducao::trText(
        "Leia atentamente o resumo de conformidade, os Termos de Uso (EULA) e a Política de Privacidade antes de prosseguir."));
    if (m_versionLabel) {
        m_versionLabel->setText(isEn
            ? QStringLiteral("Version %1 (Win32 x64 / Qt %2) • Fernando Nillsson Cidade")
                  .arg(currentTermsVersion(), QString::fromLatin1(qVersion()))
            : QStringLiteral("Versão %1 (Win32 x64 / Qt %2) • Fernando Nillsson Cidade")
                  .arg(currentTermsVersion(), QString::fromLatin1(qVersion())));
    }
    m_languageLabel->setText(Language::GerenciadorTraducao::trText("Idioma:"));

    m_summaryTitleLabel->setText(Language::GerenciadorTraducao::trText(
        "COMPROMISSOS ESSENCIAIS DE SEGURANÇA, PRIVACIDADE E LICENCIAMENTO:"));
    m_summaryBodyLabel->setText(Language::GerenciadorTraducao::trText(
        "<ul style=\"margin: 4px 0px; padding-left: 18px;\">"
        "<li><b>Operação Somente Leitura e Scripts Auxiliares:</b> A inspeção NTFS/SCM/SMB não altera permissões no disco. Scripts PowerShell (.ps1) e icacls (.bat) gerados são apenas sugestões técnicas e devem ser revisados em homologação com backup prévio independente antes de execução em produção.</li>"
        "<li><b>Uso Exclusivo em Sistemas Autorizados:</b> Utilize a ferramenta somente em equipamentos, servidores e compartilhamentos próprios ou com autorização formal expressa (vedada varredura não autorizada de terceiros).</li>"
        "<li><b>Privacidade Local-First:</b> Zero telemetria própria e processamento 100% offline em %LOCALAPPDATA%\\ACLAuditor (o cliente atua como Controlador sob LGPD/GDPR; na Microsoft Store, aplica-se eventual Error Reporting Data da plataforma Microsoft conforme ADA 9.b).</li>"
        "<li><b>Duplo Licenciamento e LGPLv3:</b> Código aberto sob GNU AGPL-3.0-only; edição oficial da Microsoft Store regida por este EULA (substituindo o SALT conforme ADA 4.i), com exceção expressa da GNU LGPLv3 Seção 4 para as bibliotecas Qt 6.12.0 dinâmicas, validade técnica de 12 meses e preservação integral das garantias imperativas de consumo.</li>"
        "</ul>"));

    m_tabWidget->setTabText(0, Language::GerenciadorTraducao::trText("EULA (Termos de Uso)"));
    m_tabWidget->setTabText(1, Language::GerenciadorTraducao::trText("Política de Privacidade"));

    m_acceptCheckBox->setText(Language::GerenciadorTraducao::trText(
        "Li e concordo com os Termos de Uso (EULA), a Política de Privacidade e o compromisso de uso exclusivo em ambientes autorizados."));
    m_acceptCheckBox->updateGeometry();
    m_acceptCheckBox->update();
    atualizarLinkRodape(m_isDark);
    m_declineBtn->setText(Language::GerenciadorTraducao::trText("Recusar e Sair"));
    m_acceptBtn->setText(Language::GerenciadorTraducao::trText("Aceitar e Continuar"));
}

void LegalAcceptanceDialog::onIdiomaAlterado(const QString& idioma) {
    carregarDocumentos(idioma);
    retranslateUi(idioma);
}

void LegalAcceptanceDialog::changeEvent(QEvent* event) {
    if (event->type() == QEvent::LanguageChange) {
        const QString lang = Language::GerenciadorTraducao::instance().obter_idioma_atual();
        carregarDocumentos(lang);
        retranslateUi(lang);
    } else if (event->type() == QEvent::ThemeChange) {
        const bool sysDark = Win32DwmHelper::isSystemDarkMode();
        if (sysDark != m_isDark) {
            applyTheme(sysDark);
        } else {
            Win32DwmHelper::applyTitleBarTheme(this, m_isDark);
            update();
        }
    }
    QDialog::changeEvent(event);
}

void LegalAcceptanceDialog::applyTheme(bool isDark) {
    m_isDark = isDark;
    Win32DwmHelper::applyTitleBarTheme(this, isDark);

    const QPalette pal = isDark ? ThemeManager::instance().createDarkPalette()
                                : ThemeManager::instance().createLightPalette();
    setPalette(pal);

    if (m_tabWidget) m_tabWidget->setPalette(pal);
    if (m_languageCombo) m_languageCombo->setPalette(pal);
    if (m_consentFrame) m_consentFrame->setPalette(pal);
    if (m_siteLabel) m_siteLabel->setPalette(pal);

    if (m_titleLabel) {
        m_titleLabel->setStyleSheet(isDark
            ? QStringLiteral("color: #38bdf8; font-weight: bold; font-size: 16pt;")
            : QStringLiteral("color: #0284c7; font-weight: bold; font-size: 16pt;"));
    }
    if (m_subtitleLabel) {
        m_subtitleLabel->setStyleSheet(isDark
            ? QStringLiteral("color: #cbd5e1; font-weight: 500; font-size: 10pt;")
            : QStringLiteral("color: #334155; font-weight: 500; font-size: 10pt;"));
    }
    if (m_versionLabel) {
        m_versionLabel->setStyleSheet(isDark
            ? QStringLiteral("color: #94a3b8; font-size: 9pt;")
            : QStringLiteral("color: #64748b; font-size: 9pt;"));
    }
    if (m_languageLabel) {
        m_languageLabel->setStyleSheet(isDark
            ? QStringLiteral("color: #cbd5e1; font-weight: 500; font-size: 9pt;")
            : QStringLiteral("color: #334155; font-weight: 500; font-size: 9pt;"));
    }
    if (m_summaryFrame) {
        m_summaryFrame->setStyleSheet(isDark
            ? QStringLiteral("QFrame#summaryCard { background-color: #1e293b; border: 1px solid #334155; border-left: 4px solid #38bdf8; border-radius: 6px; }")
            : QStringLiteral("QFrame#summaryCard { background-color: #f0f9ff; border: 1px solid #bae6fd; border-left: 4px solid #0284c7; border-radius: 6px; }"));
    }
    if (m_summaryTitleLabel) {
        m_summaryTitleLabel->setStyleSheet(isDark
            ? QStringLiteral("color: #7dd3fc; font-weight: bold; font-size: 9.5pt; border: none; background: transparent;")
            : QStringLiteral("color: #0369a1; font-weight: bold; font-size: 9.5pt; border: none; background: transparent;"));
    }
    if (m_summaryBodyLabel) {
        m_summaryBodyLabel->setStyleSheet(isDark
            ? QStringLiteral("color: #e2e8f0; font-size: 9.5pt; border: none; background: transparent;")
            : QStringLiteral("color: #1e293b; font-size: 9.5pt; border: none; background: transparent;"));
    }
    if (m_consentFrame) {
        m_consentFrame->setStyleSheet(isDark
            ? QStringLiteral("QFrame#consentCard { background-color: #1a2234; border: 1px solid #2d3748; border-radius: 6px; }")
            : QStringLiteral("QFrame#consentCard { background-color: #f8fafc; border: 1px solid #e2e8f0; border-radius: 6px; }"));
    }
    if (m_acceptCheckBox) {
        m_acceptCheckBox->setPalette(pal);
        if (auto* themedCb = static_cast<ThemedCheckBox*>(m_acceptCheckBox)) {
            themedCb->setDarkMode(isDark);
        }
        m_acceptCheckBox->update();
    }
    if (m_declineBtn) {
        m_declineBtn->setStyleSheet(isDark
            ? QStringLiteral("QPushButton { background-color: #2d3034; color: #f0f2f5; border: 1px solid #3c4046; border-radius: 4px; padding: 6px 18px; font-weight: bold; } QPushButton:hover { background-color: #383c42; } QPushButton:pressed { background-color: #25282c; }")
            : QStringLiteral("QPushButton { background-color: #e9ecef; color: #212529; border: 1px solid #ced4da; border-radius: 4px; padding: 6px 18px; font-weight: bold; } QPushButton:hover { background-color: #dee2e6; } QPushButton:pressed { background-color: #ced4da; }"));
    }
    if (m_acceptBtn) {
        m_acceptBtn->setStyleSheet(isDark
            ? QStringLiteral("QPushButton { background-color: #0078d7; color: #ffffff; border: 1px solid #005a9e; border-radius: 4px; padding: 6px 18px; font-weight: bold; } QPushButton:hover:enabled { background-color: #1a88e1; } QPushButton:pressed:enabled { background-color: #0063b1; } QPushButton:disabled { background-color: #2d3034; color: #7f8794; border: 1px solid #3c4046; }")
            : QStringLiteral("QPushButton { background-color: #0066cc; color: #ffffff; border: 1px solid #0052a3; border-radius: 4px; padding: 6px 18px; font-weight: bold; } QPushButton:hover:enabled { background-color: #0073e6; } QPushButton:pressed:enabled { background-color: #0052a3; } QPushButton:disabled { background-color: #e9ecef; color: #94a3b8; border: 1px solid #ced4da; }"));
    }

    atualizarLinkRodape(isDark);

    aplicarTextoBrowser(m_browserEula, m_textEula, isDark, pal);
    aplicarTextoBrowser(m_browserPrivacy, m_textPrivacy, isDark, pal);

    if (m_tabWidget) m_tabWidget->update();
    if (m_languageCombo) m_languageCombo->update();
    update();
}

} // namespace AclAuditor::UI
