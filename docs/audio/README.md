# Listening examples

The talker is from LibriSpeech, train-clean-360, speaker 7832, 7832-114468-0000, [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). `original` was converted to 16 kHz, trimmed and set to an even loudness. The others are that recording after a simulated HF channel, 20 Hz off tune, set to the same loudness: `_pace` through PACE, `_nora2` through NORA V2 and `_rade2` through FreeDV's RADE V2, each with its own transmitter and receiver. The speaker was not used to train PACE or NORA V2.

The level is NORA V2's average SNR in 3 kHz, and the peak power is the same for all three. `0dB` and `-8dB` have noise only. `-5dB_fading` has two paths 0.5 ms apart fading at 0.1 Hz. Fading differs from one time to the next: this one was picked for its average strength, before anything was received.
