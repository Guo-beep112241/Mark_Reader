#pragma once

#include "readerprofile.h"
#include "retrowidgets.h"

#include <QDate>
#include <QDialog>

class QLabel;
class QLineEdit;
class QPushButton;
class OrnamentRule;
class ReadingHeatmap;

// 个人信息页：头像、昵称与简介、累计/连续阅读统计，以及一年的阅读热力图。
class ProfilePage : public PaperWidget {
    Q_OBJECT
public:
    explicit ProfilePage(QWidget *parent = nullptr);

    void setProfile(const QString &nickname, const QString &bio);
    void setReading(const ReaderProfile &profile, const QDate &today);
    void setDarkTheme(bool dark);

signals:
    void backRequested();
    void editRequested();

private:
    void updateAvatar();

    QPushButton *m_backButton = nullptr;
    OrnamentRule *m_rule = nullptr;
    QLabel *m_avatar = nullptr;
    QLabel *m_nicknameLabel = nullptr;
    QLabel *m_bioLabel = nullptr;
    QPushButton *m_editButton = nullptr;
    QLabel *m_totalValue = nullptr;
    QLabel *m_streakValue = nullptr;
    QLabel *m_longestValue = nullptr;
    QLabel *m_daysValue = nullptr;
    QLabel *m_rangeLabel = nullptr;
    ReadingHeatmap *m_heatmap = nullptr;
    QString m_nickname;
    bool m_dark = false;
};

// 编辑昵称与简介的小对话框；昵称为空时保存按钮不可用。
class ProfileDialog : public QDialog {
    Q_OBJECT
public:
    explicit ProfileDialog(QWidget *parent = nullptr);

    void setProfile(const QString &nickname, const QString &bio);
    QString nickname() const;
    QString bio() const;

private:
    QLineEdit *m_nicknameEdit = nullptr;
    QLineEdit *m_bioEdit = nullptr;
    QPushButton *m_saveButton = nullptr;
};
