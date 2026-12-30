# Putting your PACE station on the map

[hamdv.rfcake.com](https://hamdv.rfcake.com) is a live map of digital voice stations on HF and who hears them. A program needs a WebSocket and JSON to report there. The protocol is the one of the FreeDV Reporter; a program that already reports NORA only needs the mode name and the table at the end.

**Mode name: `PACEV1`.** Never report PACE under another name, and never send it to the FreeDV Reporter (qso.freedv.org).

## Rules

- **Off until the operator ticks it.** Say next to the box that callsign, grid square, frequency and what is heard are public.
- Report only while a radio is connected and PACE is on. PACE off or radio gone: close the connection.
- Try it against a server of your own, not the live map.

## Connection

    wss://hamdv.rfcake.com/socket.io/?EIO=4&transport=websocket

Socket.IO 4 over a plain WebSocket: a type number, then JSON.

| Direction | Text | Meaning |
|---|---|---|
| server | `0{"sid":...}` | connected |
| you | `40{...}` | sign on |
| server | `40{"sid":...}`, then `42["connection_successful"]` | signed on, start reporting |
| server | `44{"message":...}` | refused |
| server | `2` | ping: answer `3` at once |
| you | `42["name",{...}]` | a report |

Limits: 5 messages a second on average, 40 in a burst, 4 connections from one address.

## Messages, in order

```
40{"role":"report_wo","callsign":"W1AW","grid_square":"FN31","version":"MyApp 1.0","rx_only":false,"os":"macos","protocol_version":2}
42["freq_change",{"freq":14236000,"sideband":"USB"}]
42["tx_report",{"mode":"PACEV1","transmitting":false}]
42["rx_report",{"callsign":"","mode":"PACEV1","snr":-3.5}]
42["rx_report",{"callsign":"K1ABC","mode":"PACEV1","snr":-3.1}]
```

1. **Sign-on:** `grid_square` has 4 or 6 characters.
2. **`freq_change`:** in Hz; again when the dial comes to rest.
3. **`tx_report`:** once as soon as PACE is on, with `transmitting` false: the station appears on the map with it. Then at once on every key-down and unkey, without waiting for a timer.
4. **`rx_report`:** at lock, with an empty callsign; again at once when the callsign is read; then about every 2 seconds while the signal lasts. Nothing while transmitting and for 2 seconds after.

## What to take from the library

Call `pace_rx_status()` after every `pace_rx()`. It fills a `pace_status_t`:

| For | Use |
|---|---|
| signal is there | `sync` is 1 |
| `callsign` | `callsign`: read in this over, empty until then. On weak signals it may come only with the last frames, so it stays until the next over begins. |
| `snr` | `snr_db` as it is: already in 3 kHz, nothing to subtract |
| key-down and unkey | your own key; the over ends when everything from `pace_tx_end()` has been sent |

The callsign usually comes a quarter of a second after the lock, on weak signals in a pause or at the end of the over. It is the same one for the whole over.

`snr_db` is an average over 2 to 3 seconds, within about 2 dB from -12 to 10 dB on a steady signal, less exact in fading. Strong signals show between 12 and 20 dB; it ends at 20.
