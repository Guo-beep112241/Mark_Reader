#pragma once

#include <QDate>
#include <QDateTime>
#include <QList>
#include <QMap>
#include <QMetaType>
#include <QString>

// 愿望清单里的一项：之后想读的书，书名必填，作者和备注可选。
struct Wish {
    QString id;
    QString title;
    QString author;
    QString note;
    QDateTime addedAt;
};
Q_DECLARE_METATYPE(Wish)

// 热力图深浅只表示当天阅读时长的档位：0 无记录，1 不足 15 分钟，
// 2 不足 30 分钟，3 不足 60 分钟，4 达到 1 小时。
int readingHeatLevel(int seconds);

// 读者的本地档案：昵称和简介、每天累计的阅读秒数，以及愿望清单。
// 数据保存在应用数据目录下的 profile.json，和书架数据分开，避免影响旧书库格式。
class ReaderProfile {
public:
    explicit ReaderProfile(QString dataDirectory);

    QString nickname() const { return m_nickname; }
    QString bio() const { return m_bio; }
    // 昵称不能为空；保存失败时恢复原值并写入 error。
    bool setProfile(const QString &nickname, const QString &bio, QString *error = nullptr);

    // 阅读时长先累计在内存里，由调用方定期调用 save() 落盘，避免每秒写文件。
    void addReadingSeconds(const QDate &date, int seconds);
    int readingSeconds(const QDate &date) const;
    int totalReadingSeconds() const;
    int readingDays() const;
    // 截至 today 的连续阅读天数；今天还没读时，从昨天开始往前数。
    int currentStreak(const QDate &today) const;
    int longestStreak() const;
    QMap<QDate, int> dailyReading() const { return m_dailyReading; }
    bool save(QString *error = nullptr) const;

    QList<Wish> wishes() const { return m_wishes; }
    // 书名不能为空；成功时返回愿望 ID，失败时返回空字符串并写入 error。
    QString addWish(const QString &title, const QString &author, const QString &note,
                    QString *error = nullptr);
    bool updateWish(const QString &id, const QString &title, const QString &author,
                    const QString &note, QString *error = nullptr);
    bool removeWish(const QString &id, QString *error = nullptr);

private:
    void load();
    QString filePath() const;
    bool write(QString *error) const;

    QString m_dataDirectory;
    QString m_nickname = QStringLiteral("书友");
    QString m_bio;
    QMap<QDate, int> m_dailyReading;
    QList<Wish> m_wishes;
};
