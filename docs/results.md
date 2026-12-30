# Results of PACE V1

## How it was measured

- **Same speech.** 48 sentences by English speakers that PACE V1 and NORA V2 were never trained on, in overs of about 25 seconds.
- **Same path.** Every mode got the same fades, the same static crashes, noise of the same strength and the same drift, 0.05 Hz per second, with sound cards up to 60 ppm apart. PACE V1 and NORA V2 were up to 50 Hz off tune. RADE V2 was up to 25 Hz off, because its receiver covers about 30 Hz.
- **Same peak power.** The level is NORA V2's average SNR in 3 kHz. At the same peak PACE V1 has 2.3 dB more average power than NORA V2 and RADE V2 has 0.5 dB more. The peak is the level passed by one sample in a thousand.
- **Real programs.** Each mode used its own transmitter and receiver, from sound to sound. The receivers were told nothing about the signal. RADE V2 is the published program of 17 December 2026. With the steady carrier inside its band it gave no sound.
- **Words.** Whisper (small.en) wrote down what came out of each receiver and what it heard in the original. The numbers are the share of words that differ.

## What it does not say

The paths are simulated. Real bands also have other stations, and fading that no model covers. A speech recognizer is not a listener, and it says nothing about how natural a voice sounds. With 48 sentences per point, differences of a few percent can be chance.

## Signal needed for three words in four

SNR in dB in 3 kHz, NORA V2's average power.

| Path | PACE V1 | NORA V2 | RADE V2 | PACE V1's gain over NORA V2 | over RADE V2 |
|---|---|---|---|---|---|
| Steady | −9.2 | −7.0 | −4.9 | +2.1 | +4.3 |
| Slow fading | −3.4 | −2.0 | −0.1 | +1.3 | +3.3 |
| Medium fading | −3.2 | −3.1 | −1.4 | +0.1 | +1.8 |
| Fast fading | −2.9 | −3.1 | −1.6 | −0.2 | +1.4 |
| Very fast fading | −0.6 | −0.8 | −0.2 | −0.3 | +0.4 |
| Lightning static | −4.8 | −3.0 | −0.8 | +1.8 | +4.0 |
| Carrier in the band | −9.1 | −6.8 | – | +2.2 | – |

## Words wrong, in percent

**Steady** (noise only)

| | −10 dB | −9 dB | −8 dB | −7 dB | −6 dB | −5 dB | −3 dB | 0 dB | 5 dB | 10 dB | 15 dB |
|---|---|---|---|---|---|---|---|---|---|---|---|
| PACE V1 | 36.8 | 22.8 | 14.3 | 12.0 | 9.4 | 7.9 | 6.2 | 4.5 | 3.3 | 3.0 | 3.1 |
| NORA V2 | 77.2 | 56.0 | 35.4 | 24.9 | 16.5 | 12.5 | 7.8 | 4.7 | 3.8 | 2.7 | 2.6 |
| RADE V2 | 99.7 | 98.9 | 83.4 | 53.8 | 36.5 | 25.7 | 14.0 | 4.8 | 3.1 | 2.6 | 2.3 |

**Slow fading** (0.1 Hz, paths 0.5 ms apart)

| | −10 dB | −9 dB | −8 dB | −7 dB | −6 dB | −5 dB | −3 dB | 0 dB | 5 dB | 10 dB | 15 dB |
|---|---|---|---|---|---|---|---|---|---|---|---|
| PACE V1 | 66.1 | 60.4 | 51.4 | 46.7 | 38.4 | 33.9 | 23.0 | 13.7 | 7.6 | 5.4 | 4.6 |
| NORA V2 | 90.2 | 84.9 | 76.2 | 70.4 | 57.4 | 44.6 | 30.3 | 13.9 | 6.9 | 3.8 | 4.8 |
| RADE V2 | 95.2 | 88.6 | 79.3 | 72.1 | 66.5 | 56.7 | 45.6 | 24.6 | 9.3 | 4.6 | 3.0 |

**Medium fading** (0.5 Hz, paths 1 ms apart)

| | −10 dB | −9 dB | −8 dB | −7 dB | −6 dB | −5 dB | −3 dB | 0 dB | 5 dB | 10 dB | 15 dB |
|---|---|---|---|---|---|---|---|---|---|---|---|
| PACE V1 | 74.8 | 66.0 | 60.6 | 48.1 | 41.7 | 33.8 | 23.8 | 16.3 | 8.2 | 5.7 | 6.6 |
| NORA V2 | 95.0 | 89.3 | 77.9 | 63.7 | 50.3 | 37.6 | 24.1 | 13.7 | 5.5 | 3.3 | 2.7 |
| RADE V2 | 97.4 | 95.3 | 90.1 | 81.9 | 72.2 | 57.4 | 34.3 | 16.4 | 5.0 | 2.7 | 2.9 |

**Fast fading** (1 Hz, paths 2 ms apart)

| | −10 dB | −9 dB | −8 dB | −7 dB | −6 dB | −5 dB | −3 dB | 0 dB | 5 dB | 10 dB | 15 dB |
|---|---|---|---|---|---|---|---|---|---|---|---|
| PACE V1 | 86.7 | 75.9 | 64.7 | 55.4 | 45.1 | 35.4 | 25.4 | 11.7 | 5.2 | 4.2 | 4.1 |
| NORA V2 | 97.9 | 91.8 | 82.8 | 69.7 | 59.1 | 41.9 | 23.7 | 10.5 | 5.7 | 4.0 | 3.0 |
| RADE V2 | 99.3 | 97.9 | 93.2 | 87.1 | 75.4 | 62.6 | 32.9 | 16.5 | 5.4 | 3.4 | 2.9 |

**Very fast fading** (3 Hz, paths 2 ms apart)

| | −10 dB | −9 dB | −8 dB | −7 dB | −6 dB | −5 dB | −3 dB | 0 dB | 5 dB | 10 dB | 15 dB |
|---|---|---|---|---|---|---|---|---|---|---|---|
| PACE V1 | 96.8 | 93.9 | 90.4 | 82.2 | 69.1 | 54.9 | 38.3 | 22.0 | 14.2 | 9.5 | 8.0 |
| NORA V2 | 99.7 | 99.5 | 98.7 | 92.9 | 80.9 | 68.1 | 39.1 | 19.8 | 8.6 | 3.9 | 4.4 |
| RADE V2 | 99.7 | 98.9 | 97.9 | 93.1 | 87.6 | 75.8 | 48.7 | 23.4 | 8.9 | 5.6 | 4.5 |

**Lightning static** (one crash a second)

| | −10 dB | −9 dB | −8 dB | −7 dB | −6 dB | −5 dB | −3 dB | 0 dB | 5 dB | 10 dB | 15 dB |
|---|---|---|---|---|---|---|---|---|---|---|---|
| PACE V1 | 79.2 | 68.4 | 56.6 | 44.2 | 34.9 | 25.8 | 17.2 | 9.3 | 5.0 | 3.6 | 3.8 |
| NORA V2 | 98.8 | 96.3 | 89.4 | 72.8 | 57.9 | 44.6 | 24.5 | 11.6 | 6.0 | 4.3 | 2.8 |
| RADE V2 | 99.7 | 99.7 | 98.2 | 92.7 | 78.8 | 67.2 | 38.7 | 20.1 | 6.4 | 3.2 | 2.7 |

**Carrier in the band** (6 dB over NORA V2)

| | −10 dB | −9 dB | −8 dB | −7 dB | −6 dB | −5 dB | −3 dB | 0 dB | 5 dB | 10 dB | 15 dB |
|---|---|---|---|---|---|---|---|---|---|---|---|
| PACE V1 | 36.3 | 24.4 | 16.6 | 13.8 | 8.7 | 8.3 | 6.4 | 4.8 | 3.1 | 3.5 | 3.3 |
| NORA V2 | 78.4 | 59.4 | 39.9 | 26.2 | 18.7 | 14.1 | 8.2 | 5.7 | 4.2 | 2.7 | 2.8 |
| RADE V2 | 99.7 | 99.7 | 99.7 | 99.7 | 99.7 | 99.7 | 99.7 | 99.7 | 99.7 | 99.7 | 99.7 |
