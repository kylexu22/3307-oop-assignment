#include "loginpage.h"
#include "ui/InterfaceManager.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QFrame>
#include <QSpacerItem>
#include <QPixmap>

LoginPage::LoginPage(InterfaceManager *iface, QWidget *parent)
    : QWidget(parent),
    m_iface(iface)
{
    this->setStyleSheet("background: #f3f3f3;");

    auto *outerLayout = new QHBoxLayout(this);
    outerLayout->setContentsMargins(40, 40, 40, 40);
    outerLayout->setSpacing(0);

    auto *card = new QFrame(this);
    card->setFrameShape(QFrame::Box);
    card->setStyleSheet("background: white; border-radius: 12px;");
    auto *cardLayout = new QHBoxLayout(card);
    cardLayout->setContentsMargins(0, 0, 0, 0);

    auto *formContainer = new QWidget(card);
    auto *formLayout = new QVBoxLayout(formContainer);
    formLayout->setContentsMargins(20, 20, 20, 20);
    formLayout->setSpacing(16);

    auto *title = new QLabel("Welcome back!", formContainer);
    title->setStyleSheet("font-size: 20px; font-weight: 600; color: #111827;");

    auto *subtitle = new QLabel("Login to your StudyBuddy account", formContainer);
    subtitle->setStyleSheet("color: #6b7280;"); // muted
    subtitle->setWordWrap(true);

    m_emailEdit = new QLineEdit(formContainer);
    m_emailEdit->setPlaceholderText("m@example.com");
    m_emailEdit->setStyleSheet("background: white; color: #111827;");

    m_passwordEdit = new QLineEdit(formContainer);
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    m_passwordEdit->setPlaceholderText("Password");
    m_passwordEdit->setStyleSheet("background: white; color: #111827;");

    auto *emailLabel = new QLabel("Email", formContainer);
    emailLabel->setStyleSheet("color: #111827;");

    auto *passwordLabel = new QLabel("Password", formContainer);
    passwordLabel->setStyleSheet("color: #111827;");

    auto *loginButton = new QPushButton("Login", formContainer);
    loginButton->setStyleSheet("padding: 6px 0; font-weight: 500; color: #111827;");
    connect(loginButton, &QPushButton::clicked, this, &LoginPage::onLoginClicked);

    // Create Account button
    auto *createAccountButton = new QPushButton("Create Account", formContainer);
    createAccountButton->setStyleSheet("padding: 6px 0; font-weight: 500; color: #3b82f6; background: transparent; border: none;");
    connect(createAccountButton, &QPushButton::clicked, this, &LoginPage::onCreateAccountClicked);

    m_statusLabel = new QLabel("", formContainer);
    m_statusLabel->setStyleSheet("color: red;");

    formLayout->addWidget(title);
    formLayout->addWidget(subtitle);
    formLayout->addWidget(emailLabel);
    formLayout->addWidget(m_emailEdit);
    formLayout->addWidget(passwordLabel);
    formLayout->addWidget(m_passwordEdit);
    formLayout->addWidget(loginButton);
    formLayout->addWidget(createAccountButton);
    formLayout->addWidget(m_statusLabel);
    formLayout->addStretch();

    auto *imageContainer = new QFrame(card);
    imageContainer->setMinimumWidth(220);
    imageContainer->setStyleSheet(
        "background: #e5e7eb;"
        "border-top-right-radius: 12px;"
        "border-bottom-right-radius: 12px;"
        );

    auto *imageLayout = new QVBoxLayout(imageContainer);
    imageLayout->setContentsMargins(32, 32, 32, 32);
    imageLayout->setSpacing(14);

    // Main title
    auto *brandTitle = new QLabel("StudyBuddy", imageContainer);
    brandTitle->setStyleSheet("font-size: 22px; font-weight: 700; color: #111827;");
    brandTitle->setWordWrap(true);

    // Tagline
    auto *tagline = new QLabel("Organize your academic life in one place.", imageContainer);
    tagline->setStyleSheet("font-size: 13px; color: #374151;");
    tagline->setWordWrap(true);

    // Feature bullets (no images/assets)
    auto *featuresTitle = new QLabel("You'll be able to:", imageContainer);
    featuresTitle->setStyleSheet("font-size: 12px; font-weight: 600; color: #111827;");

    auto *f1 = new QLabel(QString::fromUtf8("✓  Track tasks, courses, deadlines"), imageContainer);
    auto *f2 = new QLabel(QString::fromUtf8("✓  Plan your week with a calendar"), imageContainer);
    auto *f3 = new QLabel(QString::fromUtf8("✓  Stay on top of reminders"), imageContainer);

    const QString bulletStyle = "font-size: 12px; color: #374151;";
    f1->setStyleSheet(bulletStyle);
    f2->setStyleSheet(bulletStyle);
    f3->setStyleSheet(bulletStyle);

    f1->setWordWrap(true);
    f2->setWordWrap(true);
    f3->setWordWrap(true);

    // Layout: center content vertically
    imageLayout->addWidget(brandTitle);
    imageLayout->addWidget(tagline);
    imageLayout->addSpacing(8);
    imageLayout->addWidget(featuresTitle);
    imageLayout->addWidget(f1);
    imageLayout->addWidget(f2);
    imageLayout->addWidget(f3);
    imageLayout->addStretch();


    cardLayout->addWidget(formContainer, /*stretch*/2);
    cardLayout->addWidget(imageContainer, /*stretch*/1);

    outerLayout->addWidget(card);
    card->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
}

void LoginPage::onLoginClicked()
{
    const QString email = m_emailEdit->text();
    const QString password = m_passwordEdit->text();

    if (m_iface) {
        bool ok = m_iface->login(email.toStdString(), password.toStdString());
        if (ok) {
            m_statusLabel->setStyleSheet("color: #16a34a;");
            m_statusLabel->setText("Login successful.");
            m_iface->changePage("Dashboard");
            this->close();
        } else {
            m_statusLabel->setStyleSheet("color: red;");
            m_statusLabel->setText("Invalid credentials.");
        }
    }
}

void LoginPage::onCreateAccountClicked()
{
    if (m_iface) {
        m_iface->changePage("CreateAccount");
        this->close();
    }
}
