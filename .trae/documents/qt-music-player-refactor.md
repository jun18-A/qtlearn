# QTmusic 项目重构计划

## 概述
参照 lab/qtdev（QML 架构）和 lab/freetext（CMake 构建）的代码风格，重构 musicplayer/QTmusic 项目，保留 C++ 后端类。

## 当前状态分析

### 现有文件结构
```
QTmusic/
├── main.cpp                          # 入口文件
├── CMakeLists.txt                    # 构建配置
├── src/
│   ├── musicmanager.cpp/h           # 音乐管理器（占位符）
│   ├── playlistmodel.cpp/h          # 播放列表模型（占位符）
│   └── metadatareader.cpp/h         # 元数据读取器（占位符）
└── qml/
    ├── Main.qml                     # 主窗口（当前只有 InputPanel）
    ├── components/
    │   ├── ControlBar.qml           # 控制栏
    │   ├── PlaylistView.qml         # 播放列表视图
    │   ├── ProgressBar.qml          # 进度条
    │   └── VolumeSlider.qml         # 音量滑块
    └── styles/
        └── Style.qml                # 样式单例
```

### 参考架构

**qtdev 架构（纯 QML）：**
- `Window.qml` - 主窗口，包含菜单栏、工具栏、内容区域
- `Content.qml` - 内容区域，包含 Player 和 Dialogs
- `Actions.qml` - 定义 Action（打开、保存、退出、关于）
- `Dialogs.qml` - 对话框（文件打开、保存、关于）
- `Player.qml` - MediaPlayer 封装
- `musicplayer.js` - JavaScript 控制器

**freetext 架构（CMake）：**
- 使用 `qt_add_executable` 创建可执行目标
- 使用 `target_sources` 组织源文件
- 清晰的目录结构和依赖管理

## 重构方案

### 1. QML 架构重构（参照 qtdev）

**删除：**
- `qml/Main.qml`（重命名为 Window.qml）
- `qml/components/` 目录（组件将整合到新的架构中）
- `qml/styles/` 目录（样式可后续添加）

**新建：**
- `qml/Window.qml` - 主窗口（ApplicationWindow）
  - 菜单栏：文件（打开、退出）、帮助（关于）
  - 工具栏：打开按钮
  - 内容区域：Content 组件
  - 导入 Controller（musicplayer.js）

- `qml/Content.qml` - 内容区域
  - 包含 Player（MediaPlayer 封装）
  - 包含 Dialogs（对话框）
  - 包含播放列表视图
  - 包含控制栏（播放、暂停、进度条、音量）

- `qml/Actions.qml` - 定义 Action
  - open: 打开音频文件
  - quit: 退出应用
  - about: 关于对话框

- `qml/Dialogs.qml` - 对话框
  - fileOpen: 文件打开对话框（选择音频文件）
  - about: 关于对话框

- `qml/Player.qml` - MediaPlayer 封装
  - 包含 AudioOutput
  - 暴露播放状态、进度、音量等属性

- `qml/musicplayer.js` - JavaScript 控制器
  - initial(): 初始化
  - open(): 打开文件对话框
  - play(): 播放
  - pause(): 暂停

### 2. C++ 后端增强

**MusicManager (增强)：**
- 继承 QObject
- 管理播放状态（playing, paused, stopped）
- 管理当前播放索引
- 提供 Q_INVOKABLE 方法供 QML 调用
- 发射信号通知 QML 状态变化

**PlaylistModel (增强)：**
- 继承 QAbstractListModel
- 管理歌曲列表（标题、艺术家、路径、时长）
- 提供 addSong, removeSong 等方法
- 实现 data(), rowCount(), roleNames() 等虚函数

**MetadataReader (增强)：**
- 继承 QObject
- 提供 readMetadata(url) 方法读取音频元数据
- 返回标题、艺术家、专辑、时长等信息
- 使用 Qt Multimedia 的 MediaPlayer 获取元数据

### 3. C++ 与 QML 集成

**main.cpp 修改：**
- 创建 MusicManager、PlaylistModel、MetadataReader 实例
- 使用 `engine.rootContext()->setContextProperty()` 注册到 QML
- 加载 Window.qml

### 4. CMakeLists.txt 重构（参照 freetext）

```cmake
cmake_minimum_required(VERSION 4.3.2)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(QTmusic VERSION 0.1 LANGUAGES CXX)

find_package(Qt6 REQUIRED COMPONENTS Quick Multimedia)
qt_standard_project_setup(REQUIRES 6.11)

# 创建可执行目标
qt_add_executable(appQTmusic
    main.cpp
    src/musicmanager.cpp
    src/musicmanager.h
    src/playlistmodel.cpp
    src/playlistmodel.h
    src/metadatareader.cpp
    src/metadatareader.h
)

# 包含头文件路径
target_include_directories(appQTmusic PRIVATE src)

# C++ 标准
target_compile_features(appQTmusic PRIVATE cxx_std_23)

# 链接库
target_link_libraries(appQTmusic
    PRIVATE
        Qt6::Quick
        Qt6::Multimedia
)

# QML 模块定义
qt_add_qml_module(appQTmusic
    URI QTmusic
    VERSION 1.0
    QML_FILES
        qml/Window.qml
        qml/Content.qml
        qml/Actions.qml
        qml/Dialogs.qml
        qml/Player.qml
        qml/musicplayer.js
    RESOURCES
        resources/qml.qrc
)

# 设置 AUTOMOC
set_target_properties(appQTmusic PROPERTIES
    AUTOMOC ON
)

# 安装相关
include(GNUInstallDirs)
install(TARGETS appQTmusic
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
```

## 实施步骤

### 步骤 1：重构 C++ 后端
1. 增强 `src/musicmanager.h/cpp` - 添加播放控制功能
2. 增强 `src/playlistmodel.h/cpp` - 实现 QAbstractListModel
3. 增强 `src/metadatareader.h/cpp` - 添加元数据读取功能

### 步骤 2：重构 QML 架构
1. 删除旧的 QML 文件（Main.qml, components/, styles/）
2. 创建 `qml/Window.qml` - 主窗口
3. 创建 `qml/Content.qml` - 内容区域
4. 创建 `qml/Actions.qml` - Action 定义
5. 创建 `qml/Dialogs.qml` - 对话框
6. 创建 `qml/Player.qml` - MediaPlayer 封装
7. 创建 `qml/musicplayer.js` - JavaScript 控制器

### 步骤 3：修改 main.cpp
1. 创建 C++ 对象实例
2. 注册到 QML 上下文
3. 加载 Window.qml

### 步骤 4：重构 CMakeLists.txt
1. 参照 freetext 风格重写构建配置
2. 确保 AUTOMOC 正确配置
3. 更新 QML_FILES 列表

### 步骤 5：更新资源文件
1. 更新 `resources/qml.qrc` 包含新的 QML 文件

## 预期结果

### 新文件结构
```
QTmusic/
├── main.cpp
├── CMakeLists.txt
├── src/
│   ├── musicmanager.cpp/h           # 增强的音乐管理器
│   ├── playlistmodel.cpp/h          # 增强的播放列表模型
│   └── metadatareader.cpp/h         # 增强的元数据读取器
├── qml/
│   ├── Window.qml                   # 主窗口
│   ├── Content.qml                  # 内容区域
│   ├── Actions.qml                  # Action 定义
│   ├── Dialogs.qml                  # 对话框
│   ├── Player.qml                   # MediaPlayer 封装
│   └── musicplayer.js               # JavaScript 控制器
└── resources/
    └── qml.qrc                      # QML 资源文件
```

### 功能特性
- 可以通过菜单/工具栏打开音频文件
- 可以播放、暂停音频
- 显示播放列表
- 显示播放进度和音量控制
- 显示音频元数据（标题、艺术家）
- 关于对话框

## 验证步骤

1. **构建验证**：确保 CMake 配置正确，项目可以成功构建
2. **运行验证**：应用可以启动，显示主窗口
3. **功能验证**：
   - 可以打开音频文件对话框
   - 可以选择并加载音频文件
   - 可以播放/暂停音频
   - 播放列表可以显示歌曲信息
   - 进度条和音量控制可以工作
