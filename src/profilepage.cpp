#include "profilepage.h"

#include "readingheatmap.h"
#include "theme.h"

#include <QFormLayout>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

namespace {
// 累计阅读时长按“分钟 / 小时+分钟”展示，避免出现很长的秒数。
QString formatTotalDuration(int seconds)
{
    const int minutes = (qMax(0, seconds) + 30) / 60;
    if (minutes <= 0) return QStringLiteral("0 分钟");
    if (minutes < 60) return QStringLiteral("%1 分钟").arg(minutes);
    const int hours = minutes / 60;
    const int rest = minutes % 60;
    if (rest == 0) return QStringLiteral("%1 小时").arg(hours);
    return QStringLiteral("%1 小时 %2 分").arg(hours).arg(rest);
}

}

ProfilePage::ProfilePage(QWidget *parent) : PaperWidget(parent)
{
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(38, 26, 38, 22);
    root->setSpacing(0);

    auto *headerRow = new QHBoxLayout;
    headerRow->setSpacing(10);
    m_backButton = new QPushButton(QStringLiteral("‹ 书架"));
    m_backButton->setObjectName("profileBackButton");
    m_backButton->setCursor(Qt::PointingHandCursor);
    auto *titleColumn = new QVBoxLayout;
    titleColumn->setSpacing(2);
    auto *title = new QLabel(QStringLiteral("个人信息"));
    title->setObjectName("shelfTitle");
    auto *subtitle = new QLabel(QStringLiteral("MARK READER · 阅读档案"));
    subtitle->setObjectName("shelfSubtitle");
    titleColumn->addWidget(title);
    titleColumn->addWidget(subtitle);
    headerRow->addWidget(m_backButton, 0, Qt::AlignBottom);
    headerRow->addSpacing(6);
    headerRow->addLayout(titleColumn);
    headerRow->addStretch(1);
    root->addLayout(headerRow);
    root->addSpacing(10);
    m_rule = new OrnamentRule;
    root->addWidget(m_rule);
    root->addSpacing(14);

    auto *profileCard = new QFrame;
    profileCard->setObjectName("profileCard");
    auto *cardLayout = new QVBoxLayout(profileCard);
    cardLayout->setContentsMargins(20, 16, 20, 16);
    cardLayout->setSpacing(14);

    auto *identityRow = new QHBoxLayout;
    identityRow->setSpacing(16);
    m_avatar = new QLabel;
    m_avatar->setObjectName("profileAvatar");
    m_avatar->setFixedSize(76, 76);
    m_avatar->setAlignment(Qt::AlignCenter);
    identityRow->addWidget(m_avatar);

    auto *identityColumn = new QVBoxLayout;
    identityColumn->setSpacing(4);
    identityColumn->addStretch(1);
    m_nicknameLabel = new QLabel(QStringLiteral("书友"));
    m_nicknameLabel->setObjectName("profileNickname");
    m_nicknameLabel->setTextFormat(Qt::PlainText);
    m_bioLabel = new QLabel;
    m_bioLabel->setObjectName("profileBio");
    m_bioLabel->setTextFormat(Qt::PlainText);
    m_bioLabel->setWordWrap(true);
    identityColumn->addWidget(m_nicknameLabel);
    identityColumn->addWidget(m_bioLabel);
    identityColumn->addStretch(1);
    identityRow->addLayout(identityColumn, 1);

    m_editButton = new QPushButton(QStringLiteral("编辑资料"));
    m_editButton->setObjectName("editProfileButton");
    m_editButton->setToolTip(QStringLiteral("修改昵称和简介"));
    m_editButton->setCursor(Qt::PointingHandCursor);
    identityRow->addWidget(m_editButton, 0, Qt::AlignTop);
    cardLayout->addLayout(identityRow);

    auto *statsRow = new QHBoxLayout;
    statsRow->setSpacing(34);
    const auto addStat = [&](const QString &objectName, const QString &labelText,
                             QLabel **valueOut) {
        auto *column = new QVBoxLayout;
        column->setSpacing(1);
        auto *value = new QLabel(QStringLiteral("0"));
        value->setObjectName(objectName);
        value->setProperty("profileStat", true);
        auto *label = new QLabel(labelText);
        label->setObjectName("profileStatLabel");
        column->addWidget(value);
        column->addWidget(label);
        statsRow->addLayout(column);
        *valueOut = value;
    };
    addStat(QStringLiteral("profileTotalValue"), QStringLiteral("累计阅读"), &m_totalValue);
    addStat(QStringLiteral("profileStreakValue"), QStringLiteral("连续阅读"), &m_streakValue);
    addStat(QStringLiteral("profileLongestValue"), QStringLiteral("最长连续"), &m_longestValue);
    addStat(QStringLiteral("profileDaysValue"), QStringLiteral("阅读天数"), &m_daysValue);
    statsRow->addStretch(1);
    cardLayout->addLayout(statsRow);
    root->addWidget(profileCard);
    root->addSpacing(14);

    auto *heatCard = new QFrame;
    heatCard->setObjectName("profileCard");
    auto *heatLayout = new QVBoxLayout(heatCard);
    heatLayout->setContentsMargins(18, 14, 18, 12);
    heatLayout->setSpacing(8);
    auto *heatHeader = new QHBoxLayout;
    heatHeader->setSpacing(8);
    auto *heatTitle = new QLabel(QStringLiteral("阅读热力图"));
    heatTitle->setObjectName("sectionTitle");
    m_rangeLabel = new QLabel;
    m_rangeLabel->setObjectName("profileRange");
    heatHeader->addWidget(heatTitle);
    heatHeader->addStretch(1);
    heatHeader->addWidget(m_rangeLabel, 0, Qt::AlignBottom);
    heatLayout->addLayout(heatHeader);
    m_heatmap = new ReadingHeatmap;
    heatLayout->addWidget(m_heatmap, 0, Qt::AlignLeft);
    root->addWidget(heatCard);
    root->addStretch(1);

    connect(m_backButton, &QPushButton::clicked, this, &ProfilePage::backRequested);
    connect(m_editButton, &QPushButton::clicked, this, &ProfilePage::editRequested);
    setProfile(QStringLiteral("书友"), QString());
    const QDate today = QDate::currentDate();
    m_heatmap->setToday(today);
    m_totalValue->setText(formatTotalDuration(0));
    m_streakValue->setText(QStringLiteral("0 天"));
    m_longestValue->setText(QStringLiteral("0 天"));
    m_daysValue->setText(QStringLiteral("0 天"));
    m_rangeLabel->setText(QStringLiteral("%1 — %2")
                             .arg(m_heatmap->startDate().toString(QStringLiteral("yyyy-MM-dd")),
                                  m_heatmap->endDate().toString(QStringLiteral("yyyy-MM-dd"))));
}

void ProfilePage::setDarkTheme(bool dark)
{
    if (m_dark == dark) return;
    m_dark = dark;
    PaperWidget::setDarkTheme(dark);
    m_rule->setDarkTheme(dark);
    m_heatmap->setDarkTheme(dark);
    updateAvatar();
}

void ProfilePage::updateAvatar()
{
    m_avatar->setPixmap(Theme::avatarPixmap(m_nickname, 76, m_dark));
}

void ProfilePage::setProfile(const QString &nickname, const QString &bio)
{
    m_nickname = nickname.trimmed().isEmpty() ? QStringLiteral("书友") : nickname.trimmed();
    const QString trimmedBio = bio.trimmed();
    m_nicknameLabel->setText(m_nickname);
    m_bioLabel->setText(trimmedBio);
    m_bioLabel->setVisible(!trimmedBio.isEmpty());
    updateAvatar();
}

void ProfilePage::setReading(const ReaderProfile &profile, const QDate &today)
{
    const QDate day = today.isValid() ? today : QDate::currentDate();
    m_heatmap->setReadingSeconds(profile.dailyReading());
    m_heatmap->setToday(day);
    m_totalValue->setText(formatTotalDuration(profile.totalReadingSeconds()));
    m_streakValue->setText(QStringLiteral("%1 天").arg(profile.currentStreak(day)));
    m_longestValue->setText(QStringLiteral("%1 天").arg(profile.longestStreak()));
    m_daysValue->setText(QStringLiteral("%1 天").arg(profile.readingDays()));
    m_rangeLabel->setText(QStringLiteral("%1 — %2")
                             .arg(m_heatmap->startDate().toString(QStringLiteral("yyyy-MM-dd")),
                                  m_heatmap->endDate().toString(QStringLiteral("yyyy-MM-dd"))));
}

ProfileDialog::ProfileDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle(QStringLiteral("编辑资料"));
    setModal(true);
    setMinimumWidth(430);

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(28, 24, 28, 22);
    root->setSpacing(10);
    auto *title = new QLabel(QStringLiteral("编辑资料"));
    title->setObjectName("dialogTitle");
    auto *subtitle = new QLabel(QStringLiteral("MARK READER · 个人信息"));
    subtitle->setObjectName("dialogSubtitle");
    root->addWidget(title);
    root->addWidget(subtitle);
    root->addSpacing(6);

    auto *form = new QFormLayout;
    form->setHorizontalSpacing(14);
    form->setVerticalSpacing(12);
    form->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_nicknameEdit = new QLineEdit;
    m_nicknameEdit->setObjectName("profileNicknameEdit");
    m_nicknameEdit->setMaxLength(16);
    m_bioEdit = new QLineEdit;
    m_bioEdit->setObjectName("profileBioEdit");
    m_bioEdit->setMaxLength(60);
    form->addRow(QStringLiteral("昵称"), m_nicknameEdit);
    form->addRow(QStringLiteral("简介"), m_bioEdit);
    root->addLayout(form);
    root->addSpacing(6);

    auto *buttons = new QHBoxLayout;
    buttons->addStretch(1);
    auto *cancel = new QPushButton(QStringLiteral("取消"));
    m_saveButton = new QPushButton(QStringLiteral("保存"));
    m_saveButton->setObjectName("primaryButton");
    m_saveButton->setDefault(true);
    buttons->addWidget(cancel);
    buttons->addWidget(m_saveButton);
    root->addLayout(buttons);

    connect(cancel, &QPushButton::clicked, this, &QDialog::reject);
    connect(m_saveButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(m_nicknameEdit, &QLineEdit::textChanged, this, [this] {
        m_saveButton->setEnabled(!m_nicknameEdit->text().trimmed().isEmpty());
    });
    m_saveButton->setEnabled(false);
}

void ProfileDialog::setProfile(const QString &nickname, const QString &bio)
{
    m_nicknameEdit->setText(nickname);
    m_bioEdit->setText(bio);
}

QString ProfileDialog::nickname() const
{
    return m_nicknameEdit->text().trimmed();
}

QString ProfileDialog::bio() const
{
    return m_bioEdit->text().trimmed();
}
