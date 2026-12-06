# example: g5-p3h

M5Atom Lite を使った、Septentrio **mosaic-go G5 P3H** rover 向けの最小 NTRIP クライアント。
ロジックは親ディレクトリの [ntripclient-core](../../) (`NtripRover.h`) にあり、この sketch は
P3H 固有の設定を渡すだけの薄いラッパ（`main.cpp`）。

- NTRIP の RTCM3 を Grove UART(3.3V TTL) → mosaic **COM1** に流し RTK 測位。COM1 から返る
  GGA を読んで fix-LED と Web モニタを出す。
- **NMEA GGA @38400 は mosaic の COM2 が直接トラクタへ**出力（Atom は非関与）。
- この P3H は **COM1 でコマンド非対応**（共有 UART で `$R:` を返さない）。受信機は RxTools/USB で
  設定して boot config に保存し、sketch は `provision = false` で自己構成をスキップしている。

## 使い方

```sh
pio run                 # build
pio run -t upload       # flash (USB, upload_speed=115200)
pio run -e ota -t upload   # flash over WiFi (espota → ntrip-p3h.local)
pio device monitor      # 115200
```

起動時にボタン長押しで WiFi/NTRIP 設定ポータル（SSID `NTRIP-Client`）。稼働後は
**http://ntrip-p3h.local/** で設定変更＋監視。

受信機を USB で設定する手順・LED 配色・Web UI・プロビジョニングの実挙動は
**[../../docs/receiver-setup.md](../../docs/receiver-setup.md)** を参照（この個体の知見がベース）。

## ライセンス

MIT（リポジトリ直下 [LICENSE](../../LICENSE)）。依存する `NTRIPClient` ライブラリは LGPL-3.0
のまま（lib_deps で未改変参照）。
