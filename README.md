# Mark Reader

（开发中....）
面向 macOS 的 Qt 6 Widgets 电子书阅读器。支持 TXT/EPUB 导入、按最近阅读排序、封面卡片书架、从书架移除书籍、章节导航、书签、可自定义中英文字体、滚动/左右翻页、划词笔记侧栏、全文搜索、复古纸页/夜读主题、阅读位置恢复，以及个人信息页、阅读热力图和愿望清单。

## 界面与封面

书架以封面卡片展示藏书：EPUB 优先读取书内声明的封面图；TXT 或没有封面的书会按书名生成一张配色稳定的布面精装封面。旧书库中的书在启动时也会自动补齐封面，同步文件夹会把封面一起复制。

![复古书架](docs/screenshots/shelf-after.png)

阅读页使用羊皮纸底色和宋体排版，工具栏、按钮、下拉框、输入框、滚动条都沿用同一套烫金与暗红配色；右上角“夜读/晨读”可在纸页与暖色夜间主题之间切换。新版本在阅读页顶部加入翻页方式、字体设置和笔记入口。

![复古阅读页](docs/screenshots/reader-with-controls-after.png)

## 阅读设置、翻页与笔记

点阅读页右上角“设置”可以分别选择**中文字体**和**英文字体**，并调整字号。这里的“中英文分别设置”会真正按字符类型渲染：中文、中文标点和日韩文字使用中文字体，英文、数字和西文标点使用英文字体，而不是只换一个无法覆盖中文的字体名。字体候选来自本机已安装字体，换一台 Mac 后缺失的字体会自动回退。

![阅读设置](docs/screenshots/reader-settings-after.png)

把中文字体换成苹方、英文字体换成 Baskerville、字号调到 20 pt 后，正文会同时使用两套字体渲染：

![更换中英文字体后的阅读页](docs/screenshots/reader-fonts-after.png)

阅读页支持两种翻页方式：

- **滚动翻页**：保留滚轮和触控板滚动，适合连续阅读。
- **左右翻页**：每次翻一页，带横向滑动、书页边缘阴影和烫金分隔线组成的翻页动画；支持 `←` / `→`、`↑` / `↓`、`PageUp` / `PageDown`、空格和滚轮，点击正文左右边缘也能翻页。页脚会显示当前页和总页数。

![左右翻页](docs/screenshots/reader-page-mode-after.png)

翻页动画进行中的一帧：旧页向左退去，新页从右侧进入，中间是书页阴影。

![翻页动画中间帧](docs/screenshots/reader-page-turn-mid-after.png)

选中文字后，选区末尾会出现“＋ 笔记”浮标，点它或工具栏的“划词笔记”就会打开右侧笔记侧栏。侧栏上方是当前划线的引用、输入框和记录时间，下方是这本书的全部笔记；每条笔记都带 `yyyy-MM-dd HH:mm` 时间戳和当时的原文引用，点击卡片会跳回对应的划线，方便再次阅读时回忆“这句话是什么时候记下的”。

![划词浮标](docs/screenshots/reader-selection-after.png)

![笔记侧栏](docs/screenshots/reader-notes-after.png)

原来的批注弹窗和批注下拉列表已经移除，改成可以一直打开的侧栏：

| 改造前：批注弹窗 + 下拉列表 | 改造后：划词 + 侧栏 + 时间戳 |
| --- | --- |
| ![改造前的批注体验](docs/screenshots/reader-notes-before.png) | ![改造后的笔记侧栏](docs/screenshots/reader-notes-after.png) |

旧版“划线 / 批注”按钮弹出的输入框：

![旧版批注弹窗](docs/screenshots/reader-notes-popup-before.png)

## 个人信息、阅读热力图与愿望清单

书架页和阅读页右上角各有一枚圆形印章头像（取昵称首字），点击后进入“个人信息”页：上面是头像、昵称与简介，下面依次是累计阅读时长、连续阅读天数、最长连续天数和阅读天数，以及参考 GitHub 每日活跃度年表绘制的阅读热力图。热力图把最近一年画成每周一列、每天一格（最多 53 列 × 7 行）的网格，颜色由浅到深对应当天阅读时长（无记录 / 不足 15 分钟 / 不足 30 分钟 / 不足 60 分钟 / 1 小时及以上），悬停格子会显示日期和当天的阅读时长。

![个人信息页](docs/screenshots/profile-after.png)

![夜读主题下的个人信息页](docs/screenshots/profile-dark-after.png)

阅读时长只统计“阅读页在前台且已打开一本书”的时间：切换到书架、进入个人信息页、切到其他应用或关闭窗口时计时会暂停并落盘，连续阅读时每 15 秒保存一次；跨过零点后自动记到新的一天。个人资料在“编辑资料”里修改（昵称必填），保存在应用数据目录的 `profile.json` 中，与旧版 `library.json` 书库格式互不影响。

书架页右侧是“愿望清单”，用来记下之后想读的书：每条包含书名、作者和备注，通过“＋ 添加”新增，卡片上的 ✎ / × 修改或移除，空列表会显示一行占位文字。

| 改造前：主页只有书架 | 改造后：右侧增加愿望清单与头像入口 |
| --- | --- |
| ![改造前的书架主页](docs/screenshots/shelf-wishlist-before.png) | ![改造后的书架主页](docs/screenshots/shelf-wishlist-after.png) |

| 改造前：阅读页右上角没有头像入口 | 改造后：右上角头像进入个人信息页 |
| --- | --- |
| ![改造前的阅读页](docs/screenshots/reader-avatar-before.png) | ![改造后的阅读页](docs/screenshots/reader-avatar-after.png) |

![添加愿望对话框](docs/screenshots/wish-dialog-after.png)

![编辑资料对话框](docs/screenshots/profile-dialog-after.png)

## 构建与运行

需要 Qt 6（Widgets、Test）、libzip 和 CMake 3.21 或更新版本。Homebrew 环境可安装依赖：

```sh
brew install qt cmake libzip
```

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

在 macOS 上，应用构建为 `build/Mark Reader.app`。CMake 生成的应用包仍使用本机 Qt/libzip 运行库；若要把 Qt 运行库和插件一起复制进包（便于在未安装 Qt 的 Mac 上运行），执行：

```sh
macdeployqt "build/Mark Reader.app"
```

Homebrew 把 Qt Svg 作为独立组件安装；本项目只用 PNG/ICNS 图标，不需要 SVG 图标插件。`macdeployqt` 会尝试部署该可选插件并报出 `Cannot resolve rpath ... QtSvg`，删除这两个插件即可得到自包含的应用包：

```sh
xattr -cr "build/Mark Reader.app"
macdeployqt "build/Mark Reader.app" -no-codesign
rm -f "build/Mark Reader.app/Contents/PlugIns/iconengines/libqsvgicon.dylib" \
      "build/Mark Reader.app/Contents/PlugIns/imageformats/libqsvg.dylib"
codesign --force --deep --sign - "build/Mark Reader.app"
./tests/verify_app_bundle.sh "build/Mark Reader.app"
```

`tests/verify_app_bundle.sh` 会检查可执行文件、Qt 平台/图片插件、签名，以及所有动态库依赖是否已经改成 `@executable_path`/`@rpath` 或系统路径（不允许残留 `/opt/homebrew` 绝对路径）。`-no-codesign` 适合本地验证；上面的 ad-hoc 签名只能证明包结构完整。正式分发还需要 Developer ID 签名、公证并 stapling：这一步需要 Apple 开发者证书和 `notarytool` 凭据，仓库和本机环境都没有配置，因此尚未实际执行。

书籍副本、`library.json` 和 `profile.json`（个人资料、每日阅读秒数、愿望清单）保存在 Qt 的应用数据目录；字号、字体、翻页方式和主题偏好保存在系统应用设置中。笔记和书签随书保存在 `library.json`，笔记的记录时间使用本机时间。“同步文件夹”会把指定文件夹（含子文件夹）里的 TXT/EPUB 导入应用，默认来源是 iCloud Drive 的 `本机迁移/Documents/kindle`；右键按钮可更换文件夹。重复点击只会导入新书，书名和正文高度重复的副本会自动跳过或合并，只保留阅读痕迹最完整的一本；阅读痕迹完全相同时按来源文件修改时间决定保留哪本。来源文件在另一端被改写时，会作为新书并存，不会覆盖已有阅读记录。该功能不直接连接云服务，也不提供账号认证或后台自动同步。

| 改造前：同步 = 把书导出到文件夹 | 改造后：同步 = 从文件夹导入新书 |
| --- | --- |
| ![改造前的同步](docs/screenshots/sync-before.png) | ![改造后的同步](docs/screenshots/sync-after.png) |

## TXT 编码

TXT 目前只接受 UTF-8。GBK/GB18030 等中文旧编码会在导入时被拒绝，并提示先用文本编辑器另存为 UTF-8；没有静默替换字符。EPUB 内部的 OPF/XHTML 按各自的 XML 编码声明读取，封面可以是 EPUB2 的 `meta name="cover"` 或 EPUB3 的 `properties="cover-image"`。

## 从书架移除

选中书架上的书后点击“从书架移除”，确认后会删除应用内副本、封面、书签和批注，并从 `library.json` 移除记录；导入前的原文件不会被删除。若移除的正是当前打开的书，阅读页会清空并停止保存进度。

| 改造前：书架没有移除入口 | 改造后：选中书籍后可“从书架移除” |
| --- | --- |
| ![改造前的书架](docs/screenshots/shelf-remove-before.png) | ![改造后的书架](docs/screenshots/shelf-remove-after.png) |

![移除确认对话框](docs/screenshots/shelf-remove-dialog.png)

## 代码导览

- `MainWindow` 管理书架/阅读/个人信息三张页面的切换、按钮交互、阅读计时、设置持久化、笔记侧栏的打开/关闭和“从书架移除”入口。
- `ReaderWidget` 显示纯文本，保存滚动位置；负责中英文字体按字符覆盖、滚动/按页两种模式、键盘/滚轮/边缘点击翻页和横向翻页动画。
- `SettingsDialog` 收集中英文字体与字号，展示真实字体预览。
- `ReaderProfile` 读写 `profile.json`：昵称与简介、每日阅读秒数（含连续天数和热力档位计算）以及愿望清单。
- `ReadingHeatmap` 绘制一年阅读热力图、图例和格子悬停提示；`ProfilePage` / `ProfileDialog` 是个人信息页及“编辑资料”对话框；`WishlistPanel` / `WishDialog` 是书架右侧的愿望清单及添加/编辑对话框。
- `AnnotationPanel` 是右侧笔记侧栏：划词引用、笔记输入、带时间戳的历史笔记卡片和跳转。
- `EpubDocument` 读取 EPUB 容器、OPF spine、内嵌封面和 XHTML 章节，抽取纯文本供阅读；支持嵌套 OPF 路径、百分号编码、EPUB2/EPUB3 封面声明，并跳过空章节或单个损坏章节。
- `CoverArt` 生成布面精装封面；“封面文件缺失”会在加载书库时自动补回。
- `Theme` 集中管理纸色、墨色、烫金、热力图五档颜色、头像绘制、字体候选和全局样式表；`RetroWidgets` 绘制纸张背景与书架封面卡片。
- `LibraryStore` 导入 TXT/EPUB 应用内副本，以原子 JSON 文件保存书架、阅读进度、书签和批注（含记录时间）；`removeBook` 删除书籍记录、副本和封面；`importFolder` 从同步文件夹批量导入，并按书名和正文相似度合并重复书籍。
- `tests/test_librarystore.cpp` 验证导入、副本、书架重载、阅读进度、书签批注、书籍移除、EPUB 章节/封面/边界情况、主题样式、字体选择与中英文渲染、翻页、设置对话框、笔记侧栏、笔记保存、封面卡片、文件夹导入、来源文件修改时间与重复书籍合并，以及个人资料与愿望清单持久化、阅读时长统计与连续天数、热力图绘制与提示、个人信息页和阅读计时。`tests/verify_app_bundle.sh` 用于 macdeployqt 后的应用包验证。


