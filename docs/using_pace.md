# Using PACE V1 in a program

Compile `pace.c` and `net.c` as C99 with `-O3`; the `.inc` files and `tables.h` are included by them. Ship `pace.bin` with the program.

    pace_t *m = pace_open("pace.bin");                        // NULL if the file cannot be used
    pace_tx_set_id(m, "N0CALL", "");                          // callsign, and a grid square or ""

    // receive: 8 kHz audio from the radio in, 16 kHz speech out
    static float speech[PACE_RX_MAX_OUT(COUNT)];              // large: not on a small stack
    n = pace_rx(m, air, count, speech);                       // 0 while there is no signal
    pace_status_t s; pace_rx_status(m, &s);                   // lock, SNR, tuning, callsign

    // transmit: 16 kHz speech in, 8 kHz audio for the radio out
    pace_tx_reset(m);
    n = pace_tx(m, speech, count, air);                       // room for PACE_TX_MAX_OUT(count)
    n = pace_tx_end(m, air);                                  // when you stop talking; room for PACE_TX_END_MAX_OUT
    pace_rx_reset(m);                                         // before receiving again

- The nine calls are those of NORA and Mondrian: a program that has one of them changes the name in front, and takes the buffer sizes from `pace.h`.
- Any number of samples goes in. The work is done in lumps of 120 ms, so keep it off a real-time audio thread. One `pace_t` belongs to one thread at a time.
- After a lock several blocks of speech can arrive together. Queue them and play at 16 kHz.
- Mute the radio's own audio while `s.sync` is 1, and for 2 s after. PACE can be silent meanwhile, when the signal has faded away.
- `s.callsign` is the callsign of this over. It is sometimes read only at the very end, so it stays until the next over begins. This is the one to report to a map.
- Send all that `pace_tx_end` gives before unkeying: the last words, the callsign and the closing chirps are in it.
- After a change of frequency call `pace_rx_reset`.
- Give the receiver the audio before noise reduction, notch and AGC where you can. The signal is 600 Hz wide, centered on 1500 Hz.

## Callsigns

Nothing to do: two short copies go out at both ends of every over, and one inside a pause of the speech at most every 10 s, where the grid square takes turns with it.

## More

The second part of `pace.h`, `pace_modem_...`, does the same in steps of 120 ms and shows everything the receiver knows, such as the path, the fading and each callsign as it is heard. `pace_options` changes when callsigns are sent, or adds a longer and stronger form in front of an over. Both parts work on the same `pace_t`.

## What it shows

SNR is measured in 3 kHz on average power. From −12 to 10 dB it is within about 2 dB on a steady signal. Above that it reads low and stops at 20 dB.
