/* pace: a whole transmission from file to file.
   pace tx [-w weights] [-c CALL] [-g GRID] [-a] [-d seconds] [-p seconds] speech16k.wav air8k.wav     -a: callsign after the end too, -d: seconds before it is due again (0: every over)
   pace rx [-w weights] [-v] [-t] air8k.wav speech16k.wav                                   a text log goes to stdout; -v: a line every second; -t: how long the steps took */
#include "pace.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static float *wav_read(const char *path, int want, long *n) {
    FILE *f = fopen(path, "rb"); unsigned char h[12], c[8], q[16] = {0}; float *x = NULL; int fmt = 0, ch = 0, bits = 0, rate = 0; *n = 0;
    if (!f) { fprintf(stderr, "%s cannot be opened\n", path); return NULL; }
    if (fread(h, 1, 12, f) == 12 && !memcmp(h, "RIFF", 4) && !memcmp(h + 8, "WAVE", 4)) while (fread(c, 1, 8, f) == 8) {
        uint32_t len = c[4] | c[5] << 8 | c[6] << 16 | (uint32_t)c[7] << 24;
        if (!memcmp(c, "fmt ", 4) && len >= 16) { if (fread(q, 1, 16, f) != 16) break; fmt = q[0] | q[1] << 8; ch = q[2] | q[3] << 8; rate = q[4] | q[5] << 8 | q[6] << 16; bits = q[14] | q[15] << 8; if (len > 16 && fmt == 0xFFFE) { unsigned char e[10]; if (fread(e, 1, 10, f) != 10) break; fmt = e[8] | e[9] << 8; len -= 10; } if (fseek(f, (long)(len - 16 + (len & 1)), SEEK_CUR)) break; }
        else if (!memcmp(c, "data", 4)) {
            long b = bits / 8 * ch, k = b ? (long)(len / (uint32_t)b) : 0; if (rate != want || !((fmt == 1 && bits == 16) || (fmt == 3 && bits == 32))) { fprintf(stderr, "%s: wanted %d samples/s, 16 bit or 32 bit float; it has %d, %d bit\n", path, want, rate, bits); break; }
            unsigned char *d = malloc((size_t)b); x = calloc((size_t)k + 1920, sizeof(float)); if (!d || !x) { free(d); free(x); x = NULL; break; }
            for (long i = 0; i < k && fread(d, 1, (size_t)b, f) == (size_t)b; i++, *n = i) { if (bits == 16) x[i] = (float)(int16_t)(d[0] | d[1] << 8) / 32768; else memcpy(x + i, d, 4); }
            free(d); break;
        } else if (fseek(f, (long)(len + (len & 1)), SEEK_CUR)) break;
    }
    if (!x) fprintf(stderr, "%s cannot be used\n", path);
    fclose(f); return x;
}
static void le(unsigned char *p, uint32_t v, int n) { for (int i = 0; i < n; i++) p[i] = (unsigned char)(v >> 8 * i); }
static void head(FILE *f, int rate, long n) { unsigned char h[44] = {0}; memcpy(h, "RIFF", 4); le(h + 4, (uint32_t)(36 + 2 * n), 4); memcpy(h + 8, "WAVEfmt ", 8); le(h + 16, 16, 4); le(h + 20, 1, 2); le(h + 22, 1, 2); le(h + 24, (uint32_t)rate, 4); le(h + 28, (uint32_t)rate * 2, 4); le(h + 32, 2, 2); le(h + 34, 16, 2); memcpy(h + 36, "data", 4); le(h + 40, (uint32_t)(2 * n), 4); fseek(f, 0, SEEK_SET); fwrite(h, 1, 44, f); }
static void put(FILE *f, const float *x, long n) { for (long i = 0; i < n; i++) { float v = x ? x[i] * 32767 : 0; v = v > 32767 ? 32767 : v < -32768 ? -32768 : v; int k = (int)(v < 0 ? v - .5f : v + .5f); unsigned char b[2]; le(b, (uint32_t)k, 2); fwrite(b, 1, 2, f); } }

int main(int argc, char **argv) {
    const char *w = "weights/pace.bin", *call = "", *grid = "", *in = NULL, *out = NULL, *why; int v = 0, times = 0; pace_options o = pace_default_options();
    if (argc < 2 || (strcmp(argv[1], "tx") && strcmp(argv[1], "rx"))) { fprintf(stderr, "PACE %s\npace tx [-w weights] [-c CALL] [-g GRID] [-a] [-d seconds] [-p seconds] speech16k.wav air8k.wav\npace rx [-w weights] [-v] [-t] air8k.wav speech16k.wav\n", pace_version()); return 2; }
    for (int i = 2; i < argc; i++) {
        const char *a = argv[i]; int more = i + 1 < argc;
        if (!strcmp(a, "-w") && more) w = argv[++i]; else if (!strcmp(a, "-c") && more) call = argv[++i]; else if (!strcmp(a, "-g") && more) grid = argv[++i]; else if (!strcmp(a, "-d") && more) o.call_due = atof(argv[++i]); else if (!strcmp(a, "-p") && more) o.call_pause = atof(argv[++i]); else if (!strcmp(a, "-e") && more) o.call_ends = atoi(argv[++i]);
        else if (!strcmp(a, "-a")) o.call_after = 1; else if (!strcmp(a, "-v")) v = 1; else if (!strcmp(a, "-t")) times = 1; else if (!in) in = a; else out = a;
    }
    if (!out) { fprintf(stderr, "two files are needed\n"); return 2; }
    int tx = !strcmp(argv[1], "tx"); long n; float *x = wav_read(in, tx ? 16000 : 8000, &n); if (!x) return 1;
    pace_modem *m = pace_modem_open(w, &why); if (!m) { fprintf(stderr, "%s: %s\n", w, why); free(x); return 1; }
    FILE *f = fopen(out, "wb"); if (!f) { fprintf(stderr, "%s cannot be written\n", out); pace_modem_close(m); free(x); return 1; }
    long done = 0; head(f, tx ? 8000 : 16000, 0);
    if (tx) {
        float a[PACE_AIR]; pace_modem_set_options(m, &o); if ((*call || *grid) && !pace_modem_set_id(m, call, grid)) fprintf(stderr, "this callsign or grid square cannot be sent\n");
        for (long i = 0, busy = 1; busy || i < n; i += PACE_SPEECH) { busy = pace_modem_tx(m, i < n, i < n ? x + i : NULL, a); put(f, a, PACE_AIR); done += PACE_AIR; }
    } else {
        static float y[PACE_HEARD], late[8 * PACE_HEARD]; long nl = 0; int was = -1; double sum = 0, worst = 0; long k = 0; pace_status s; pace_event e;
        for (long i = 0; i + PACE_AIR <= n; i += PACE_AIR, k++) {
            clock_t t = clock(); int g = pace_modem_rx(m, x + i, y); double d = 1e3 * (double)(clock() - t) / CLOCKS_PER_SEC, now = (double)(i + PACE_AIR) / 8000; sum += d; worst = d > worst ? d : worst;
            if (nl + g > (long)(sizeof late / sizeof *late)) nl = 0;
            memcpy(late + nl, y, sizeof(float) * (size_t)g); nl += g; long p = nl < PACE_SPEECH ? nl : PACE_SPEECH; put(f, late, p); put(f, NULL, PACE_SPEECH - p); nl -= p; memmove(late, late + p, sizeof(float) * (size_t)nl); done += PACE_SPEECH;
            pace_modem_status(m, &s); int st = s.sync ? 2 : s.held; static const char *say[] = {"searching", "held", "locked"};
            if (st != was) { printf("%8.2f s  %s", now, say[st]); if (st) printf(", %s, %.1f Hz off", s.chirps ? "by its start" : "halfway", s.hz); printf("\n"); } was = st;
            if (v && st && k % 8 == 0) printf("%8.2f s  %.1f dB, %.2f Hz, %.2f ms, clock %.0f, fading %.1f Hz, carriers %d\n", now, s.snr, s.hz, s.ms, s.clock, s.fading, s.carriers);
            while (pace_modem_event(m, &e)) printf("%8.2f s  heard %s%s%s at %.2f s, %.1f dB, %.1f Hz\n", now, e.call, *e.call && *e.grid ? " " : "", e.grid, e.time, e.snr, e.hz);
        }
        if (times && k) printf("a step took %.2f ms, the longest %.1f\n", sum / (double)k, worst);
    }
    head(f, tx ? 8000 : 16000, done); fclose(f); pace_modem_close(m); free(x); return 0;
}
