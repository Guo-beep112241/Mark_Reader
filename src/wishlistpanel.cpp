#include "wishlistpanel.h"

#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QVBoxLayout>

WishlistPanel::WishlistPanel(QWidget *parent) : QFrame(parent)
{
    setObjectName(QStringLiteral("wishlistPanel"));
    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(14, 13, 14, 14);
    root->setSpacing(10);

    auto *header = new QHBoxLayout;
    header->setSpacing(6);
    auto *title = new QLabel(QStringLiteral("愿望清单"));
    title->setObjectName("wishlistTitle");
    m_countLabel = new QLabel;
    m_countLabel->setObjectName("wishlistCount");
    m_addButton = new QPushButton(QStringLiteral("＋ 添加"));
    m_addButton->setObjectName("wishAddButton");
    m_addButton->setToolTip(QStringLiteral("添加想读的书"));
    m_addButton->setCursor(Qt::PointingHandCursor);
    header->addWidget(title);
    header->addWidget(m_countLabel);
    header->addStretch(1);
    header->addWidget(m_addButton);
    root->addLayout(header);

    auto *scroll = new QScrollArea;
    scroll->setObjectName("wishScroll");
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    auto *content = new QWidget;
    content->setObjectName("wishContent");
    m_listLayout = new QVBoxLayout(content);
    m_listLayout->setContentsMargins(0, 0, 4, 0);
    m_listLayout->setSpacing(8);
    m_listLayout->addStretch(1);
    scroll->setWidget(content);
    root->addWidget(scroll, 1);

    connect(m_addButton, &QPushButton::clicked, this, &WishlistPanel::addRequested);
    setWishes({});
}

void WishlistPanel::setWishes(const QList<Wish> &wishes)
{
    // 先摘掉旧卡片再延迟销毁：移除按钮的信号处理里会同步刷新列表，
    // 不能在这个调用栈里直接删除正在发信号的按钮。
    while (QLayoutItem *item = m_listLayout->takeAt(0)) {
        if (QWidget *widget = item->widget()) {
            widget->hide();
            widget->setParent(nullptr);
            widget->deleteLater();
        }
        delete item;
    }

    m_count = wishes.size();
    m_countLabel->setText(m_count > 0 ? QStringLiteral("%1 本").arg(m_count) : QString());
    for (const Wish &wish : wishes) {
        auto *card = new QFrame;
        card->setObjectName("wishCard");
        card->setProperty("wishId", wish.id);
        auto *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(9, 7, 7, 8);
        cardLayout->setSpacing(2);

        auto *topRow = new QHBoxLayout;
        topRow->setSpacing(3);
        auto *title = new QLabel(wish.title);
        title->setObjectName("wishTitle");
        title->setTextFormat(Qt::PlainText);
        title->setWordWrap(true);
        auto *editButton = new QPushButton(QStringLiteral("✎"));
        editButton->setObjectName("wishEditButton");
        editButton->setToolTip(QStringLiteral("编辑"));
        editButton->setAccessibleName(QStringLiteral("编辑 %1").arg(wish.title));
        editButton->setCursor(Qt::PointingHandCursor);
        editButton->setFixedSize(22, 22);
        auto *removeButton = new QPushButton(QStringLiteral("×"));
        removeButton->setObjectName("wishRemoveButton");
        removeButton->setToolTip(QStringLiteral("移除"));
        removeButton->setAccessibleName(QStringLiteral("移除 %1").arg(wish.title));
        removeButton->setCursor(Qt::PointingHandCursor);
        removeButton->setFixedSize(22, 22);
        topRow->addWidget(title, 1);
        topRow->addWidget(editButton, 0, Qt::AlignTop);
        topRow->addWidget(removeButton, 0, Qt::AlignTop);
        cardLayout->addLayout(topRow);

        if (!wish.author.isEmpty()) {
            auto *author = new QLabel(wish.author);
            author->setObjectName("wishAuthor");
            author->setTextFormat(Qt::PlainText);
            author->setWordWrap(true);
            cardLayout->addWidget(author);
        }
        if (!wish.note.isEmpty()) {
            auto *note = new QLabel(wish.note);
            note->setObjectName("wishNote");
            note->setTextFormat(Qt::PlainText);
            note->setWordWrap(true);
            cardLayout->addWidget(note);
        }
        connect(editButton, &QPushButton::clicked, this, [this, wish] { emit editRequested(wish); });
        connect(removeButton, &QPushButton::clicked, this,
                [this, id = wish.id] { emit removeRequested(id); });
        m_listLayout->addWidget(card);
    }
    if (wishes.isEmpty()) {
        auto *empty = new QLabel(QStringLiteral("还没有想读的书"));
        empty->setObjectName("wishEmpty");
        empty->setAlignment(Qt::AlignCenter);
        empty->setWordWrap(true);
        empty->setContentsMargins(0, 18, 0, 18);
        m_listLayout->addWidget(empty);
    }
    m_listLayout->addStretch(1);
}

WishDialog::WishDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle(QStringLiteral("添加愿望"));
    setModal(true);
    setMinimumWidth(470);

    auto *root = new QVBoxLayout(this);
    root->setContentsMargins(28, 24, 28, 22);
    root->setSpacing(10);
    m_heading = new QLabel(QStringLiteral("添加愿望"));
    m_heading->setObjectName("dialogTitle");
    auto *subtitle = new QLabel(QStringLiteral("MARK READER · 愿望清单"));
    subtitle->setObjectName("dialogSubtitle");
    root->addWidget(m_heading);
    root->addWidget(subtitle);
    root->addSpacing(6);

    auto *form = new QFormLayout;
    form->setHorizontalSpacing(14);
    form->setVerticalSpacing(12);
    form->setLabelAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_titleEdit = new QLineEdit;
    m_titleEdit->setObjectName("wishTitleEdit");
    m_titleEdit->setMaxLength(40);
    m_authorEdit = new QLineEdit;
    m_authorEdit->setObjectName("wishAuthorEdit");
    m_authorEdit->setMaxLength(24);
    m_noteEdit = new QPlainTextEdit;
    m_noteEdit->setObjectName("wishNoteEdit");
    m_noteEdit->setTabChangesFocus(true);
    m_noteEdit->setFixedHeight(72);
    form->addRow(QStringLiteral("书名"), m_titleEdit);
    form->addRow(QStringLiteral("作者"), m_authorEdit);
    form->addRow(QStringLiteral("备注"), m_noteEdit);
    root->addLayout(form);
    root->addSpacing(4);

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
    connect(m_titleEdit, &QLineEdit::textChanged, this, [this] {
        m_saveButton->setEnabled(!m_titleEdit->text().trimmed().isEmpty());
    });
    m_saveButton->setEnabled(false);
}

void WishDialog::setWish(const Wish &wish)
{
    setWindowTitle(QStringLiteral("编辑愿望"));
    m_heading->setText(QStringLiteral("编辑愿望"));
    m_titleEdit->setText(wish.title);
    m_authorEdit->setText(wish.author);
    m_noteEdit->setPlainText(wish.note);
}

QString WishDialog::wishTitle() const
{
    return m_titleEdit->text().trimmed();
}

QString WishDialog::wishAuthor() const
{
    return m_authorEdit->text().trimmed();
}

QString WishDialog::wishNote() const
{
    return m_noteEdit->toPlainText().trimmed();
}
