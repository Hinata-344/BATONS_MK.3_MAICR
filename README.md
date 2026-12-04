# BATONS MK.3 — MAICR MK.II

アーム付きのリモコン操作キャタピラロボット。音にも反応。

<img src="images/main.jpg" width="420" alt="MK.3">

- 資料の日付: 2022-08-28
- 作者: 三好陽向 (Hinata Miyoshi)

## 概要

- 赤外線リモコンで走行とアームを操作
- Tempo設定モード: 上部のボタンでON/OFF、2回タップした間隔がテンポになる
- Danceモード: 入力切換キーでON/OFF
- マイク: 音が鳴るとアームが上下に動く

## 操作

市販のテレビ用赤外線リモコン(ELECOM ERC-TV01SBK-MU)

| キー | 動作 |
|---|---|
| 電源 | リセット |
| 2 / 8 | 前進 / 後退 |
| 4 / 6 | 左折 / 右折 |
| 5 | 停止 |
| 11 | アーム開閉 |
| 音量 + / − | アーム上げ / 下げ |
| 放送切換 / 字幕 | アーム最大上げ / 最大下げ |
| 音声切換 | アーム停止 |
| 入力切換 | ダンス |

## ハードウェア

| 項目 | 内容 |
|---|---|
| 主電源 | 単3電池×4 |
| モーター用電源 | 単3電池×4 |

## プログラム

- [`firmware/MAICR_MKII/MAICR_MKII.ino`](firmware/MAICR_MKII/MAICR_MKII.ino)
- 使用ライブラリ: IRremote、Servo、Stepper

再ビルドは未確認。

## ギャラリー

<img src="images/02.jpg" width="420">
<img src="images/03.jpg" width="420">
<img src="images/04.jpg" width="420">
<img src="images/05.jpg" width="420">
<img src="images/06.jpg" width="420">
<img src="images/07.jpg" width="420">

## BATONSシリーズ

[MK.1](https://github.com/Hinata-344/BATONS_MK.1_FOS) / [MK.2](https://github.com/Hinata-344/BATONS_MK.2) / **MK.3** / [MK.4](https://github.com/Hinata-344/BATONS_MK.4_QWPR) / [MK.5](https://github.com/Hinata-344/BATONS_MK.5_Tricycle) / [MK.6](https://github.com/Hinata-344/BATONS_MK.6_QuickBlast) / [MK.7](https://github.com/Hinata-344/BATONS_MK.7_RhinoBike) / [MK.8](https://github.com/Hinata-344/BATONS_MK.8_BigLion) / [MK.9](https://github.com/Hinata-344/BATONS_MK.9_TankGun) / [MK.10](https://github.com/Hinata-344/BATONS_MK.10_WildRush) / [MK.11](https://github.com/Hinata-344/BATONS_MK.11_Diablo) / [MK.12](https://github.com/Hinata-344/BATONS_MK.12_Advance) / [MK.13](https://github.com/Hinata-344/BATONS_MK.13_TinyCompanion) / [MK.14](https://github.com/Hinata-344/BATONS_MK.14_Tony2) / [MK.15](https://github.com/Hinata-344/BATONS_MK.15_RollingShell) / [MK.16](https://github.com/Hinata-344/BATONS_MK.16_SparkleChaser) / [MK.17](https://github.com/Hinata-344/BATONS_MK.17_Beak) / [MK.18](https://github.com/Hinata-344/BATONS_MK.18_Gobbler) / [MK.19](https://github.com/Hinata-344/BATONS_MK.19)
