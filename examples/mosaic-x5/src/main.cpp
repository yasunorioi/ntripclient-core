/*
 *  mosaic-X5 — M5Atom Lite NTRIP client for a Septentrio mosaic-X5 rover.
 *
 *  Thin wrapper over the receiver-agnostic core (ntripclient-core / NtripRover.h).
 *  Same firmware as the g5-p3h example; only the receiver-specific bits differ.
 *
 *  This X5 (fw 4.15.x) is a full RTK Rover+Base unit and — unlike the P3H — answers
 *  ASCII commands (COM input=auto). The Atom's Grove is wired to COM2 here.
 *
 *  Wiring (Grove HY2.0, both sides 3.3V LVTTL):
 *    Atom G26 (TX) ──► mosaic COM2 RX      Atom G32 (RX) ◄── mosaic COM2 TX      GND──GND
 *    RTCM3 over WiFi ──► Atom ──► COM2 (RTK)  ;  COM2 GGA+GSA+GSV ──► Atom (LED + skyplot)
 *  If no fix / no GGA, suspect G26/G32 swapped.
 *
 *  Receiver setup (see ../../docs/receiver-setup.md for the full USB procedure):
 *  enable GGA+GSA+GSV on COM2 and save boot config (RxTools/USB). On the shared
 *  RTCM+command UART the auto-detect tends to lock to RTCM, so the Atom's
 *  self-provisioning may no-ack; the boot config makes it work regardless.
 */
#include <NtripRover.h>

void setup() {
  NtripRover::Options o;
  o.board    = "mosaic-X5";
  o.version  = "1.0.0";
  o.atomCom  = "COM2";          // Atom Grove is wired to mosaic COM2 on this unit
  o.mdnsName = "ntrip-x5";      // http://ntrip-x5.local/ — distinct per device so two
                                // rovers can share a LAN without an mDNS/OTA name clash
  NtripRover::begin(o);
}

void loop() { NtripRover::loop(); }
