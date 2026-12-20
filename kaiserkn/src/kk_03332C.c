/* ROM 0x03332C: AI task body: pick a script (2AE04), draw a random repeat count, start the first wait in 02A8A2 */
#include "kk_auto.h"

/* ROM 0x001FFA: advance the 16-bit PRNG at (A5-0x1E40), new word in D0.w */
static void sKk_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t v = rd16(m, r->a[5] - 0x1E40u);                    /* 0x001FFA */
    v ^= 0x9630u;                                               /* 0x001FFE */
    v = (uint16_t)(v - 0x6553u);                                /* 0x002002 */
    v = (uint16_t)((v << 2) | (v >> 14));                       /* 0x002006 */
    r->d[0] = set_word(r->d[0], v);
    wr16(m, r->a[5] - 0x1E40u, v);                              /* 0x002008 */
    r->a[7] += 4u;                                              /* 0x00200C rts */
}

/* ROM 0x001FF4: two PRNG steps, D0 = first:second (falls through into 001FFA) */
static void sKk_001FF4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001FF8u);                                 /* 0x001FF4 jsr $1ffa(pc) */
    sKk_001FFA(m, r);
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                /* 0x001FF8 swap d0 */
    sKk_001FFA(m, r);                                           /* fall through, rts to caller */
}

int Kk_03332C(const f3mem_t *m, f3regs_t *r)
{
    int rc;
    uint16_t w;

    if (r->pc != 0x03332Cu)
        return -1;                  /* resumes inside 02A8A2 (no capture reaches it yet) */

    r->a[0] = 0x03331Cu;                                        /* 0x03332C */
    push_long(m, r, 0x033336u);                                 /* 0x033330 */
    rc = Kk_02AE04(m, r);
    if (rc)
        return rc;
    if ((uint16_t)r->d[0] != 0u)                                /* 0x033336 beq.b */
        r->a[0] = 0x033324u;                                    /* 0x033338 */

    push_long(m, r, r->a[0]);                                   /* 0x03333C movem.l a0,-(a7) */
    push_long(m, r, 0x033344u);                                 /* 0x033340 jsr $1ff4.w */
    sKk_001FF4(m, r);
    r->a[0] = rd32(m, r->a[7]);                                 /* 0x033344 */
    r->a[7] += 4u;

    w = (uint16_t)(r->d[0] & 3u);                               /* 0x033348 */
    w = (uint16_t)(w + w);                                      /* 0x03334C */
    r->d[0] = set_word(r->d[0], w);
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0] + w));          /* 0x03334E */

    push_long(m, r, r->d[1]);                                   /* 0x033352 */
    wr16(m, r->a[2] + 0x58u, 0u);                               /* 0x033356 */
    push_long(m, r, 0x033360u);                                 /* 0x03335A jsr $2a8a2 */
    push_word(m, r, 1u);                                        /* 0x02A8A2 move.w #1,-(a7) */
    push_long(m, r, 0x02A8AAu);                           /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
