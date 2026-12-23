# FOC 电磁编码器资料库

本项目收集并整理了 **FOC（Field Oriented Control，磁场定向控制）** 电机驱动、磁编码器、开发板、上位机和参考学习资料，便于阅读、复现与二次开发。

> 仓库地址：<https://github.com/H766web/FOC>
>
> 本仓库是本地资料目录的 Git 副本整理，原目录 `D:\FOC电磁编码器` 保持原样、未做修改。仓库内保留了原始相对目录结构；为便于按 **编码器 → 开发板 → 电机** 的顺序显示，顶层目录增加了 `01_` / `02_` / `03_` 前缀。本 README、`.gitignore` 和 `.gitattributes` 为仓库新增文件。

## 内容概览

本仓库按 **编码器 → 开发板 → 电机** 的顺序整理，建议按以下顺序阅读。

| 顺序 | 目录 | 主要内容 |
| --- | --- | --- |
| 1 | `01_编码器/` | MT6701、MT6826S、MT6835 磁编码器资料与例程；INMO MT6701 磁编板 PCB/原理图；M0G3507 二维云台控制例程 |
| 2 | `02_开发板/` | FOC HFI STM32G431、FOC 无感 STM32F405、IRDT-Driver 等开发板资料；JF 探索者电机开发套件、立创梁山派·天空星 STM32F407 开发工具（含完整资料） |
| 3 | `03_电机/` | 达妙 DaMiao 驱动器入口文档与产品选型手册；BMS 电机控制器上位机（DieBieMS-Tool）源码；M创动工坊分享资料 |
| 其他 | `STM32F407VGT6.pdf` | STM32F407VGT6 微控制器数据手册 |

- 收录规模：GitHub 仓库内约 1188 个文件、约 987 MB；另有 3 个超过 100 MB 的立创 LC 开发板资料放在 GitHub Releases。
- 代码、手册、原理图、PDF、图片等都按原目录层级保留。
- 部分源码以 `.zip` / `.rar` / `.7z` 压缩包形式提供，克隆后解压即可使用；仓库内单个文件均小于 100 MB。

## 主要工程与打开方式

以下按 **编码器 → 开发板 → 电机** 的顺序列出。

### 1. 编码器

| 内容 | 位置 | 打开/使用方式 |
| --- | --- | --- |
| MT6835 SPI 磁编码器（STM32F407） | `01_编码器/MT6835/MT6835GT_SPI_CUBE_STM32F407_C/MT6835GT_SPI_CUBE_STM32F407_C/` | Keil MDK 打开 `MDK-ARM/STM32F407_MT6835.uvprojx`；STM32CubeMX 打开 `STM32F407_MT68XXSPI4.ioc` |
| MT6826S（STM32F407） | `01_编码器/MT6826S/` | 解压 `MT6826S_SPI_CUBE_STM32F407_C.rar`，附中文数据手册 |
| MT6701 例程 | `01_编码器/mt6701/` | 解压各例程 `.zip`；含 MT6701 数据手册与万能板原理图 |
| M0G3507 二维云台 | `01_编码器/M0G3507控制例程云台控制/` | 含产品手册、烧录固件 `.hex`、控制参考代码；源码见 `5-TI M0G3507控制例程/LQ_MSPM0G3507_foc.zip` |

### 2. 开发板

| 内容 | 位置 | 打开/使用方式 |
| --- | --- | --- |
| SguanFOC 高性能电机控制 | `02_开发板/买的/IRDT-Driver/iRDT_Driver软件/软件示例工程/《SguanFOC高性能电机控制》专属文件夹/` | 解压 `iRDT_Driver_SguanFOC_2026-09-12.zip`（另有 2026-08-26 旧版 `.rar`）；先阅读 `!!!注意事项!!!.txt` |
| IRDT Driver OS 基础工程 / CANopen | 同上目录 | 解压 `iRDT_Driver_OS_Base_V1.2.0.rar`、`iRDT_Driver_OS_CANopen_V1.2.0.rar` |
| FOC HFI STM32G431 | `02_开发板/买的/FOC HFI stm32g431（标准无感+上位机）/` | 解压 `FOC HFI stm32g431.zip` |
| FOC 无感 STM32F405RGT6 + 上位机 | `02_开发板/买的/FOC无感 STM32F405RGT6+上位机/` | 解压 `FOC资料_无感.zip`、`F405_FOC_Encoder_3505_AS5047.zip` 等；配合 `Fierce_FOC_Driver调试教程.docx` 使用 |
| JF 探索者开发套件例程 | `02_开发板/开源/JF-探索者电机开发套件/` | 解压 `JF-探索者开发套件配套例程/JF_TSZ_DRIVER_ABZ.rar`；原理图和关键芯片手册已解压 |
| IRDT + MT6701（STM32G474） | `02_开发板/买的/IRDT-Driver/iRDT_Driver硬件/mt6701/` | 解压 `iRDT_MT6701_STM32G474_SPI_I2C.rar` |
| 正点原子 DMG474 参考资料 | `02_开发板/买的/IRDT-Driver/iRDT_Driver软件/第三方参考代码/正点原子DMG474 电机开发板资料-《仅供参考》/` | 保留了大量 PDF/教程/部分资料包；其中 802 MB 的 `4，程序源码.zip` 超过 GitHub 单文件限制，未纳入 |
| FOC 建模与仿真（Simulink） | `02_开发板/买的/IRDT-Driver/Matlab资料/simulink2021a参考模型-仅供学习/`、`.../simulink2023b参考模型-仅供学习/` | 使用对应版本 MATLAB/Simulink 打开 `.slx`；参数脚本 `foc_para.m` |
| CANopen | `02_开发板/买的/IRDT-Driver/CANopen资料/` | 含 CANopen 标准文件、应用实例与参考代码 |
| 立创·梁山派·天空星 STM32F407 开发工具 | `02_开发板/开源/【立创·梁山派·天空星STM32F407开发板】开发工具_20261204_194234/` | 含简介、硬件/EDA 工程、代码例程、文档手册、开发工具和官方资料；3 个超过 100 MB 的文件见 [GitHub Releases](https://github.com/H766web/FOC/releases) |

### 3. 电机

| 内容 | 位置 | 打开/使用方式 |
| --- | --- | --- |
| DieBieMS 上位机（Qt） | `03_电机/BMS  电机控制器上位机调试工具源码/w75.BMS/DieBieMS-Tool-master/` | Qt Creator 打开 `DieBieMSTool.pro` |
| 达妙 DaMiao 驱动器资料 | `03_电机/DaMiao驱动器/` | 先看 `README.md`；含产品选型手册和各模块文档入口，SDK/例程链接见 README |
| M创动工坊分享资料压缩包 | `03_电机/M创动工坊分享mcdgf.taobao.com.zip` | 59.5 MB 压缩包，解压查看 |

> 部分工程是厂商或第三方原始发布包，解压后的构建环境以各包内 README/说明为准。

## 环境与工具

- **Keil MDK**：参考资料中标明的版本为 5.36（`...\5，软件资料\1，软件\1，MDK` 目录说明）；也可使用兼容版本。
- **STM32CubeMX / STM32CubeIDE**：部分例程基于 CubeMX 6.8.0 / 6.11 等版本生成；以工程内 `.ioc`/说明为准。
- **STM32 Motor Control SDK (MCSDK)**：参考资料中涉及 5.44 / 6.4.1 等版本。
- **MATLAB / Simulink**：`2021a` 与 `2023b` 参考模型各一套。
- **Qt 5 (qmake)**：用于 `DieBieMS-Tool` 上位机。
- 压缩包解压：`.zip` 可用 Windows 自带解压；`.rar` / `.7z` 建议使用 7-Zip 或 WinRAR。
- 串口/调试/烧录工具和驱动未纳入仓库（见下），可从厂商官网或原始资料目录获取。

## SguanFOC 使用要点（摘自仓库内说明）

- 默认电机为 D2208；使用 D4006 时，将 `UserData_Config.h` 中 `Define_MOTOR` 改为 1。
- 硬件版本 V1.4 时 `Define_Rs` 设为 0，之前版本设为 1。
- 默认位置-速度-电流三环模式；可在 `UserData_Config.h` 中通过 `Define_Run_Mode` 选择其他模式（以注释中标注“yes”的模式为准）。
- 先设置 `sguan.statu=1` 使能，再设置目标速度/位置；无感模式默认目标速度 80 rad/s。
- 串口上位机默认波特率 2M；命令格式如 `Speed=1.0f?`，命令列表见 `Sugan_printf.c`。
- 硬件版本差异见 `02_开发板/买的/IRDT-Driver/iRDT_Driver硬件/历史文件/iRDT_Driver驱动板硬件变更记录.txt`。

## 未纳入 Git 的内容

原始目录现约 **1399 个文件 / 11.6 GB**；GitHub 仓库收录约 **1188 个文件 / 987 MB**，其余约 **214 个文件 / 10.6 GB** 未放进 Git（包括安装包、未完成下载、编译缓存，以及超过单文件限制的大文件）：

1. **大于 100 MB 的文件**（26 个，约 9.96 GB）：例如
   - `.../正点原子DMG474 电机开发板资料-《仅供参考》/4，程序源码.zip`（802 MB）
   - `.../8，增值资料.zip`（663 MB）、`.../9，电机参考资料.zip`（598 MB）
   - `.../3，EMWIN学习资料.zip`（374 MB）、`.../6，硬件资料.zip`（334 MB）、`.../7，STM32参考资料.zip`（331 MB）
   - `.../MDK/MDK536.EXE`（891 MB）
   - `.../CubeMX/`、`.../MCSDK/` 下的 CubeMX/MCSDK 安装包
   - `.../iRDT-USBCAN/上位机工具/TSMaster.zip`（347 MB）等
2. **百度云未下载完成的残留文件**：105 个 `*.downloading`，约 2.6 GB，不可直接使用。
3. **安装包 / 上位机工具 / 驱动**：如 `MDK536.EXE`、CubeMX/MCSDK、JRE、vofa+ 安装器、`LQ_Gimbal_Tool_V1.1.exe`、`Beremiz-1.01.exe`。
4. **工具/驱动类压缩包**：`pcanview.zip`、`CANeds...zip`、`USB2CANFD系列升级工具.zip`、`Drivers.rar`、`ST-LINK...rar`、`putty...zip`。
5. **编译产物与缓存**：`.o`、`.d`、`.crf`、`.axf`、`.dep`、`.map`、`.lst`、`Objects/`、`Listings/` 等。
6. **单个大于 20 MB 的非压缩资料**：4 个较大 PDF（如 `rm0440-stm32g4-series-reference-mauanl.pdf`、DMG474 开发指南/教程、`基于模型的设计_MCU篇.pdf`）和 JF 套件正/背面图片（`.jpg`）。需要时可单独补充。

> 立创 LC 开发板资料中超过 100 MB 的 3 个文件（`SkyStar_STM32F407_video_tutorials.7z`（原文件名 `天空星视频教程资料.7z`）1.64 GB、`Keil.STM32F4xx_DFP.2.17.1.pack` 276 MB、`STM32CubeProgrammer.zip` 204 MB）已放到 [GitHub Releases](https://github.com/H766web/FOC/releases)。
>
> 原目录 `D:\FOC电磁编码器` 中仍保留全部文件。其余未上传的大文件可按需放到 GitHub Releases（单个附件最大 2 GB）或网盘，并在 README 中补充链接。不建议直接把 >100 MB 文件提交到普通 Git 仓库；也不建议为此使用 Git LFS（免费额度通常不足以容纳这些资料）。

## 版本管理

```bash
git clone https://github.com/H766web/FOC.git
cd FOC
# 修改后
git add .
git commit -m "说明变更"
git push
```

- 提交前建议确认没有新增 >100 MB 的文件（Git Bash）：
  ```bash
  git ls-files -z | xargs -0 du -h | sort -h | tail
  ```
- 仓库刻意不添加统一的开源许可证，以避免对第三方资料做出错误授权。

## 版权与来源说明

仓库内容来自公开或随开发板提供的厂商资料、开源工程与个人整理，目录中出现的名称（如达妙科技、正点原子、探索者、立创·梁山派等）用于标识资料出处，相关版权归各原作者/厂商所有。若需商业使用、二次分发或修改，请遵循相应原始许可；如原作者认为某份资料不宜转载，请联系维护者删除。

---

维护建议：新增资料前先检查大小，GitHub 版单文件保持在 100 MB 以内（超出部分放到 Releases）；压缩包、源码、手册都建议保留原始目录结构，并在本 README 的表格中登记入口。
