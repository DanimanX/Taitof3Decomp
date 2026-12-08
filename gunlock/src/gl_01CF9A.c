/* ROM 0x01CF9A: per-frame tile/scroll update for an object: flush the tile
 * buffer (0x12C04), advance the scroll origin A5-0x7F58 and the word at
 * A4+0x32 by -8, add (A5-0x2954's low word << 16)/0x400 to the position at
 * A4+0x38 and mirror its high word into A4+0x34/+0x18, then run the state
 * helper 0x1310A; when the script pc is 0x1D4F6 it queues script 0x1CFFC
 * through 0x16AA, clears A4+0x30 and re-arms the object at 0x1CFFA. */
#include "gl_auto.h"

/* 0x01310A: d0.w = A4+0x18 - A4+0x1A; a value below 0x40 returns at
 * 0x13118, anything else continues into the 0x1311A state machine (not
 * translated - no capture reaches it). */
static int h1310A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(rd16(m, r->a[4] + 0x18u) - rd16(m, r->a[4] + 0x1Au));

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;       /* 0x01310A move.w $18(a4),d0 */
    if ((int16_t)d0w >= 0x40)                      /* 0x01310E sub.w ; 0x013112 ; 0x013116 bge */
        return -1;                                 /* 0x01311A state machine, not translated */
    r->a[7] += 4u;                                 /* 0x013118 rts */
    return 0;
}

int Gl_01CF9A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;
    uint16_t w;

    push_long(m, r, 0x01CFA0u);                    /* 0x01CF9A jsr $12c04.l */
    Gl_012C04(m, r);

    w = (uint16_t)(rd16(m, a5 - 0x7F58u) - 8u);    /* 0x01CFA0 subq.w #$8,-$7f58(a5) */
    wr16(m, a5 - 0x7F58u, w);
    w = (uint16_t)(rd16(m, r->a[4] + 0x32u) - 8u); /* 0x01CFA4 subq.w #$8,$32(a4) */
    wr16(m, r->a[4] + 0x32u, w);

    d0 = rd32(m, a5 - 0x2954u);                    /* 0x01CFA8 move.l -$2954(a5),d0 */
    d0 = (d0 << 16) | (d0 >> 16);                  /* 0x01CFAC swap d0 */
    d0 &= 0xFFFF0000u;                             /* 0x01CFAE clr.w d0 */
    d0 = (uint32_t)((int32_t)d0 / (int32_t)0x400); /* 0x01CFB0 divs.l #$400,d0 */
    r->d[0] = d0;

    d1 = rd32(m, r->a[4] + 0x38u) + d0;            /* 0x01CFB8..0x01CFBE */
    wr32(m, r->a[4] + 0x38u, d1);
    r->d[1] = d1;
    d1 = (d1 << 16) | (d1 >> 16);                  /* 0x01CFC2 swap d1 */
    r->d[1] = d1;
    wr16(m, r->a[4] + 0x34u, d1 & 0xFFFFu);        /* 0x01CFC4 move.w d1,$34(a4) */
    wr16(m, r->a[4] + 0x18u, d1 & 0xFFFFu);        /* 0x01CFC8 move.w d1,$18(a4) */

    push_long(m, r, 0x01CFD2u);                    /* 0x01CFCC jsr $1310a.l */
    if (h1310A(m, r) < 0) return -1;

    if (rd32(m, r->a[4] + 0x1Cu) == 0x0001D4F6u) { /* 0x01CFD2 cmpi.l #$1d4f6,$1c(a4) ; beq */
        push_long(m, r, 0x1CFFCu);                 /* 0x01CFDE move.l #$1cffc,-(a7) */
        push_word(m, r, 0x0001u);                  /* 0x01CFE4 move.w #$1,-(a7) */
        push_long(m, r, 0x01CFEEu);                /* 0x01CFE8 jsr $16aa.l */
        Gl_0016AA(m, r);
        r->a[7] += 6u;                             /* 0x01CFEE addq.l #$6,a7 */
        wr8(m, r->a[4] + 0x30u, 0u);               /* 0x01CFF0 sf.b $30(a4) */
        wr32(m, r->a[4], 0x0001CFFAu);             /* 0x01CFF4 move.l #$1cffa,(a4) */
    }
    r->a[7] = sp + 4u;                             /* 0x01CFFA/0x01CFDC rts */
    return 0;
}
