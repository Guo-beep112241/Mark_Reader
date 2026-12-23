#pragma once

#include "book.h"
#include "epubdocument.h"

#include <QByteArray>
#include <QList>
#include <QString>
#include <QStringList>

// 从本地文件夹导入后的统计，用于向用户说明这次同步做了什么。
struct FolderImportSummary {
    int imported = 0;
    int skippedDuplicates = 0;
    int removedDuplicates = 0;
    int failed = 0;
    QStringList warnings;
};

class LibraryStore {
public:
    explicit LibraryStore(QString dataDirectory);

    // 返回按最近阅读时间排序的书架列表。
    QList<Book> books() const;
    // 导入单本 TXT/EPUB，成功时返回新书 ID，失败时返回空字符串并写入 error。
    QString importTextFile(const QString &sourcePath, QString *error = nullptr);
    QString importEpubFile(const QString &sourcePath, QString *error = nullptr);
    // 扫描文件夹（含子文件夹）中的 TXT/EPUB，把书库里还没有的书导入进来。
    // 书名与正文高度重复的书只会保留一本；重复副本会被跳过或合并。
    bool importFolder(const QString &folderPath, FolderImportSummary *summary = nullptr,
                      QString *error = nullptr);
    // 合并书库中书名与正文高度重复的书，返回被合并掉的本数；失败返回 -1。
    int dedupe(QString *error = nullptr);
    // 默认同步来源：iCloud Drive 的“本机迁移/Documents/kindle”目录。
    static QString defaultSyncFolder();
    // 应用内书籍副本的完整路径。
    QString textPath(const Book &book) const;
    // 每本书的封面保存为 <id>-cover.png，文件名由书籍 ID 派生，便于查找和清理。
    QString coverPath(const Book &book) const;
    // 从书架移除书籍，同时删除应用内副本和封面；原文件不受影响。
    bool removeBook(const QString &bookId, QString *error = nullptr);
    // 保存阅读进度，并把这本书的最近阅读时间更新为当前时间。
    bool savePosition(const QString &bookId, int position, QString *error = nullptr);
    // 在指定位置添加书签，标签按书签数量自动编号。
    bool addBookmark(const QString &bookId, int position, QString *error = nullptr);
    // 保存一条划线笔记；引用不能为空，笔记内容可以为空。
    bool addAnnotation(const QString &bookId, int start, int end, const QString &quote,
                       const QString &note, QString *error = nullptr);

private:
    bool load(QString *error = nullptr);
    bool save(QString *error = nullptr) const;
    bool ensureCovers();
    bool writeCover(const Book &book, const QByteArray &preferredCover, QString *error = nullptr);
    void removeCover(const Book &book);
    QString insertBook(Book book, const QString &suffix, const QByteArray &contents,
                       const QByteArray &coverData, QString *error);
    bool mergeDuplicates(int *removed, QString *error);
    QString m_dataDirectory;
    QList<Book> m_books;
};
