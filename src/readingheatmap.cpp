#include "readingheatmap.h"

#include "readerprofile.h"
#include "theme.h"

#include <QFontMetrics>
#include <QHelpEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QToolTip>

namespace {
// 格子、间隙和四周留白都以逻辑像素计；尺寸在 900×640 的最小窗口里也能完整放下一年。
constexpr int kCell = 11;
constexpr int kGap = 3;
constexpr int kPitch = kCell + kGap;
constexpr int kLeft = 24;
constexpr int kTop = 18;
constexpr int kRight = 22;
constexpr int kBottom = 24;
constexpr int kRows = 7;
constexpr int kDayCount = 364;
}

ReadingHeatmap::ReadingHeatmap(QWidget *parent) : QWidget(parent)
{
    setObjectName(QStringLiteral("readingHeatmap"));
    setMouseTracking(true);
    m_today = QDate::currentDate();
    rebuildRange();
    setFixedSize(sizeHint());
}

void ReadingHeatmap::setReadingSeconds(const QMap<QDate, int> &dailySeconds)
{
    m_reading = dailySeconds;
    update();
}

void ReadingHeatmap::setToday(const QDate &today)
{
    const QDate normalized = today.isValid() ? today : QDate::currentDate();
    if (normalized == m_today) return;
    m_today = normalized;
    rebuildRange();
    setFixedSize(sizeHint());
    update();
}

void ReadingHeatmap::rebuildRange()
{
    // 覆盖最近约一年：从 364 天前所在周的周一开始，到今天所在的周结束。
    const QDate earliest = m_today.addDays(-kDayCount);
    m_start = earliest.addDays(-(earliest.dayOfWeek() - 1));
    m_columns = static_cast<int>(m_start.daysTo(m_today) / 7) + 1;
}

void ReadingHeatmap::setDarkTheme(bool dark)
{
    if (m_dark == dark) return;
    m_dark = dark;
    update();
}

QSize ReadingHeatmap::sizeHint() const
{
    return QSize(kLeft + m_columns * kPitch - kGap + kRight,
                 kTop + kRows * kPitch - kGap + kBottom);
}

QRect ReadingHeatmap::cellRect(const QDate &date) const
{
    if (!date.isValid() || date < m_start || date > m_today) return {};
    const int days = static_cast<int>(m_start.daysTo(date));
    return QRect(kLeft + (days / 7) * kPitch, kTop + (days % 7) * kPitch, kCell, kCell);
}

QDate ReadingHeatmap::dateAt(const QPoint &point) const
{
    if (point.x() < kLeft || point.y() < kTop) return {};
    const int column = (point.x() - kLeft) / kPitch;
    const int row = (point.y() - kTop) / kPitch;
    if (column < 0 || column >= m_columns || row < 0 || row >= kRows) return {};
    const QDate date = m_start.addDays(column * 7 + row);
    if (date > m_today) return {};
    // 落在格子之间的空隙里不算命中。
    if (!cellRect(date).contains(point)) return {};
    return date;
}

QString ReadingHeatmap::tooltipFor(const QDate &date) const
{
    if (!date.isValid() || date < m_start || date > m_today) return {};
    const QString day = date.toString(QStringLiteral("yyyy-MM-dd"));
    const int seconds = m_reading.value(date, 0);
    if (seconds <= 0) return QStringLiteral("%1 · 未阅读").arg(day);
    const int minutes = seconds / 60;
    if (minutes < 1) return QStringLiteral("%1 · 阅读不足 1 分钟").arg(day);
    if (minutes < 60) return QStringLiteral("%1 · 阅读 %2 分钟").arg(day).arg(minutes);
    if (minutes % 60 == 0) return QStringLiteral("%1 · 阅读 %2 小时").arg(day).arg(minutes / 60);
    return QStringLiteral("%1 · 阅读 %2 小时 %3 分钟").arg(day).arg(minutes / 60).arg(minutes % 60);
}

void ReadingHeatmap::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    const Theme::Palette colors = Theme::palette(m_dark);
    const QFont labelFont = Theme::uiFont(9);
    painter.setFont(labelFont);
    painter.setPen(colors.inkMuted);

    // 每个月的第一列上方标出月份；相邻月份至少隔四列，不会重叠。
    int previousMonth = -1;
    for (int column = 0; column < m_columns; ++column) {
        const int month = m_start.addDays(column * 7).month();
        if (column == 0 || month != previousMonth)
            painter.drawText(QRect(kLeft + column * kPitch - 1, 0, 42, kTop),
                             Qt::AlignLeft | Qt::AlignVCenter, QStringLiteral("%1月").arg(month));
        previousMonth = month;
    }

    // 只在周一、周三、周五左侧标星期，保持年份图表清爽。
    const QString weekdayLabels[kRows] = {QStringLiteral("一"), QString(), QStringLiteral("三"), QString(),
                                          QStringLiteral("五"), QString(), QString()};
    for (int row = 0; row < kRows; ++row) {
        if (weekdayLabels[row].isEmpty()) continue;
        painter.drawText(QRect(0, kTop + row * kPitch - 1, kLeft - 7, kCell + 2),
                         Qt::AlignRight | Qt::AlignVCenter, weekdayLabels[row]);
    }

    QColor emptyBorder = colors.border;
    emptyBorder.setAlpha(110);
    for (int column = 0; column < m_columns; ++column) {
        for (int row = 0; row < kRows; ++row) {
            const QDate date = m_start.addDays(column * 7 + row);
            if (date > m_today) continue;
            const int level = readingHeatLevel(m_reading.value(date, 0));
            const QRectF cell(kLeft + column * kPitch, kTop + row * kPitch, kCell, kCell);
            painter.setBrush(Theme::heatColor(level, m_dark));
            painter.setPen(level == 0 ? QPen(emptyBorder, 0.8) : QPen(Qt::NoPen));
            painter.drawRoundedRect(cell, 2.0, 2.0);
            if (date == m_hover) {
                painter.setBrush(Qt::NoBrush);
                painter.setPen(QPen(colors.gold, 1.4));
                painter.drawRoundedRect(cell.adjusted(-1.5, -1.5, 1.5, 1.5), 3.0, 3.0);
            }
        }
    }

    // 右下角的图例用同样的五档颜色解释“少 → 多”。
    const QFontMetrics metrics(labelFont);
    const int legendY = kTop + kRows * kPitch - kGap + 6;
    const QString less = QStringLiteral("少");
    const QString more = QStringLiteral("多");
    painter.setPen(colors.inkMuted);
    painter.drawText(QRect(kLeft, legendY - 2, metrics.horizontalAdvance(less) + 2, kCell + 4),
                     Qt::AlignLeft | Qt::AlignVCenter, less);
    int x = kLeft + metrics.horizontalAdvance(less) + 6;
    for (int level = 0; level <= 4; ++level) {
        painter.setBrush(Theme::heatColor(level, m_dark));
        painter.setPen(level == 0 ? QPen(emptyBorder, 0.8) : QPen(Qt::NoPen));
        painter.drawRoundedRect(QRectF(x, legendY, kCell, kCell), 2.0, 2.0);
        x += kPitch;
    }
    painter.setPen(colors.inkMuted);
    painter.drawText(QRect(x + 2, legendY - 2, metrics.horizontalAdvance(more) + 2, kCell + 4),
                     Qt::AlignLeft | Qt::AlignVCenter, more);
}

bool ReadingHeatmap::event(QEvent *event)
{
    if (event->type() == QEvent::ToolTip) {
        auto *help = static_cast<QHelpEvent *>(event);
        const QString tip = tooltipFor(dateAt(help->pos()));
        if (tip.isEmpty()) {
            QToolTip::hideText();
            event->ignore();
        } else {
            QToolTip::showText(help->globalPos(), tip, this);
        }
        return true;
    }
    return QWidget::event(event);
}

void ReadingHeatmap::mouseMoveEvent(QMouseEvent *event)
{
    const QDate hovered = dateAt(event->position().toPoint());
    if (hovered != m_hover) {
        m_hover = hovered;
        update();
    }
    QWidget::mouseMoveEvent(event);
}

void ReadingHeatmap::leaveEvent(QEvent *event)
{
    if (m_hover.isValid()) {
        m_hover = QDate();
        update();
    }
    QWidget::leaveEvent(event);
}
