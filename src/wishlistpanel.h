#pragma once

#include "readerprofile.h"

#include <QDialog>
#include <QFrame>

class QLabel;
class QLineEdit;
class QPlainTextEdit;
class QPushButton;
class QVBoxLayout;

// 主页右侧的愿望清单：列出之后想读的书，并提供添加、编辑、移除入口。
class WishlistPanel : public QFrame {
    Q_OBJECT
public:
    explicit WishlistPanel(QWidget *parent = nullptr);
    void setWishes(const QList<Wish> &wishes);
    int wishCount() const { return m_count; }

signals:
    void addRequested();
    void editRequested(const Wish &wish);
    void removeRequested(const QString &id);

private:
    QLabel *m_countLabel = nullptr;
    QPushButton *m_addButton = nullptr;
    QVBoxLayout *m_listLayout = nullptr;
    int m_count = 0;
};

// 添加或编辑愿望的对话框；书名为空时保存按钮不可用。
class WishDialog : public QDialog {
    Q_OBJECT
public:
    explicit WishDialog(QWidget *parent = nullptr);

    void setWish(const Wish &wish);
    QString wishTitle() const;
    QString wishAuthor() const;
    QString wishNote() const;

private:
    QLabel *m_heading = nullptr;
    QLineEdit *m_titleEdit = nullptr;
    QLineEdit *m_authorEdit = nullptr;
    QPlainTextEdit *m_noteEdit = nullptr;
    QPushButton *m_saveButton = nullptr;
};
