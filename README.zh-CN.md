# Kerosene 简体中文

[English README](README.en.md)

这是基于 Kerosene v0.9.1-alpha 的社区汉化分支。Kerosene 是 GTA VI 故事模式的离线修改器，本分支面向通过 Larp 运行 Xbox Series 1.0.2.1 的玩家。

## 汉化范围

- 主菜单、子菜单和常用选项提供简体中文，并在菜单中显示对应的英文名称。
- 游戏内操作通知使用简体中文，例如载具生成、保镖状态、通缉等级、武器和服装操作。
- 部分长说明和动态内容仍会显示英文。公开分支的物品目录沿用上游数据。

## 在 Larp 中使用

1. 从[上游发布页](https://github.com/ACDevkit/Kerosene/releases/tag/v0.9.1-alpha)下载 0.9.1-alpha 的 Larp 专用包，按[上游安装说明](README.en.md#install)安装。
2. 在本分支的源码目录运行 `build.bat`。构建需要 Visual Studio 2022 或更新版本，以及「使用 C++ 的桌面开发」组件。
3. 退出游戏，备份现有的 `Larp/mods/Kerosene.asi`，再用 `build/Kerosene.asi` 替换。
4. 重新启动游戏，按默认的 **F5** 打开菜单。设置过菜单热键的玩家继续使用自己配置的按键。

更多功能、兼容性和故障排查说明见[英文 README](README.en.md)。原项目由 [ACDevkit 和 Kerosene 贡献者](https://github.com/ACDevkit/Kerosene)维护，许可见 [LICENSE](LICENSE)。
