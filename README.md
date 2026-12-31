<p align="center"><img src="images/pace.png" alt="PACE: Phase Autoencoded Compact Emission. Weak-signal digital voice in 600 Hz, by N4IP. The rings are the signal itself: one bar for every symbol, its color the phase that was sent."></p>

<p align="center"><img alt="MIT license" src="https://img.shields.io/badge/license-MIT-cdc9be?style=flat-square&labelColor=0f1216"> <img alt="Plain C99" src="https://img.shields.io/badge/plain-C99-257de0?style=flat-square&labelColor=0f1216"> <img alt="No dependencies" src="https://img.shields.io/badge/dependencies-none-f28a3c?style=flat-square&labelColor=0f1216"></p>

<p align="center"><b><a href="#how-it-compares">How it compares</a></b> &nbsp;·&nbsp; <b><a href="#listen">Listen</a></b> &nbsp;·&nbsp; <b><a href="#try-it">Try it</a></b> &nbsp;·&nbsp; <b><a href="docs/results.md">Results</a></b> &nbsp;·&nbsp; <b><a href="docs/waveform.md">The signal</a></b> &nbsp;·&nbsp; <b><a href="https://github.com/ibelinp/nora-vocoder">NORA</a></b> &nbsp;·&nbsp; <b><a href="https://github.com/ibelinp/hamdv">HamDV</a></b></p>

<p align="center"><b>P</b>hase <b>A</b>utoencoded <b>C</b>ompact <b>E</b>mission</p>

<p align="center">by Pieter Ibelings (N4IP)</p>

Digital voice for weak signals on HF, through an ordinary SSB radio. This is version 1, **PACE V1**. It is 600 Hz wide. A neural network turns the voice straight into the phase of a single carrier, and another one turns what is received back into a voice.

## What it improves

PACE V1 measured against [NORA V2](https://github.com/ibelinp/nora-vocoder) and [RADE V2](https://github.com/drowe67/radae), at the same peak power:

- **More words on weak signals.** At −8 dB, <!-- s8 -->86% of the words come through, against 65% with NORA V2 and 17% with RADE V2<!-- /s8 -->.
- **Less signal for the same copy.** To get three words in four through, PACE V1 needs <!-- gain -->2.1 dB less than NORA V2 and 4.3 dB less than RADE V2 on a steady path, and 1.3 and 3.3 dB less in slow fading<!-- /gain -->.
- **It locks quickly and holds on.** <!-- lock -->In 1,185 of 1,232 simulated overs it locked within a second of key-down. In 20 of them the signal was lost for more than 5 seconds at a time. With NORA V2 it was 261.<!-- /lock -->
- **Narrower.** 600 Hz, three quarters of the width of the other two.
- **More of the transmitter's power.** One carrier has low peaks. At the same peak, PACE V1 sends 2.3 dB more average power than NORA V2.

On strong signals NORA V2 and RADE V2 are still a little better, and NORA V2 has less delay.

| | **PACE V1** | NORA V2 | RADE V2 |
|---|---|---|---|
| Best for | **weak signals** | good signals | FreeDV stations |
| Width | **0.60 kHz** | 0.80 kHz | 0.82 kHz |
| Signal | one carrier | 29 carriers | 14 carriers |
| Average power at the same peak | **+2.3 dB** | 0 dB | +0.5 dB |
| Delay, mouth to ear | 840 ms | **510 ms** | not measured |
| Callsign | at both ends of an over, and in pauses | in pauses, and at the end | beside the voice |

> [!WARNING]
> **PACE V1, NORA V2 and RADE V2 cannot talk to each other.** Both ends must run the same one.

## How it compares

The same sentences went through a simulated HF channel in all three modes, each with its own transmitter and receiver. The peak power is the same, because that is what limits a transmitter. A speech recognizer wrote down what came out.

<picture><source media="(prefers-color-scheme: dark)" srcset="images/level_dark.png"><img src="images/level_light.png" alt="The signal level each mode needs to get three words in four through, for seven kinds of radio path."></picture>

How much signal each mode needs. Further left is better.

<picture><source media="(prefers-color-scheme: dark)" srcset="images/words_dark.png"><img src="images/words_light.png" alt="Words wrong against signal level for PACE V1, NORA V2 and RADE V2 on a steady path and in slow, medium and fast fading."></picture>

Words a speech recognizer gets right, 48 sentences in every column:

<!-- words -->
| | 10 dB | −8 dB | −10 dB | −5 dB, slow fading | −5 dB, medium fading | −5 dB, fast fading | 0 dB, fast fading |
|---|---|---|---|---|---|---|---|
| **PACE V1** | **97%** | **86%** | **63%** | **66%** | **66%** | **65%** | 88% |
| NORA V2 | **97%** | 65% | 23% | 55% | 62% | 58% | **90%** |
| RADE V2 | **97%** | 17% | 0% | 43% | 43% | 37% | 84% |
<!-- /words -->

- **On weak signals PACE V1 is ahead of both.** The lead is largest on steady paths.
- **In medium and faster fading PACE V1 and NORA V2 meet near −3 dB.** Above that, NORA V2 is level or slightly ahead.
- **On strong signals all three are close.** NORA V2 and RADE V2 get up to four more words in a hundred right, and up to six more in very fast fading.

These are simulations, and a recognizer is only a stand-in for a listener. All the numbers, and what they do not say, are in [docs/results.md](docs/results.md).

## Listen

The same talker over the same simulated channel, at the same peak power. GitHub offers the files for download. All start together, so silence means that nothing was received. The [original](docs/audio/original.wav).

| | 0 dB | −8 dB | −5 dB, slow fading |
|---|---|---|---|
| **PACE V1** | [WAV](docs/audio/0dB_pace.wav) | [WAV](docs/audio/-8dB_pace.wav) | [WAV](docs/audio/-5dB_fading_pace.wav) |
| NORA V2 | [WAV](docs/audio/0dB_nora2.wav) | [WAV](docs/audio/-8dB_nora2.wav) | [WAV](docs/audio/-5dB_fading_nora2.wav) |
| RADE V2 | [WAV](docs/audio/0dB_rade2.wav) | [WAV](docs/audio/-8dB_rade2.wav) | [WAV](docs/audio/-5dB_fading_rade2.wav) |

## Try it

```sh
make -C c
c/pace tx -w weights/pace.bin -c W1AW example/speech.wav onair.wav
c/pace rx -w weights/pace.bin onair.wav out.wav
```

`onair.wav` is what goes into the radio. Speech files are 16 kHz and radio files 8 kHz, 16-bit mono.

On the air:

- Upper sideband, with the signal centered on 1500 Hz in the audio. The receiver finds it up to 50 Hz off tune.
- A filter of 2.4 kHz or wider. If you narrow it on receive, keep at least 1100 to 1900 Hz: a filter that cuts into the signal costs words and causes dropouts.
- Noise reduction, notch and speech compression off.
- Drive below the point where the ALC acts.

## Programs with PACE

[HamDV](https://github.com/ibelinp/hamdv) puts PACE V1 on the air with your radio and sound card, next to NORA V2, Mondrian and RADE V2. [Download it for Windows or Mac](https://github.com/ibelinp/hamdv/releases/latest), or build it yourself on Linux.

## Use it in your program

```c
#include "pace.h"

pace_t *m = pace_open("weights/pace.bin");
pace_tx_set_id(m, "W1AW", "FN31");

/* transmit: 16 kHz speech in, 8 kHz audio for the radio out */
pace_tx_reset(m);
n = pace_tx(m, speech, count, air);
n = pace_tx_end(m, air);                 /* when you stop talking */

/* receive: 8 kHz audio from the radio in, 16 kHz speech out */
n = pace_rx(m, air, count, speech);      /* 0 while there is no signal */
pace_rx_status(m, &status);              /* lock, SNR, tuning, callsign */
```

These are the calls of NORA and Mondrian with another name in front, so a program that has one of them can add PACE in a few lines.

On one core of an Apple M5 Max, receiving takes 48 ms per second of audio and transmitting 21 ms. [How to use PACE in your program](docs/using_pace.md). To put a station on the [live map](https://hamdv.rfcake.com), report it as `PACEV1`: [how to report](docs/reporting.md).

## How it works

```mermaid
flowchart LR
    A([Your voice]) --> B[Encoder<br>4.1 M weights] --> C[One carrier<br>500 phases a second] --> D{{SSB radio<br>and the ionosphere}} --> E[Receiver<br>sync, equalizer] --> F[Decoder<br>2.6 M weights] --> G([Your voice again])
    style A fill:#f28a3c,stroke:#0f1216,color:#0f1216
    style G fill:#f28a3c,stroke:#0f1216,color:#0f1216
    style B fill:#257de0,stroke:#0f1216,color:#ffffff
    style F fill:#257de0,stroke:#0f1216,color:#ffffff
    style C fill:#f3eee3,stroke:#0f1216,color:#0f1216
    style E fill:#f3eee3,stroke:#0f1216,color:#0f1216
    style D fill:#be3e30,stroke:#0f1216,color:#ffffff
```

Every 120 ms of speech becomes the phases of 56 symbols. Four known symbols travel with them and show the receiver the tuning, the timing, the echoes and the noise. The decoder is told how far it can trust each symbol, and noise makes the voice rougher little by little.

| | |
|---|---|
| Width | 600 Hz, centered on 1500 Hz |
| Symbols | 500 a second, constant strength, only the phase changes |
| Frame | 120 ms: 56 voice symbols, 4 known ones |
| Start and end of an over | two chirps, 0.24 s |
| Callsign | 0.24 s at both ends of an over; 0.12 s inside a pause, at most every 10 s |
| Peak-to-average power | 1.8 dB after a radio's filter |

[docs/waveform.md](docs/waveform.md) is the full specification of PACE V1, enough to write another receiver.

## Limits

- On a crowded band without any PACE signal, the receiver sometimes opens on something else for a few seconds.
- Everything was measured with English speech.
- It has not been timed on a small processor.

## Credits

PACE builds on [NORA](https://github.com/ibelinp/nora-vocoder) and was written by Pieter Ibelings (N4IP) with Claude. Sending speech as learned continuous values was brought to HF voice by David Rowe (VK5DGR) and Jean-Marc Valin with the Radio Autoencoder ([arXiv:2505.06671](https://arxiv.org/abs/2505.06671)). The callsign packing is the 28-bit scheme of FT8 (J. Taylor, S. Franke and W. Somerville). The speech behind the networks is LibriSpeech, the CSTR VCTK Corpus 0.92 and FLEURS, all CC BY 4.0.

## License

The code and the weights are MIT, see [LICENSE](LICENSE). The voice recordings in `example` and `docs/audio` are CC BY 4.0; who made them is written there. If you use PACE in your program, please mention PACE by Pieter Ibelings (N4IP).
