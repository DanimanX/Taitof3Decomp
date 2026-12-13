/* ROM 0x0BF1C8: two ways of positioning the camera from A4's screen fields.
 * With a live object at A5+0x1BBC the three words of its sub-struct
 * (*(A1+0x44) + 0x10/0x12/0x14) are averaged into A4+0xA0 and A4+0xA4/A4+0x66.
 * Otherwise the frame/timer accumulator (A5+0x1BAC + A5+0x1BDC + A5+0x1BB0,
 * swapped to its high word) selects an 8-byte-stride frame record downwards
 * from table 0xC469A, and its three words become A4+0xA0/A4+0xA4/A4+0x66. */
#include "ea_auto.h"

/* 0x0C5778: clamp the word at A5-0x6104 into the signed bounds {0,9} at
 * 0xC5774 (the cmp2's d16(pc) is based on its displacement word 0x0C5780, so the bounds pair is {0, 9} at 0x0C5774/0x0C5776; a disassembler's $c5772 is 2 too low); outside them it becomes 0 (low) or 9 (high). */
static void call_0C5778(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t v = rd16(m, a5 - 0x6104u);            /* 0C5778 move.w -$6104(a5) */
    int16_t lo = (int16_t)rd16(m, 0x000C5774u);    /* 0C577C cmp2.w bounds */
    int16_t hi = (int16_t)rd16(m, 0x000C5776u);

    if ((int16_t)v < lo || (int16_t)v > hi) {      /* bcc $c5794 = in range */
        if ((int16_t)v > (int16_t)rd16(m, 0x000C5774u)) /* 0C5784 cmp.w / bgt */
            v = rd16(m, 0x000C5776u);              /* 0C5790 move.w $c5776(pc) */
        else
            v = rd16(m, 0x000C5774u);              /* 0C578A move.w $c5774(pc) */
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | v;
    r->a[7] += 4u;                                 /* 0C5794 rts */
}

int Ea_0BF1C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a1, a0;
    uint32_t d0 = r->d[0];
    uint16_t v;

    if ((int32_t)rd32(m, a5 + 0x1BBCu) <= 0)       /* 0BF1C8 tst.l / ble.w */
        goto slow;

    a1 = rd32(m, a5 + 0x1BBCu);                    /* 0BF1D0 movea.l */
    d0 = (d0 & 0xFFFF0000u) |
         rd16(m, rd32(m, a1 + 0x44u) + 0x10u);     /* 0BF1D4 move.w ([[$44,a1]],$10) */
    v = (uint16_t)(d0 & 0xFFFFu);
    r->d[0] = d0;
    {
        uint16_t w = rd16(m, rd32(m, a1 + 0x44u) + 0x12u); /* 0BF1DC */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | w;
        v = (uint16_t)(v + w);                     /* 0BF1E4 add.w d1,d0 */
        v = (uint16_t)((int16_t)v >> 1);           /* 0BF1E6 asr.w #1 */
        v = (uint16_t)(v + rd16(m, a1 + 0x0Cu));   /* 0BF1E8 add.w c(a1) */
        v = (uint16_t)(v - 0x10u);                 /* 0BF1EC subi.w #$10 */
        wr16(m, a4 + 0xA0u, v);                    /* 0BF1F0 move.w d0,a0(a4) */
        r->d[0] = (d0 & 0xFFFF0000u) | v;
        v = rd16(m, rd32(m, a1 + 0x44u) + 0x14u);  /* 0BF1F4 move.w ([[$44,a1]],$14) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | v;
        v = (uint16_t)(v + rd16(m, a1 + 0x10u));   /* 0BF1FC add.w 10(a1) */
        wr16(m, a4 + 0x66u, v);                    /* 0BF200 move.w d0,66(a4) */
        v = (uint16_t)(v - 0x2Eu);                 /* 0BF204 subi.w #$2e */
        wr16(m, a4 + 0xA4u, v);                    /* 0BF208 move.w d0,a4(a4) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | v;
    }
    r->a[7] = sp + 4u;                             /* 0BF20C rts */
    return 0;

slow:
    push_long(m, r, 0x000BF214u);                  /* 0BF20E jsr $c5778 */
    call_0C5778(m, r);
    d0 = r->d[0];

    a0 = 0x000C469Au;                              /* 0BF214 lea.l $c469a.l,a0 */
    a0 = rd32(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * 4)); /* 0BF21A */
    d0 = rd32(m, a5 + 0x1BACu);                    /* 0BF21E */
    d0 += rd32(m, a5 + 0x1BDCu);                   /* 0BF222 */
    d0 += rd32(m, a5 + 0x1BB0u);                   /* 0BF226 */
    d0 = (d0 << 16) | (d0 >> 16);                  /* 0BF22A swap d0 */
    r->d[0] = d0;
    r->a[0] = a0;

    do {
        a0 -= 8u;                                  /* 0BF22C suba.w #$8,a0 */
    } while ((int16_t)d0 < (int16_t)rd16(m, a0));  /* 0BF230 cmp.w / blt */
    r->a[0] = a0;
    a0 += 2u;                                      /* 0BF234 addq.w #$2,a0 */
    wr16(m, a4 + 0xA0u, rd16(m, a0)); a0 += 2u;    /* 0BF236 move.w (a0)+,a0(a4) */
    wr16(m, a4 + 0xA4u, rd16(m, a0)); a0 += 2u;    /* 0BF23A move.w (a0)+,a4(a4) */
    wr16(m, a4 + 0x66u, rd16(m, a0)); a0 += 2u;    /* 0BF23E move.w (a0)+,66(a4) */

    r->a[0] = a0;
    r->a[7] = sp + 4u;                             /* 0BF242 rts */
    return 0;
}
