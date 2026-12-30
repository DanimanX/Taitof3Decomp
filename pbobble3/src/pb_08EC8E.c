/* ROM 0x08EC8E: draw sprite at A4+8/A4+0xC via Pb_002A70, advance fixed-point position, bounce Y in [0, 0xE8), and re-arm (A6) or deactivate if X is out of bounds. */
#include "pb_auto.h"

int Pb_08EC8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t d0, vy;
    uint16_t d0w, d1w, lo, hi;

    d0w = (uint16_t)(rd16(m, a4 + 8u) - 0x0038u);      /* 0x08EC8E..0x08EC96 move.w $8(a4), d0 ; subi.w #$38, d0 */
    d1w = (uint16_t)(rd16(m, a4 + 0x0Cu) - 0x0038u);   /* 0x08EC92..0x08EC9A move.w $c(a4), d1 ; subi.w #$38, d1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);

    push_word(m, r, 0u);                                /* 0x08EC9E move.w #$0, -(a7) */
    push_word(m, r, rd16(m, a4 + 0x22u));               /* 0x08ECA2 move.w $22(a4), -(a7) */
    push_word(m, r, d1w);                               /* 0x08ECA6 move.w d1, -(a7) */
    push_word(m, r, d0w);                               /* 0x08ECA8 move.w d0, -(a7) */
    push_word(m, r, 0u);                                /* 0x08ECAA move.w #$0, -(a7) */
    push_long(m, r, 0x0001F9F4u);                       /* 0x08ECAE move.l #$1f9f4, -(a7) */
    push_long(m, r, 0x0008ECBAu);                       /* 0x08ECB4 jsr $2a70.l */
    if (Pb_002A70(m, r) < 0) {
        return -1;
    }
    r->a[7] += 14u;                                     /* 0x08ECBA lea.l $e(a7), a7 */

    d0 = rd32(m, a4 + 0x10u);                           /* 0x08ECBE move.l $10(a4), d0 */
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + d0);            /* 0x08ECC2 add.l d0, $8(a4) */
    d0 = rd32(m, a4 + 0x14u);                           /* 0x08ECC6 move.l $14(a4), d0 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);      /* 0x08ECCA add.l d0, $c(a4) */
    r->d[0] = d0;

    if ((int16_t)rd16(m, a4 + 0x0Cu) < 0) {             /* 0x08ECCE..0x08ECD2 tst.w $c(a4) ; bpl.b $8ecdc */
        wr32(m, a4 + 0x0Cu, 0u);                        /* 0x08ECD4 clr.l $c(a4) */
        vy = (uint32_t)(-(int32_t)rd32(m, a4 + 0x14u)); /* 0x08ECD8 neg.l $14(a4) */
        wr32(m, a4 + 0x14u, vy);
    }

    if ((int16_t)rd16(m, a4 + 0x0Cu) >= 0x00E8) {       /* 0x08ECDC..0x08ECE2 cmpi.w #$e8, $c(a4) ; blt.b $8ecf0 */
        wr32(m, a4 + 0x0Cu, 0x00E80000u);               /* 0x08ECE4 move.l #$e80000, $c(a4) */
        vy = (uint32_t)(-(int32_t)rd32(m, a4 + 0x14u)); /* 0x08ECEC neg.l $14(a4) */
        wr32(m, a4 + 0x14u, vy);
    }

    d0w = rd16(m, a4 + 8u);                             /* 0x08ECF0 move.w $8(a4), d0 */
    r->d[0] = set_word(r->d[0], d0w);
    lo = rd16(m, 0x0008ED04u);                          /* 0x08ECF4 cmp2.w $8ed04(pc), d0 */
    hi = rd16(m, 0x0008ED06u);
    if ((uint16_t)(d0w - lo) <= (uint16_t)(hi - lo)) {  /* 0x08ECFA bcc.b $8ec86 */
        wr32(m, a6, 0x0008EC8Eu);                       /* 0x08EC86 move.l #$8ec8e, (a6) */
        r->a[7] += 4u;                                  /* 0x08EC8C rts */
        return 0;
    }

    wr8(m, a5 - 0x03EEu, 0xFFu);                        /* 0x08ECFC st.b -$3ee(a5) */
    wr32(m, a6, 0u);                                    /* 0x08ED00 clr.l (a6) */
    r->a[7] += 4u;                                      /* 0x08ED02 rts */
    return 0;
}
