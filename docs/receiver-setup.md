# 受信機セットアップと運用メモ（Septentrio mosaic 系）

ntripclient-core を使う全 sketch 共通の実機ノウハウ。もとは `ntripclient_G5-P3H` の
README に溜まっていた知見をここに集約した（sketch ごとに散らさない）。

## プロビジョニングの2モード

起動時、Atom は受信機の状態を見て非ブロッキングに振る舞う（RTCM3 転送は解決まで保留）:

1. **すでに GGA が来ている＝設定済み** → 何もせず即転送開始（保存済み boot config で動作）。
2. **GGA が来ない＝未設定** → COM の Septentrio コマンドで自己構成を試みる
   （`$R:` ack までリトライ、~30s で諦めて転送）。

`Options::provision = false` で 2 を完全に無効化できる。

> ⚠ **実機知見（P3H）**: mosaic-go G5 P3H は、Atom が使う共有 UART（RTCM3 入力＋GGA 出力が
> 同時に流れる COM）上では **ASCII コマンドに `$R:` を返さない**。COM input を `auto` に変えても
> Atom からのコマンドは無応答のまま（auto 検出が RTCM3 入力にロックしてコマンド解釈に
> 切り替わらない挙動と推測）。→ **P3H は受信機側を RxTools/USB で設定し boot config に保存**し、
> sketch では `provision = false` にして毎起動の無駄な ~30s 待ちを省くのが正解
> （`examples/g5-p3h` はそうしてある）。
>
> mosaic-X5（fw 4.15.x, COM input=auto）はコマンドに応答するので自己構成も使えるが、
> 共有 UART では同じく RTCM ロックが起きがちなため、確実を取るなら boot config 併用が無難。

## 受信機を USB で設定する（確実な方法）

mosaic を PC の USB に挿すと 2 つの CDC ポートが出る（`/dev/ttyACM0`=USB1=コマンド港、
`/dev/ttyACM1`=USB2）。**ttyACM0 に Septentrio コマンドを送って設定し、boot config に保存**する
（115200・CR/LF 終端・応答は `$R:`）。実機で動作確認した手順:

```
# Atom が繋がる COM = RTCM3 入力＋LED/skyplot 用 NMEA 出力（例: COM1@115200）
setDataInOut,   COM1, auto                         # 入力を auto（RTCM3＋コマンド）
setNMEAOutput,  Stream1, COM1, GGA+GSA+GSV, sec1   # GGA(fix/LED)＋GSA(DOP)＋GSV(skyplot)
# トラクタ出力 COM（例: COM2＝GGA@38400）
setNMEAOutput,  Stream2, COM2, GGA, sec1
setCOMSettings, COM2, baud38400
# 恒久化（これをしないと NMEA 設定は current-config で電源断時に消える）
exeCopyConfigFile, Current, Boot
# 確認
getNMEAOutput / getCOMSettings / getDataInOut / getSBFOutput
```

> ⚠ `exeCopyConfigFile, Current, Boot` を忘れると電源再投入で NMEA 設定が消える（実際に消えて
> fix が落ちた）。SBF 出力は COM1/COM2 では off に（トラクタの 38400 を GGA だけにして圧迫回避）。
> COM2 の baud を変える前に、**Atom がどちらの COM に繋がっているか**を必ず確認。

## LED の意味

上ほど優先（起動〜WiFi〜プロビジョニングを先に、解決後に fix 品質）。fix 品質は受信機から
返る GGA を読んで判定する。

| 色 | 意味 |
|---|---|
| 赤 | 起動直後（初期化中・一瞬） |
| 青 | 設定ポータル（ボタン長押し） |
| 黄 | WiFi 接続中 / 再接続中（断が 3 分続くと再起動） |
| アンバー（濃橙） | 受信機プロビジョニング解決待ち（RTCM3 転送を保留中） |
| マゼンタ | NTRIP 接続中 |
| レインボー | 補正ストール（>5s RTCM3 途絶） |
| 薄白 | GGA まだ来ず（fix 不明） |
| 橙 | 補正は流れているが未 fix（DGPS/GPS/なし） |
| シアン | RTK float（quality=5） |
| **緑** | **RTK fixed**（GGA quality=4） |

## Web UI（液晶が無いのでこれが主 UI）

STA 接続後、`http://<mdnsName>.local/`（または表示 IP）で稼働中に設定変更＋監視。
RTKLIB/PocketSDR のモニタ風に、上から **status → skyplot → C/N0 バー → NTRIP 設定** の一画面、
2 秒毎更新。

- **status**: WiFi/RSSI、NTRIP 接続、RTCM バイト数＋スループット(B/s)、fix 品質、使用/可視衛星数、
  age-of-correction、HDOP/PDOP/VDOP、緯度経度/UTC、セッション統計（NTRIP/WiFi 断回数、TTFF、
  RTK-fix 時間率 %）、プロビジョニング状態 `Prov`、稼働時間
- **skyplot**: 可視衛星を方位/仰角でプロット（星座別に色分け G/R/E/J/C/I/S）
- **C/N0 バー**: 衛星別の信号強度 (dB-Hz)、星座別色分け＋凡例
- NTRIP ホスト/ポート/マウント/ユーザ/パスを変更 → **Save & apply**（NVS 保存＋ホット再接続、
  再起動不要）。別現場・別基準局へ焼き直し無しで移動可
- Reboot / Forget WiFi ボタン

> ⚠ skyplot / C/N0 / DOP は **GSV/GSA が来ている時だけ**描画される。GGA しか出していない受信機
> では `no GSV` と表示（status の fix/位置/バイト数は GGA だけでも出る）。有効化は上記 USB 手順で
> COM の NMEA を `GGA+GSA+GSV` にするだけ（帯域は COM@115200 で問題なし）。

## mDNS / OTA 名の衝突に注意

mDNS ホスト名と ArduinoOTA の宛先はどちらも `Options::mdnsName` から決まる。**同一 LAN に複数台
置くなら sketch ごとに `mdnsName` を変える**こと（例: `ntrip-x5` / `ntrip-p3h`）。既定の
`ntrip-rover` のまま 2 台置くと `.local` 解決と `pio run -e ota` の宛先が衝突する。
