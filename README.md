# VideoPlayer

基于 FFmpeg 的视频解码与播放插件，支持本地文件、在线流与监控流（RTSP 等）播放。
An FFmpeg-based video decode and playback plugin supporting local files, online
streams and surveillance streams (RTSP and similar).

## 平台 / Platforms

Win64 · Linux（见 `VideoPlayer.uplugin` 的 `PlatformAllowList`）

## 模块 / Modules

| 模块 | 类型 | 说明 |
|---|---|---|
| `VideoPlayer` | Runtime（PreDefault） | UMG 控件与蓝图函数库：`UVideoPlayer`、`UVideoPlayerFuncLib` |
| `VideoPlayerCore` | Runtime（Default） | 解码核心：控制接口、渲染缓冲、音频、FFmpeg 动态装载 |
| `VideoPlayerBuildGuide` | External | 构建期辅助：产物拷贝与打包配置 |
| `VideoPlayerFfmpeg` | External | FFmpeg 第三方库的引入与运行时依赖声明 |

## 目录 / Layout

```
VideoPlayer.uplugin          插件描述符
Config/FilterPlugin.ini      打包随附清单
Resources/Icon128.png        图标
Source/
  VideoPlayer/               模块：UMG 控件 + 蓝图函数库
  VideoPlayerCore/           模块：解码核心
  ThirdParty/
    VideoPlayerBuildGuide/   构建辅助（External）
    VideoPlayerFfmpeg/       FFmpeg 头文件与库（Win64 / Linux）
LICENSE                      许可声明（MIT）
```

## 主要接口 / Key interfaces

`Source/VideoPlayerCore/Public/` 下的公共头文件：

- `VideoPlayerControl.h` — 控制接口 `UVideoPlayerControl`，含 `GetControl()` 等命名空间函数
- `VideoPlayerFFmpeg.h` — FFmpeg 函数指针装载接口，供外部模块直接调用
- `VideoPlayerOption.h` — 播放选项 `FVideoPlayerOption`（缓存包数、硬件解码、循环、静音等）
- `VideoPlayerWidget.h` / `VideoPlayerActor.h` — Slate 控件与声音 Actor

## 配置 / Configuration

播放器的可调项从 INI 读取，节名为 `[VideoPlayer]`：

| 键 | 类型 | 说明 |
|---|---|---|
| `fast_play` | bool | 快速播放模式 |
| `auto_size` | bool | 按视频尺寸自动适配 |

## 许可 / License

本项目以 MIT 许可证发布，详见 `LICENSE`。

Released under the MIT License. See `LICENSE` for details.
