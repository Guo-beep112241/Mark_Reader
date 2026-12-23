#pragma once

#include <QDateTime>
#include <QList>
#include <QString>
#include <QStringList>

// 书签：记录正文位置、自动生成的标签和时间。
struct Bookmark {
    QString id;
    int position = 0;
    QString label;
    QDateTime createdAt;
};

// 笔记：一段被划线的原文引用、可选的心得和记录时间。
struct Annotation {
    QString id;
    int start = 0;
    int end = 0;
    QString quote;
    QString note;
    QDateTime createdAt;
};

struct Book {
    QString id;
    QString title;
    QString storedFileName;
    int position = 0;
    int characterCount = 0;
    QDateTime lastRead;
    // 导入时来源文件的修改时间，用于合并重复副本时区分文件版本。
    QDateTime fileModifiedAt;
    QStringList chapterTitles;
    QList<int> chapterOffsets;
    QList<Bookmark> bookmarks;
    QList<Annotation> annotations;
};
