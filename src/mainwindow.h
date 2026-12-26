#pragma once

#include "librarystore.h"
#include "readerprofile.h"

#include <QHash>
#include <QMainWindow>
#include <QPixmap>

class QComboBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QPropertyAnimation;
class QPushButton;
class QStackedWidget;
class QTimer;
class AnnotationPanel;
class CoverGridDelegate;
class OrnamentRule;
class PaperWidget;
class ProfilePage;
class ReaderWidget;
class WishlistPanel;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void closeEvent(QCloseEvent *event) override;
    void changeEvent(QEvent *event) override;

private:
    enum PageIndex {
        ShelfIndex,
        ReaderIndex,
        ProfileIndex,
    };

    // 构建书架、阅读和个人信息三张页面并连接交互信号。
    void buildShelfPage();
    void buildReaderPage();
    void buildProfilePage();
    void connectSignals();

    void refreshShelf();
    void openBook(int row);
    void removeSelectedBook();
    void saveCurrentPosition();
    void reloadReaderMetadata(const Book &book);
    void applyTheme();
    void updateReaderFooter();
    void runSyncFolder();
    void chooseSyncFolder();
    void importSyncFolder(const QString &folderPath);
    QPixmap coverFor(const Book &book);

    void openSettings();
    void applyReaderFonts();
    void setNotePanelVisible(bool visible);
    void refreshAnnotationPanel();
    void beginAnnotation();
    void saveAnnotationFromPanel();
    void showSelectionNoteButton(const QString &text, int start, int end, const QRect &anchor);
    void hideSelectionNoteButton();

    // 个人信息页与愿望清单。
    void refreshProfile();
    void refreshWishlist();
    void showProfile();
    void leaveProfile();
    void editProfile();
    void addWish();
    void editWish(const Wish &wish);
    void removeWish(const QString &id);
    void updateAvatars();

    // 阅读计时：只统计阅读页在前台且有打开书籍时的时间，定期写入档案。
    bool isReadingActive() const;
    void updateReadingTimer();
    void recordReadingTick();
    void flushReadingTime();

    LibraryStore m_store;
    ReaderProfile m_profile;

    // 三张页面共用的容器与装饰。
    QStackedWidget *m_pages = nullptr;
    PaperWidget *m_shelfPage = nullptr;
    PaperWidget *m_readerPage = nullptr;
    ProfilePage *m_profilePage = nullptr;
    OrnamentRule *m_shelfRule = nullptr;
    OrnamentRule *m_readerRule = nullptr;

    // 书架页控件。
    QListWidget *m_shelf = nullptr;
    CoverGridDelegate *m_shelfDelegate = nullptr;
    QLabel *m_emptyState = nullptr;
    QLabel *m_shelfCount = nullptr;
    QPushButton *m_syncButton = nullptr;
    QPushButton *m_importButton = nullptr;
    QPushButton *m_openButton = nullptr;
    QPushButton *m_removeButton = nullptr;
    QPushButton *m_shelfAvatarButton = nullptr;
    WishlistPanel *m_wishlistPanel = nullptr;

    // 阅读页控件。
    ReaderWidget *m_reader = nullptr;
    QComboBox *m_chapters = nullptr;
    QComboBox *m_bookmarks = nullptr;
    QComboBox *m_pageMode = nullptr;
    QLineEdit *m_searchField = nullptr;
    QLabel *m_bookTitle = nullptr;
    QLabel *m_chapterLabel = nullptr;
    QLabel *m_readerFooter = nullptr;
    QLabel *m_readerHint = nullptr;
    QPushButton *m_backButton = nullptr;
    QPushButton *m_smallerButton = nullptr;
    QPushButton *m_largerButton = nullptr;
    QPushButton *m_themeButton = nullptr;
    QPushButton *m_settingsButton = nullptr;
    QPushButton *m_notesButton = nullptr;
    QPushButton *m_annotationButton = nullptr;
    QPushButton *m_addBookmarkButton = nullptr;
    QPushButton *m_searchButton = nullptr;
    QPushButton *m_selectionNoteButton = nullptr;
    QPushButton *m_readerAvatarButton = nullptr;

    // 笔记侧栏、定时保存和阅读状态。
    AnnotationPanel *m_notePanel = nullptr;
    QPropertyAnimation *m_noteAnimation = nullptr;
    QTimer *m_saveTimer = nullptr;
    QTimer *m_readingTimer = nullptr;
    int m_unsavedReadingSeconds = 0;
    int m_profileReturnIndex = ShelfIndex;
    QHash<QString, QPixmap> m_coverCache;
    QString m_currentBookId;
    QString m_chineseFont;
    QString m_latinFont;
    int m_fontSize = 18;
    bool m_darkTheme = false;
};
