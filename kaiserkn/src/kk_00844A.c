/* ROM 0x00844A: thunk (jmp $9412): return from a menu item - drop the frame, redraw the
 * service menu from item 0, then wait one frame. */
#include "kk_auto.h"

/* ROM 0x009400: move one row up and draw its two side tiles. */
static void sKk_009400(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[1] - 0x80u;                                  /* 0x009400 */
    r->a[1] = r->a[0];                                          /* 0x009404 */
    r->a[0] -= 2u; wr16(m, r->a[0], 0x851Cu);                   /* 0x009406 */
    wr16(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[4], 0x851Du); /* 0x00940A */
    r->a[7] += 4u;                                              /* 0x009410 rts */
}

/* ROM 0x0093E4: new row, then write the NUL-terminated string at (A2)+ (word aligned after). */
static void sKk_0093E4(const f3mem_t *m, f3regs_t *r)
{
    uint8_t c;

    push_long(m, r, 0x000093E8u);                               /* 0x0093E4 jsr $9400(pc) */
    sKk_009400(m, r);
    r->d[6] &= 0xFFFFFF00u;                                     /* 0x0093E8 */
    r->a[0] -= 2u; wr16(m, r->a[0], (uint16_t)r->d[6]);         /* 0x0093EA */
    for (;;) {
        c = rd8(m, r->a[2]); r->a[2] += 1u;                     /* 0x0093EC */
        r->d[6] = (r->d[6] & 0xFFFFFF00u) | c;
        if (c == 0u) break;
        r->a[0] -= 2u; wr16(m, r->a[0], (uint16_t)r->d[6]);     /* 0x0093F0 */
    }
    r->d[0] = r->a[2] + 1u;                                     /* 0x0093F4 */
    r->d[0] &= 0xFFFFFFFEu;                                     /* 0x0093F8 */
    r->a[2] = r->d[0];
    r->a[7] += 4u;                                              /* 0x0093FE rts */
}

/* ROM 0x009412: latch the inputs, unwind the frame and redraw the menu (0x009288). */
static int sKk_009412(const f3mem_t *m, f3regs_t *r)
{
    uint16_t c;
    int i;

    wr8(m, r->a[5] + 0x138Au, rd8(m, r->a[5] + 0x138Bu));       /* 0x009412 */
    r->a[7] = r->a[6];                                          /* 0x009418 unlk a6 */
    r->a[6] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);             /* 0x00941A */
    for (i = 2; i <= 7; i++) {                                  /* 0x00941C movem.l (a7)+ */
        r->d[i] = rd32(m, r->a[7]); r->a[7] += 4u;
    }
    for (i = 0; i <= 2; i++) {
        r->a[i] = rd32(m, r->a[7]); r->a[7] += 4u;
    }
    push_word(m, r, (uint16_t)r->d[0]);                         /* 0x009288 (bra.w skips the moveq) */
    push_long(m, r, 0x0000928Eu);                               /* 0x00928A jsr $942a(pc) */
    Kk_00942A(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7])); r->a[7] += 2u; /* 0x00928E */

    for (i = 2; i >= 0; i--) push_long(m, r, r->a[i]);          /* 0x009290 movem.l -(a7) */
    for (i = 7; i >= 2; i--) push_long(m, r, r->d[i]);
    push_long(m, r, r->a[6]);                                   /* 0x009294 link.w a6,#0 */
    r->a[6] = r->a[7];

    r->a[2] = r->a[1];                                          /* 0x009298 */
    r->d[2] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2]); r->a[2] += 2u;   /* 0x00929A */
    r->d[3] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[2]); r->a[2] += 2u;
    r->d[4] = set_word(r->d[4], (uint16_t)(0u - (((uint16_t)r->d[2] + 3u) * 2u))); /* 0x00929E..0x0092A4 */
    r->d[7] = set_word(r->d[7], (uint16_t)r->d[0]);             /* 0x0092A6 */
    r->d[6] = set_word(r->d[6], 0x8300u);                       /* 0x0092A8 */
    r->a[1] = r->a[0];                                          /* 0x0092AC */
    r->a[0] -= 2u; wr16(m, r->a[0], 0x8518u);                   /* 0x0092AE */
    c = (uint16_t)r->d[2];                                      /* 0x0092B2 */
    do { r->a[0] -= 2u; wr16(m, r->a[0], 0x851Eu); } while (c-- != 0u); /* 0x0092B4 */
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    r->a[0] -= 2u; wr16(m, r->a[0], 0x8519u);                  /* 0x0092BC */
    push_long(m, r, 0x000092C4u);                               /* 0x0092C0 jsr $93e4(pc) */
    sKk_0093E4(m, r);
    push_long(m, r, 0x000092C8u);                               /* 0x0092C4 jsr $9400(pc) */
    sKk_009400(m, r);
    push_long(m, r, r->a[2]);                                   /* 0x0092C8 movem.l a1-a2,-(a7) */
    push_long(m, r, r->a[1]);
    r->d[5] = 0u;                                               /* 0x0092CC */
    do {
        push_long(m, r, 0x000092D2u);                           /* 0x0092CE jsr $93e4(pc) */
        sKk_0093E4(m, r);
        r->d[0] = rd32(m, r->a[2]); r->a[2] += 4u;              /* 0x0092D2 */
        if (r->d[0] >= 0x01000000u)                             /* 0x0092D4 item value handler */
            return -1;                                          /* 0x0092DC (no capture reaches it yet) */
        r->a[0] = r->a[1] - 0x80u;                              /* 0x0092F0 */
        r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + 1u));  /* 0x0092F4 */
    } while ((uint16_t)r->d[5] <= (uint16_t)r->d[3]);           /* 0x0092F6 */

    r->a[0] -= 2u; wr16(m, r->a[0], 0x851Au);                   /* 0x0092FA */
    c = (uint16_t)r->d[2];                                      /* 0x0092FE */
    do { r->a[0] -= 2u; wr16(m, r->a[0], 0x851Fu); } while (c-- != 0u); /* 0x009300 */
    r->a[0] -= 2u; wr16(m, r->a[0], 0x851Bu);                   /* 0x009308 */
    r->a[1] = rd32(m, r->a[7]);                                 /* 0x00930C */
    r->d[0] = (uint32_t)((int32_t)(int16_t)r->d[7] * -128);     /* 0x009310..0x009312 */
    r->a[1] = r->a[1] + r->d[0] - 0x80u;                        /* 0x009316 */
    r->a[1] -= 2u;                                              /* 0x00931A */
    r->a[1] -= 2u; wr16(m, r->a[1], 0x873Eu);                   /* 0x00931C */
    c = (uint16_t)((uint16_t)r->d[2] - 1u);                     /* 0x009320..0x009322 */
    do {                                                        /* 0x009324 */
        r->a[1] -= 2u;
        wr16(m, r->a[1], (uint16_t)(rd16(m, r->a[1]) + 0x200u));
    } while (c-- != 0u);
    r->d[0] = set_word(r->d[0], 0xFFFFu);
    push_word(m, r, 1u);                                       /* 0x00932C */
    push_long(m, r, 0x00009334u);                               /* 0x009330 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_00844A(const f3mem_t *m, f3regs_t *r)
{
    return sKk_009412(m, r);                                    /* 0x00844A jmp $9412(pc) */
}
