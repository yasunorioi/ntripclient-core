# ntripclient-core

**M5Atom で Septentrio 受信機を RTK 化する NTRIP ローバの共通コア(header-only)。**

受信機非依存のロジックを全部ここに集約し、sketch は「どの mosaic COM に Atom を
繋いだか」など受信機固有の数点を `NtripRover::Options` で渡すだけの薄いラッパにする。

- **NMEA parse**: GGA(fix/緯度経度/衛星数/HDOP/age)+ GSA(DOP)+ GSV(可視衛星)
- **LCD レス Web モニタ**: skyplot(方位/仰角・星座別色分け)+ C/N0 バー + status
  (使用/可視衛星・DOP・age・位置・RTCM スループット・断回数・TTFF・fix 時間率)
- **captive portal**: スマホを AP に繋ぐと設定ページが自動オープン(iOS CNA)
- **無停止再接続**: WiFi/NTRIP 断はその場でリトライ
- **自己プロビジョニング**: コマンド応答する受信機に GGA+GSA+GSV を設定(非対応機は
  boot config が出す GGA を検出して転送に回る)

## 使い方

```cpp
#include <NtripRover.h>

void setup() {
  NtripRover::Options o;
  o.board   = "mosaic-X5";   // Web UI タイトル
  o.atomCom = "COM2";        // Atom Grove が繋がる mosaic の COM
  // o.defHost/defMount など既定はそのまま使える
  NtripRover::begin(o);
}
void loop() { NtripRover::loop(); }
```

`Options` の主な項目:

| 項目 | 既定 | 意味 |
|---|---|---|
| `txPin` / `rxPin` | 26 / 32 | Atom Grove UART(Serial2)。TX→受信機 RX、RX←受信機 TX |
| `baud` | 115200 | 受信機 COM の baud |
| `atomCom` | `"COM1"` | Atom が繋がる受信機の COM 名(自己構成コマンドの対象) |
| `provision` | `true` | 起動時に自己プロビジョニングを試みる |
| `board` | `"rover"` | Web UI タイトルに表示 |
| `mdnsName` | `"ntrip-rover"` | `http://<mdnsName>.local/` |
| `apName` | `"NTRIP-Client"` | 設定ポータル AP の SSID |
| `defHost`/`defPort`/`defMount`/`defUser`/`defPass` | rtk.toiso.fit:2101 / eniwa-bd982 / anon | NTRIP 既定(NVS 未設定時) |
| `defCom2Baud`/`defCom2Nmea` | 38400 / GGA | 受信機の 2nd COM→トラクタ既定 |

## 依存

`M5Unified` / `WiFiManager` / `FastLED` / `NTRIPClient`(lib_deps で解決)。
ESP32(m5stack-atom = ESP32-PICO)向け。

## 利用側 sketch（examples/）

受信機固有の数行だけを渡す薄いラッパ。`examples/<name>/` で `pio run` するとこのライブラリを
相対 symlink で参照してビルドする。

- [`examples/mosaic-x5`](examples/mosaic-x5) — mosaic-X5(COM2・コマンド応答/基準局可)
- [`examples/g5-p3h`](examples/g5-p3h) — G5 P3H(COM1・コマンド非対応・USB で boot config・`provision=false`)

受信機セットアップ・LED 配色・Web UI・USB 設定手順などの実機ノウハウは
[`docs/receiver-setup.md`](docs/receiver-setup.md) に集約。

> 旧 standalone リポ `ntripclient-mosaic-x5` / `ntripclient_G5-P3H` はこの examples に統合。

## ライセンス

MIT。依存する `NTRIPClient` は LGPL-3.0(未改変参照)。
