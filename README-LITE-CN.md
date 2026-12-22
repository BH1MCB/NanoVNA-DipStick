# DipStick Lite 简体中文版 / Simplified Chinese community fork

这是由 **BH1MCB** 独立维护的非官方简体中文修改版，修改仅在 **`BH1MCB/NanoVNA-DipStick` 的 `lite-cn` 分支**维护，不向上游仓库推送，也不代表原作者或上游项目发布。这个分支的修改和问题请反馈到本 Fork。This is an independently maintained, unofficial fork; it is not an upstream release or endorsement.

适用设备：**2.8 英寸 NanoVNA-H（STM32F072），标准 Lite，支持 SD 卡**。不用于 NanoVNA-H4，也不是无 SD 的 `SMITH=1` 版。

## 上游与许可证 / Upstream and license

基于 [HamRadioDude/NanoVNA-DipStick](https://github.com/HamRadioDude/NanoVNA-DipStick) 的 [`lite-0.18-test4`](https://github.com/HamRadioDude/NanoVNA-DipStick/tree/lite-0.18-test4)，提交 `e1b507d2f854a7e48b6cbbe6fa812bd249b18bc2`。感谢 DipStick 上游维护者与贡献者，以及 [DiSlord/NanoVNA-D](https://github.com/DiSlord/NanoVNA-D) 和 [ttrftech/NanoVNA](https://github.com/ttrftech/NanoVNA)（edy555）。

固件整体按 GNU GPL v3 分发；保留上游原始 [LICENSE](LICENSE)、源码文件中的版权和许可声明，以及原文件已授予的「v3 或后续版本」选择权。独立第三方文件以各自声明为准。软件按现状提供，不作担保。Firmware is provided without warranty; see [LICENSE](LICENSE).

- ChibiOS：保留 [ChibiOS/license.txt](ChibiOS/license.txt) 和原模块文件头，不将根许可证统一覆盖到全部第三方文件。
- FatFs R0.14b：保留 [FatFs/ff.c](FatFs/ff.c) 中 ChaN 的版权、许可条件和免责声明。
- 上游内置字形：保留并补齐 [vna_modules/FONTS-LICENSE.md](vna_modules/FONTS-LICENSE.md)（Atkinson Hyperlegible、DejaVu / Bitstream Vera），包含 Bitstream 版权和商标声明；发布固件时随包附此文件。另行生成的中文点阵不沿用这一文件作为许可依据。
- 本分支新增的字库加载代码、生成脚本和翻译词表按 GPL-3.0-or-later 提供；由 OFL 字体生成的点阵部分仍适用 OFL 1.1。固件「设置 → 关于」保留上游署名，并增加非官方修改版、无担保、再分发及 GPL 正文位置提示。
- 固件对象码发布时，在同一下载页面提供对应完整源码的免费访问（含构建和安装所需源码、脚本及许可证）。不能以原作者未修改的源码链接代替本分支对应源码。
- 本地 Windows 系统黑体生成的 `CN.FON`、其字形图册和预览不在本源码准备包中；复用字体素材前请核对其分发许可。Windows DFU 工具、驱动和个人设备 Flash 备份也不在本次新增文件中。

## 修改声明 / Modification notice

修改维护者：**BH1MCB**。首版源码提交：`1f9bf00`；修改整理日期：**2026-12-21**。下表只列本 Fork 相对上游 `lite-0.18-test4` 的新增或修改内容。上游原有功能、版权与署名不归为本 Fork 的新增成果。

| 部分 | 改动 |
|---|---|
| `vna_modules/dtl_ui.c` | 240×320 竖屏一页八宫格，旋钮/触屏导航、选中格琥珀高亮，顶栏设备时钟和估算电量、底栏可保存呼号、主菜单小字号。接入菜单、提示、校准和多行汉化；操作键「确认」与校准件「开路」分开。 |
| `vna_modules/dtl_cn.c`、`.h`；`Makefile` | 新增 SD 卡 CNF2 加载与英文回退，双尺寸点阵与翻译查表。标准 F072 构建编入字库加载；无 SD 变体使用空实现。 |
| `data_storage.c`、`nanovna.h` | 呼号最多 12 位，独立校验记录附在原配置前缀之后；原校准槽地址不变。旧固件重新保存设置可能擦除呼号记录。 |
| `main.c` | 新增 `capture portrait` USB 实际 LCD 回读（240×320 RGB565BE）；新增 `cn_upload`，分块写临时文件、SD 读回 CRC32 后更换字库，并保留旧字库供回退。校时使用已有 `time` 指令，PC 客户端不是固件的新增 RTC 协议。 |
| `tools/sim/dtl_sim.c`、`tools/sim/storage_test.c` | 八宫格导航、RTC、呼号、旧配置兼容及校准区隔离等回归。 |
| `tools/lite-cn/` | 新增翻译词表和点阵生成源码；词表是修改译文的主文件。 |

### 真机截图 / Device screenshots

以下是 2.8 英寸 NanoVNA-H 的 240×320 LCD 回读原图，用于展示界面，不代表固件已完成真机验收或测量精度验证。截图不附字库文件，也不是发布候选二进制的验收记录。

| 八宫格主菜单：时钟、电量和底部呼号 | 设置页：自定义呼号 |
| --- | --- |
| ![八宫格主菜单，琥珀高亮选中设置](doc/lite-cn-screenshots/main-menu.png) | ![设置页显示自定义呼号选项](doc/lite-cn-screenshots/settings-callsign.png) |

| 天线检测：未接负载提示 | 驻波图：曲线与驻波过高提示 | 短波总览：各频段读数 |
| --- | --- | --- |
| ![天线检测页面显示未接负载](doc/lite-cn-screenshots/antenna-check.png) | ![驻波图页面显示驻波过高](doc/lite-cn-screenshots/swr-chart.png) | ![短波总览页面显示多个频段的驻波读数](doc/lite-cn-screenshots/hf-overview.png) |

| 调谐模式：过量程提示 | 调谐模式：SWR 4.46 | 调谐模式：SWR 1.48 |
| --- | --- | --- |
| ![调谐模式显示红色的高提示](doc/lite-cn-screenshots/tune-high.png) | ![调谐模式显示红色的 4.46](doc/lite-cn-screenshots/tune-swr-4-46.png) | ![调谐模式显示绿色的 1.48](doc/lite-cn-screenshots/tune-swr-1-48.png) |

## 构建与安装 / Build and installation

需 GNU Make、ARM GNU Toolchain、可用的 POSIX shell；本地使用 ARM GCC 13.2.1 / GNU Make 4.4.1。ChibiOS、FatFs 及板级配套源码已在树内。

```sh
# 在 POSIX shell 中运行；UTC 时间取自原固件内嵌的 Build Time。
export SOURCE_DATE_EPOCH=1797862319 # 2026-12-21 14:11:59 UTC
make TARGET=F072 VERSION=lite-0.18-test4
# build/H.bin；发布前检查 <= 98304 bytes
```

若复用旧目录，先清理旧构建再编译。加入设备「关于」页许可提示后的候选固件为 **96,928 字节**，SHA-256 `e44779ffb5419e358b7eb6252103ae457bfb2e0a49cdf9ba6a679454e9ea703f`。不固定时间戳时，内嵌的 `Build Time` 会改变校验值。旧版 Windows 工具内置了之前的固件校验值，勿用它刷这个候选文件。应用上限为 **96 KiB**，并非 Windows 原版 DFU kit 读出的 **128 KiB** 整片备份。按照 [上游 2.8 英寸安装说明](https://github.com/HamRadioDude/NanoVNA-DipStick/tree/lite-0.18-test4#dipstick-lite-for-the-28-nanovna-h) 先备份，再写应用区。保持原始备份私有。

### 生成中文资源

使用 [Noto Sans CJK SC Regular (Sans2.004)](https://github.com/notofonts/noto-cjk/releases/tag/Sans2.004)，固定源码提交 `523d033d6cb47f4a80c58a35753646f5c3608a78` 的 [静态 OTF](https://github.com/notofonts/noto-cjk/blob/523d033d6cb47f4a80c58a35753646f5c3608a78/Sans/OTF/SimplifiedChinese/NotoSansCJKsc-Regular.otf)，其 [SIL OFL 1.1 原文](https://github.com/notofonts/noto-cjk/blob/523d033d6cb47f4a80c58a35753646f5c3608a78/LICENSE) 与字体版权声明须随公开分发的点阵副本保留。译文与字体点阵的来源分开记录，不将 OFL 点阵改标为 GPL。记录 Pillow/FreeType 版本并检查完整字形；在完成重建和验证前，不发布预编译字库。

```sh
python -m pip install Pillow
python tools/lite-cn/make_cnfon.py tools/lite-cn/cn_strings.csv NotoSansCJKsc-Regular.otf CN.FON
```

将本机生成的 `CN.FON` 放到 FAT32 卡的 `DIPSTICK/CN.FON`，不要使用旧版 CNF1。没有字库时使用英文。不要把 Windows 系统黑体或现有系统黑体点阵作为公开资源上传。

## 验证范围

首版提供源码，不附 Windows PC 工具或预编译中文字库。已做桌面绘制模拟和配置存储测试，尚未完成全部真机验收。若另行发布固件二进制，请在同一发布页提供完整对应源码并注明未测项；不要将上游发布包与本 Fork 的二进制混用。
