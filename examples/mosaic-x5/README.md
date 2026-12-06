# example: mosaic-X5

M5Atom Lite を使った、Septentrio **mosaic-X5** rover 向けの NTRIP クライアント。
ロジックは親ディレクトリの [ntripclient-core](../../) (`NtripRover.h`) にあり、この sketch は
X5 固有の設定を渡すだけの薄いラッパ（`main.cpp`）。**g5-p3h 例と同一ファーム**で、違いは繋ぐ
COM と board 名、`mdnsName` だけ。

- NTRIP の RTCM3 を Grove UART(3.3V TTL) → mosaic **COM2** に流し RTK 測位、COM2 から返る
  GGA+GSA+GSV を読んで **fix-LED + skyplot/C/N0 Web モニタ**を出す。
- この個体はフル RTK Rover+Base 可（基準局にもできる）。COM input=auto でコマンド応答するが、
  共有 UART では RTCM ロックが起きがちなため boot config 併用が確実。

## 使い方

```sh
pio run                 # build
pio run -t upload       # flash (USB, upload_speed=115200)
pio run -e ota -t upload   # flash over WiFi (espota → ntrip-x5.local)
pio device monitor      # 115200
```

起動時にボタン長押しで WiFi/NTRIP 設定ポータル（SSID `NTRIP-Client`）。稼働後は
**http://ntrip-x5.local/** で設定変更＋監視。

受信機セットアップ・LED 配色・Web UI・プロビジョニングの詳細は
**[../../docs/receiver-setup.md](../../docs/receiver-setup.md)** を参照。

## ライセンス

MIT（リポジトリ直下 [LICENSE](../../LICENSE)）。依存する `NTRIPClient` は LGPL-3.0（未改変参照）。
