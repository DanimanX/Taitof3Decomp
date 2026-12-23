/* ROM 0x0515C0: debug menu task: build the entry list at 0x4161A6 (0x0518C2), draw it
 * (0x05181E, 0x0515CC, 0x05189A) up to the first per-character frame wait. */
#include "kk_auto.h"

/* ROM 0x051A14: wait A5+0x6310 frames. Returns 1 when it yields (arrival at 0x000A86). */
static int sub_051A14(const f3mem_t *m, f3regs_t *r)
{
    uint16_t n;

    push_long(m, r, r->d[0]);                                      /* 0x051A14 movem.l d0,-(a7) */
    n = rd16(m, r->a[5] + 0x6310u);                                /* 0x051A18 */
    r->d[0] = set_word(r->d[0], n);
    if (n != 0u) {
        push_word(m, r, 1u);                                       /* 0x051A22 move.w #1,-(a7) */
        push_long(m, r, 0x00051A2Au);                              /* 0x051A26 jsr $a86.w */
        r->pc = 0x000A86u;
        return 1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x051A34 */
    r->a[7] += 8u;                                                 /* movem pop + rts */
    return 0;
}

/* ROM 0x051984: draw string A0, or clear A5+0x6314 words of the text layer. */
static int sub_051984(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, a1;

    r->a[7] -= 16u;                                                /* 0x051984 movem.l d0-d1/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);

    wr8(m, a5 + 0x6313u, 0xFFu);                                   /* 0x051988 */
    d0 = set_word(r->d[0], rd16(m, a5 + 0x630Cu));                 /* 0x05198E */
    d1 = set_word(r->d[1], rd16(m, a5 + 0x630Eu));                 /* 0x051992 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 1));              /* 0x051996 */
    d1 = (uint32_t)((int32_t)(int16_t)d1 * 0x80);                  /* 0x051998 */
    a1 = 0x0061CECEu;                                              /* 0x05199C */
    a1 -= (uint32_t)(int32_t)(int16_t)d0;                          /* 0x0519A2 */
    a1 -= (uint32_t)(int32_t)(int16_t)d1;                          /* 0x0519A4 */
    r->d[1] = d1;

    if ((int16_t)rd16(m, a5 + 0x6314u) < 0) {                      /* 0x0519A6 */
        r->d[0] = (uint32_t)((rd8(m, a5 + 0x6312u) & 0x7Eu) | 0x81u); /* 0x0519AE..0x0519BC */
        for (;;) {
            wr8(m, a1, (uint8_t)r->d[0]);                          /* 0x0519C0 */
            wr8(m, a1 + 1u, rd8(m, r->a[0]));                      /* 0x0519C2 */
            r->a[0] += 1u;
            if (rd8(m, r->a[0]) == 0u) {                           /* 0x0519C6 */
                break;
            }
            a1 -= 2u;                                              /* 0x0519CC */
            r->a[1] = a1;
            push_long(m, r, 0x000519D6u);                          /* 0x0519D0 jsr $51a14 */
            if (sub_051A14(m, r)) {
                return 1;
            }
        }
    } else {
        r->d[0] = set_word(d0, rd16(m, a5 + 0x6314u));             /* 0x0519E8 */
        while ((uint16_t)r->d[0] != 0u) {                          /* 0x0519EC */
            wr16(m, a1, 0u);                                       /* 0x0519F2 */
            r->a[1] = a1;
            push_long(m, r, 0x000519FCu);                          /* 0x0519F6 jsr $51a14 */
            if (sub_051A14(m, r)) {
                return 1;
            }
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u)); /* 0x0519FC */
            a1 -= 2u;                                              /* 0x0519FE */
        }
        wr16(m, a5 + 0x6314u, 0xFFFFu);                            /* 0x051A08 */
    }

    wr8(m, a5 + 0x6313u, 0xFFu);                                   /* 0x0519DC */
    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x0519E2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[7] += 20u;                                                /* movem pop + rts */
    return 0;
}

/* ROM 0x0518C2: build the 16-byte entry records at 0x4161A6 from ROM 0x051A42/0x051ADC. */
static void sub_0518C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, a2;

    wr8(m, a5 + 0x630Au, 0u);                                      /* 0x0518C2 */
    wr32(m, a5 + 0x62FAu, 0x00051972u);                            /* 0x0518CC */
    a0 = 0x004161A6u;
    a1 = 0x00051A42u;
    a2 = 0x00051ADCu;
    r->d[0] = 0u;                                                  /* 0x0518E2 */
    r->d[1] = set_word(r->d[1], 5u);                               /* 0x0518E4 */

    while ((int32_t)rd32(m, a1) >= 0) {                            /* 0x0518E8 */
        wr16(m, a0, (uint16_t)r->d[0]);                            /* 0x0518EE */
        wr16(m, a0 + 2u, (uint16_t)r->d[1]);                       /* 0x0518F0 */
        r->a[4] = rd32(m, a1);                                     /* 0x0518F4 */
        if (rd8(m, r->a[4]) == 0u) {                               /* 0x0518F6 */
            wr32(m, a0 + 4u, rd32(m, a5 + 0x62FAu));               /* 0x05194E */
            wr32(m, a0 + 8u, 0u);
        } else {
            wr32(m, a0 + 4u, rd32(m, a1));                         /* 0x051962 */
            wr32(m, a0 + 8u, rd32(m, a2));
        }
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 1u));     /* 0x051902 */
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + 1u));
        a0 += 16u;
        a1 += 4u;
        a2 += 4u;
    }
    wr32(m, a0, 0xFFFFFFFFu);                                      /* 0x051918 */
    wr32(m, a0 + 4u, 0xFFFFFFFFu);
    wr32(m, a0 + 8u, 0xFFFFFFFFu);
    wr32(m, a0 + 12u, 0xFFFFFFFFu);
    a0 -= 16u;                                                     /* 0x051936 */
    wr32(m, a5 + 0x62F6u, a0);                                     /* 0x05193A */
    wr32(m, a5 + 0x62FAu, 0x004161A6u);                            /* 0x051944 */
    r->a[0] = a0;
    r->a[1] = 0x004161A6u;
    r->a[2] = a2;
}

int Kk_0515C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    sub_0518C2(m, r);                                              /* 0x0515C0 jmp $518c2 */

    r->a[1] = 0x004161A6u;                                         /* 0x05181E (via 0x0515C6) */
    do {
        wr16(m, a5 + 0x630Cu, 0x000Au);                            /* 0x051824 */
        wr16(m, a5 + 0x630Eu, rd16(m, r->a[1] + 2u));              /* 0x05182A */
        wr16(m, a5 + 0x6310u, 0u);                                 /* 0x051830 */
        wr8(m, a5 + 0x6312u, 4u);                                  /* 0x051836 */
        r->a[0] = rd32(m, r->a[1] + 4u);                           /* 0x05183C */
        push_long(m, r, 0x00051846u);                              /* 0x051840 jsr $51984 */
        if (sub_051984(m, r)) {
            return 0;
        }
        r->a[1] += 16u;                                            /* 0x051846 */
    } while ((int32_t)rd32(m, r->a[1]) >= 0);                      /* 0x05184A */

    r->a[1] = 0x004161A6u;                                         /* 0x0515CC */
    r->a[0] = 0x00051978u;
    push_long(m, r, 0x000515DCu);
    if (Kk_05187A(m, r) < 0) {
        return -1;
    }
    wr8(m, a5 + 0x6312u, 0x12u);                                   /* 0x0515DC */
    push_long(m, r, 0x000515E8u);
    if (Kk_051854(m, r) < 0) {
        return -1;
    }

    wr16(m, a5 + 0x630Cu, 0x000Au);                                /* 0x05189A */
    wr16(m, a5 + 0x630Eu, 2u);
    wr16(m, a5 + 0x6310u, 4u);
    wr8(m, a5 + 0x6312u, 0x10u);
    r->a[0] = 0x0005197Au;                                         /* 0x0518B2 */
    push_long(m, r, 0x000518BCu);
    if (sub_051984(m, r)) {
        return 0;                                                  /* yielded in 0x051A14 */
    }
    return -1;                                                     /* 0x0518BC jmp $515ee (not counted: impossible, the text is longer than one letter, so drawing it yields) */
}
