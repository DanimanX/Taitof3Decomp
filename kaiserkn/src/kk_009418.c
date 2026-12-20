/* ROM 0x009418: unwind the menu frame and redraw it from row D7 (bra 0x009288), up to the yield */
#include "kk_auto.h"

/* ROM 0x009400: move one row up and draw its two side tiles. */
static void sKk_009400(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[1] - 0x80u;
    r->a[1] = r->a[0];
    r->a[0] -= 2u; wr16(m, r->a[0], 0x851Cu);
    wr16(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[4], 0x851Du);
    r->a[7] += 4u;
}

/* ROM 0x0093E4: new row, then write the NUL-terminated string at (A2)+ (word aligned after). */
static void sKk_0093E4(const f3mem_t *m, f3regs_t *r)
{
    uint8_t c;

    push_long(m, r, 0x000093E8u);
    sKk_009400(m, r);
    r->d[6] &= 0xFFFFFF00u;
    r->a[0] -= 2u; wr16(m, r->a[0], (uint16_t)r->d[6]);
    for (;;) {
        c = rd8(m, r->a[2]); r->a[2] += 1u;
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | c;
        if (c == 0u) break;
        r->a[0] -= 2u; wr16(m, r->a[0], (uint16_t)r->d[6]);
    }
    r->d[0] = (r->a[2] + 1u) & 0xFFFFFFFEu;
    r->a[2] = r->d[0];
    r->a[7] += 4u;
}

int Kk_009418(const f3mem_t *m, f3regs_t *r)
{
    uint16_t c;
    int i;

    r->a[7] = r->a[6];                                          /* 0x009418 unlk a6 */
    r->a[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);             /* 0x00941A */
    for (i = 2; i <= 7; i++) {                                  /* 0x00941C movem.l (a7)+ */
        r->d[i] = rd32(m, r->a[7]); r->a[7] += 4u;
    }
    for (i = 0; i <= 2; i++) {
        r->a[i] = rd32(m, r->a[7]); r->a[7] += 4u;
    }
    push_word(m, r, (uint16_t)r->d[0]);                         /* 0x009288 */
    push_long(m, r, 0x0000928Eu);                               /* 0x00928A jsr $942a(pc) */
    Kk_00942A(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7])); r->a[7] += 2u; /* 0x00928E */

    for (i = 2; i >= 0; i--) push_long(m, r, r->a[i]);          /* 0x009290 movem.l -(a7) */
    for (i = 7; i >= 2; i--) push_long(m, r, r->d[i]);
    push_long(m, r, r->a[6]);                                   /* 0x009294 link.w a6,#0 */
    r->a[6] = r->a[7];

    r->a[2] = r->a[1];                                          /* 0x009298 */
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2]); r->a[2] += 2u;
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2]); r->a[2] += 2u;
    r->d[4] = set_word(r->d[4], (uint16_t)(0u - (((uint16_t)r->d[2] + 3u) * 2u))); /* 0x00929E */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);             /* 0x0092A6 */
    r->d[6] = set_word(r->d[6], 0x8300u);
    r->a[1] = r->a[0];
    r->a[0] -= 2u; wr16(m, r->a[0], 0x8518u);                   /* 0x0092AE */
    c = (uint16_t)r->d[2];
    do { r->a[0] -= 2u; wr16(m, r->a[0], 0x851Eu); } while (c-- != 0u);
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->a[0] -= 2u; wr16(m, r->a[0], 0x8519u);                   /* 0x0092BC */
    push_long(m, r, 0x000092C4u);
    sKk_0093E4(m, r);
    push_long(m, r, 0x000092C8u);
    sKk_009400(m, r);
    push_long(m, r, r->a[2]);                                   /* 0x0092C8 movem.l a1-a2,-(a7) */
    push_long(m, r, r->a[1]);
    r->d[5] = 0u;
    do {
        push_long(m, r, 0x000092D2u);                           /* 0x0092CE */
        sKk_0093E4(m, r);
        r->d[0] = rd32(m, r->a[2]); r->a[2] += 4u;              /* 0x0092D2 */
        if (r->d[0] >= 0x01000000u)                             /* 0x0092DC jsr (a1) value handler */
            return -1;                                          /* (no capture reaches it yet) */
        r->a[0] = r->a[1] - 0x80u;                              /* 0x0092F0 */
        r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + 1u));
    } while ((uint16_t)r->d[5] <= (uint16_t)r->d[3]);           /* 0x0092F6 */

    r->a[0] -= 2u; wr16(m, r->a[0], 0x851Au);                   /* 0x0092FA */
    c = (uint16_t)r->d[2];
    do { r->a[0] -= 2u; wr16(m, r->a[0], 0x851Fu); } while (c-- != 0u);
    r->a[0] -= 2u; wr16(m, r->a[0], 0x851Bu);                   /* 0x009308 */
    r->a[1] = rd32(m, r->a[7]);                                 /* 0x00930C */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[7] * -128);     /* 0x009310 */
    r->a[1] = r->a[1] + r->d[0] - 0x80u;                        /* 0x009316 */
    r->a[1] -= 2u;
    r->a[1] -= 2u; wr16(m, r->a[1], 0x873Eu);                   /* 0x00931C */
    c = (uint16_t)((uint16_t)r->d[2] - 1u);
    do {                                                        /* 0x009324 */
        r->a[1] -= 2u;
        wr16(m, r->a[1], (uint16_t)(rd16(m, r->a[1]) + 0x200u));
    } while (c-- != 0u);
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    push_word(m, r, 1u);                                        /* 0x00932C */
    push_long(m, r, 0x00009334u);                               /* 0x009330 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
