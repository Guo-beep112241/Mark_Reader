#pragma once

#include <QDate>
#include <QMap>
#include <QWidget>

// 参考 GitHub 每日活跃度年表：一年内每周一列、每天一格，
// 颜色深浅由当天累计的阅读秒数决定；悬停格子会显示日期和阅读时长。
class ReadingHeatmap : public QWidget {
    Q_OBJECT
public:
    explicit ReadingHeatmap(QWidget *parent = nullptr);

    void setReadingSeconds(const QMap<QDate, int> &dailySeconds);
    // 以 today 作为热力图最后一天；跨天后调用可让图表自动向前滚动。
    void setToday(const QDate &today);
    void setDarkTheme(bool dark);

    QDate startDate() const { return m_start; }
    QDate endDate() const { return m_today; }
    int columnCount() const { return m_columns; }
    QRect cellRect(const QDate &date) const;
    QDate dateAt(const QPoint &point) const;
    QString tooltipFor(const QDate &date) const;
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override { return sizeHint(); }

protected:
    void paintEvent(QPaintEvent *event) override;
    bool event(QEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void leaveEvent(QEvent *event) override;

private:
    void rebuildRange();

    QMap<QDate, int> m_reading;
    QDate m_today;
    QDate m_start;
    int m_columns = 0;
    bool m_dark = false;
    QDate m_hover;
};
