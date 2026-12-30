# The PACE V1 signal

How PACE V1 is sent, in enough detail to write another transmitter or receiver. What the voice symbols mean is decided by the networks in `weights/pace.bin`, so both ends need the same file.

## In short

| | |
|---|---|
| Kind | one carrier, 500 symbols a second, root raised cosine, roll-off 0.2 |
| Width | 600 Hz: 300 Hz to either side of the center |
| Center | 1500 Hz in the audio of an SSB radio |
| Voice | a neural network turns 120 ms of speech into the phases of 56 symbols; there are no bits |
| Known symbols | 4 in every 60, for tuning, timing and the path |
| Frame | 60 symbols, 120 ms |
| Start and end | two chirps, 0.24 s |
| Callsign | in front of an over: 15 chirps, 0.96 s, only now and then; at both ends of an over: two ordinary frames, 0.24 s; inside pauses of the speech: one, 0.12 s |
| Peaks | limited to 1 dB over the average before the last filter |

Every symbol has strength 1. Only its phase carries something.

## An over

    [callsign] start  frame 0  frame 1  frame 2 ...  end

- **Start:** `U` then `D`. **End:** `D` then `U`. With n = 0 to 59: `U(n) = exp(-j pi n^2 / 60)`, `D(n) = exp(+j pi n^2 / 60)`.
- **Frame k** (counted from the last start) has its known block at symbol `P[k mod 6]`, `P = 0, 20, 20, 5, 18, 7`. The block is `exp(-j pi m^2 / 4)`, m = 0 to 3.
- **Voice:** the network gives 4 sets of 14 complex values a frame, one set for 30 ms. Each is brought to strength 1. The 56 places left free, in the order of time, j = 0 to 55, carry value `j div 4` (0 to 13) of set `j mod 4`.
- **Break in an over:** `end`, a callsign burst, `start`; the frame count begins again at 0.

## Callsign

A burst is 15 chirps of 32 symbols, `exp(-j pi n^2 / 32)`, each moved round to the right by twice its value, 0 to 15. The 15 values are made like this:

1. A 28-bit number `N` says what is sent:

| N from | what | how |
|---|---|---|
| 0 | usual callsign | six characters, a digit always in the third place (a space goes in front if needed, spaces at the end), from the sets 37, 36, 10, 27, 27, 27 |
| 262,177,560 | first four characters of a longer callsign | four times the set of 38 |
| 264,262,696 | last four characters of it | the same |
| 266,347,832 | grid square, such as EM73 | sets 18, 18, 10, 10 |
| 266,380,232 | free | a receiver must ignore what it does not know |

   Sets: 37 = space, 0-9, A-Z. 36 = 0-9, A-Z. 10 = 0-9. 27 = space, A-Z. 38 = the 37 and `/`. 18 = A-R. The first character counts most.
2. Twelve check bits: the remainder of `N x^12` by `x^12 + x^11 + x^3 + x^2 + x + 1`, then exclusive-or with hexadecimal 5A3.
3. `N` and the check bits, 40 bits, are ten values of 4 bits, `c0` (the lowest) to `c9`.
4. In the field of 16 with `x^4 + x + 1`, `a = 2`: value i of the burst is `c0 + c1 a^i + c2 a^2i + ... + c9 a^9i`, i = 0 to 14. Any ten right values give the other five.

A longer callsign takes two bursts: in front of a start the last four characters go first, after an end the first four.

### As a voice frame

One frame carries the same number: at the ends of an over, or in place of a quiet frame of speech. Its four known symbols are where they always are, so a receiver keeps following. The other 56 symbols, in the order they are sent, 0 to 55:

- **Marker:** symbols `floor(7 i / 2) + 1`, i = 0 to 15, are `exp(-j pi i^2 / 16 + j pi k i / 2)`. k is the kind: 0 a usual callsign or the first four characters of a longer one, 1 the last four, 2 a grid square, 3 free.
- **Bits:** `N` and its twelve check bits, 40 bits, highest first, go through a convolutional code of rate 1/2 and constraint length 7, octal 133 and 171, the newest bit at the top. It runs round: its memory begins with the last six bits. This gives 80 bits, for each bit first the one of 133, then the one of 171.
- **Order:** bit i of the 80 goes to place `27 i mod 80`. Places 2 m and 2 m + 1 are symbol m of the 40 that are not markers: `((1 - 2 b) + j (1 - 2 b')) / sqrt(2)`.

A receiver compares the markers with voice to notice such a frame. All copies of one kind in an over are the same, so they can be added up. The first two frames after a start and the last two before an end are where copies are expected, so a receiver can add them up before it decides. Without a clear marker it should ask for strong evidence from the whole frame: voice in noise sometimes looks like one. For the voice, the receiver uses the frame before once more.

### When it is sent

The receiver reads a burst right before any start and right after any end, so the sender is free to choose. The library does this, and each part can be set:

- in front of an over, as a burst: optional, off in the program here;
- otherwise as the first two frames after the start, and always as the last two before the end: the same frame twice, or the two halves of a longer callsign;
- inside a pause, as one frame, once the speaker has been quiet for 0.36 s and nothing waits, at most every 10 s. With a grid square, that takes its turn: callsign, callsign, grid square;
- if switched on, as a burst in a pause of a long over;
- nothing after an over.

While a callsign goes out the speech waits. It catches up by shortening later pauses, or for the single frame the same one.

## Shaping

1. Symbols through the root raised cosine filter.
2. Twelve times: limit the strength to 1 dB over the average (rms), then remove everything more than 300 Hz from the center.
3. Up to the center, take the real part.
