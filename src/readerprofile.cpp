#include "readerprofile.h"

#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>
#include <QUuid>

namespace {
QJsonObject wishToJson(const Wish &wish)
{
    return QJsonObject{{"id", wish.id},
                       {"title", wish.title},
                       {"author", wish.author},
                       {"note", wish.note},
                       {"addedAt", wish.addedAt.toString(Qt::ISODate)}};
}

bool requireWishTitle(const QString &title, QString *error)
{
    if (!title.trimmed().isEmpty()) return true;
    if (error) *error = QStringLiteral("请填写书名。");
    return false;
}
}

int readingHeatLevel(int seconds)
{
    if (seconds <= 0) return 0;
    if (seconds < 15 * 60) return 1;
    if (seconds < 30 * 60) return 2;
    if (seconds < 60 * 60) return 3;
    return 4;
}

ReaderProfile::ReaderProfile(QString dataDirectory) : m_dataDirectory(std::move(dataDirectory))
{
    QDir().mkpath(m_dataDirectory);
    load();
}

QString ReaderProfile::filePath() const
{
    return QDir(m_dataDirectory).filePath(QStringLiteral("profile.json"));
}

void ReaderProfile::load()
{
    QFile file(filePath());
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) return;
    QJsonParseError parseError;
    const QJsonDocument document = QJsonDocument::fromJson(file.readAll(), &parseError);
    if (parseError.error != QJsonParseError::NoError || !document.isObject()) return;
    const QJsonObject root = document.object();

    const QString nickname = root.value("nickname").toString().trimmed();
    if (!nickname.isEmpty()) m_nickname = nickname;
    m_bio = root.value("bio").toString().trimmed();

    m_dailyReading.clear();
    const QJsonObject daily = root.value("dailyReadingSeconds").toObject();
    for (auto entry = daily.constBegin(); entry != daily.constEnd(); ++entry) {
        const QDate date = QDate::fromString(entry.key(), Qt::ISODate);
        const int seconds = entry.value().toInt();
        if (date.isValid() && seconds > 0) m_dailyReading.insert(date, seconds);
    }

    m_wishes.clear();
    for (auto entry : root.value("wishes").toArray()) {
        const QJsonObject object = entry.toObject();
        Wish wish;
        wish.id = object.value("id").toString();
        wish.title = object.value("title").toString().trimmed();
        wish.author = object.value("author").toString().trimmed();
        wish.note = object.value("note").toString().trimmed();
        wish.addedAt = QDateTime::fromString(object.value("addedAt").toString(), Qt::ISODate);
        if (wish.id.isEmpty() || wish.title.isEmpty()) continue;
        m_wishes.append(wish);
    }
}

bool ReaderProfile::write(QString *error) const
{
    QJsonObject root;
    root.insert("nickname", m_nickname);
    root.insert("bio", m_bio);
    QJsonObject daily;
    for (auto entry = m_dailyReading.constBegin(); entry != m_dailyReading.constEnd(); ++entry)
        daily.insert(entry.key().toString(Qt::ISODate), entry.value());
    root.insert("dailyReadingSeconds", daily);
    QJsonArray wishes;
    for (const Wish &wish : m_wishes) wishes.append(wishToJson(wish));
    root.insert("wishes", wishes);

    QSaveFile file(filePath());
    if (!file.open(QIODevice::WriteOnly) || file.write(QJsonDocument(root).toJson()) < 0
        || !file.commit()) {
        if (error) *error = file.errorString();
        return false;
    }
    return true;
}

bool ReaderProfile::save(QString *error) const
{
    return write(error);
}

bool ReaderProfile::setProfile(const QString &nickname, const QString &bio, QString *error)
{
    const QString trimmedNickname = nickname.trimmed();
    const QString trimmedBio = bio.trimmed();
    if (trimmedNickname.isEmpty()) {
        if (error) *error = QStringLiteral("请填写昵称。");
        return false;
    }
    const QString previousNickname = m_nickname;
    const QString previousBio = m_bio;
    m_nickname = trimmedNickname;
    m_bio = trimmedBio;
    if (write(error)) return true;
    m_nickname = previousNickname;
    m_bio = previousBio;
    return false;
}

void ReaderProfile::addReadingSeconds(const QDate &date, int seconds)
{
    if (!date.isValid() || seconds <= 0) return;
    m_dailyReading[date] += seconds;
}

int ReaderProfile::readingSeconds(const QDate &date) const
{
    return m_dailyReading.value(date, 0);
}

int ReaderProfile::totalReadingSeconds() const
{
    int total = 0;
    for (int seconds : m_dailyReading) total += qMax(0, seconds);
    return total;
}

int ReaderProfile::readingDays() const
{
    int days = 0;
    for (int seconds : m_dailyReading)
        if (seconds > 0) ++days;
    return days;
}

int ReaderProfile::currentStreak(const QDate &today) const
{
    if (!today.isValid()) return 0;
    QDate day = readingSeconds(today) > 0 ? today : today.addDays(-1);
    int streak = 0;
    while (readingSeconds(day) > 0) {
        ++streak;
        day = day.addDays(-1);
    }
    return streak;
}

int ReaderProfile::longestStreak() const
{
    int longest = 0;
    int run = 0;
    QDate previous;
    for (auto entry = m_dailyReading.constBegin(); entry != m_dailyReading.constEnd(); ++entry) {
        if (entry.value() <= 0) continue;
        if (previous.isValid() && previous.addDays(1) == entry.key()) {
            ++run;
        } else {
            run = 1;
        }
        previous = entry.key();
        longest = qMax(longest, run);
    }
    return longest;
}

QString ReaderProfile::addWish(const QString &title, const QString &author, const QString &note,
                               QString *error)
{
    const QString trimmedTitle = title.trimmed();
    if (!requireWishTitle(trimmedTitle, error)) return {};
    Wish wish;
    wish.id = QUuid::createUuid().toString(QUuid::WithoutBraces);
    wish.title = trimmedTitle;
    wish.author = author.trimmed();
    wish.note = note.trimmed();
    wish.addedAt = QDateTime::currentDateTime();
    m_wishes.append(wish);
    if (!write(error)) {
        m_wishes.removeLast();
        return {};
    }
    return wish.id;
}

bool ReaderProfile::updateWish(const QString &id, const QString &title, const QString &author,
                               const QString &note, QString *error)
{
    for (Wish &wish : m_wishes) {
        if (wish.id != id) continue;
        const QString trimmedTitle = title.trimmed();
        if (!requireWishTitle(trimmedTitle, error)) return false;
        const Wish previous = wish;
        wish.title = trimmedTitle;
        wish.author = author.trimmed();
        wish.note = note.trimmed();
        if (write(error)) return true;
        wish = previous;
        return false;
    }
    if (error) *error = QStringLiteral("找不到这条愿望。");
    return false;
}

bool ReaderProfile::removeWish(const QString &id, QString *error)
{
    for (int index = 0; index < m_wishes.size(); ++index) {
        if (m_wishes.at(index).id != id) continue;
        const Wish removed = m_wishes.takeAt(index);
        if (write(error)) return true;
        m_wishes.insert(index, removed);
        return false;
    }
    if (error) *error = QStringLiteral("找不到这条愿望。");
    return false;
}
