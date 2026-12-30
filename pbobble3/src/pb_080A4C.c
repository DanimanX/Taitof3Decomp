/* ROM 0x080A4C: draw blinking "GAME OVER" text while A5-0x466 is non-zero,
 * resetting the blink counter A5-0x468 when A5-0x466 changes. */
#include "pb_auto.h"

/* ROM 0x08A8A8: draw a null-terminated ASCII string at (D0.w, D1.w) with
 * attribute D2.w using the font table at 0x08A98C and Pb_002A70. */
static int sPb_08A8A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d0w, d1w, d2w, d3w;
    uint32_t d4;
    uint8_t ch;
    int rc;

    r->a[7] = sp - 28u;                         /* 0x08A8A8 movem.l d0-d4/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[1]);

    r->a[1] = 0x0008A98Cu;                      /* 0x08A8AC lea.l $8a98c.l,a1 */
    r->d[3] &= 0xFFFF0000u;                     /* 0x08A8B2 clr.w d3 */
    for (;;) {
        ch = rd8(m, r->a[0]);                   /* 0x08A8B4 move.b (a0)+,d3 */
        r->a[0] += 1u;
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | ch;
        if (ch == 0u) {                         /* 0x08A8B6 beq.b $8a8f4 */
            break;
        }
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)(ch - 0x20u); /* 0x08A8B8 subi.b #$20,d3 */
        d3w = (uint16_t)((uint16_t)r->d[3] << 2); /* 0x08A8BC lsl.w #$2,d3 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
        d4 = rd32(m, r->a[1] + (uint32_t)(int32_t)(int16_t)d3w); /* 0x08A8BE move.l (a1,d3.w),d4 */
        r->d[4] = d4;
        if (d4 != 0u) {                         /* 0x08A8C2 beq.b $8a8f0 */
            push_long(m, r, r->d[0]);           /* 0x08A8C4 movem.l d0,-(a7) */
            d0w = (uint16_t)r->d[0];
            if (d4 == 0x000152F0u) {            /* 0x08A8C8..0x08A8CE cmpi.l #$152f0,d4 ; bne.b $8a8d2 */
                /* 0x08A8D0 (no capture reaches it yet, not counted) */
                d0w = (uint16_t)(d0w - 4u);
                r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
            }
            d1w = (uint16_t)r->d[1];
            d2w = (uint16_t)r->d[2];
            push_word(m, r, 0u);                /* 0x08A8D2 move.w #$0,-(a7) */
            push_word(m, r, d2w);               /* 0x08A8D6 move.w d2,-(a7) */
            push_word(m, r, d1w);               /* 0x08A8D8 move.w d1,-(a7) */
            push_word(m, r, d0w);               /* 0x08A8DA move.w d0,-(a7) */
            push_word(m, r, 0u);                /* 0x08A8DC move.w #$0,-(a7) */
            push_long(m, r, d4);                /* 0x08A8E0 move.l d4,-(a7) */
            push_long(m, r, 0x0008A8E8u);       /* 0x08A8E2 jsr $2a70.l */
            rc = Pb_002A70(m, r);
            if (rc < 0) {
                return rc;
            }
            r->a[7] += 14u;                     /* 0x08A8E8 lea.l $e(a7),a7 */
            r->d[0] = rd32(m, r->a[7]);         /* 0x08A8EC movem.l (a7)+,d0 */
            r->a[7] += 4u;
        }
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + 8u); /* 0x08A8F0 addq.w #$8,d0 */
    }
    r->d[0] = rd32(m, r->a[7] + 0u);            /* 0x08A8F4 movem.l (a7)+,d0-d4/a0-a1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[7] = sp + 4u;                          /* 0x08A8F8 rts */
    return 0;
}

int Pb_080A4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint8_t d0b = rd8(m, a5 - 0x0466u);         /* 0x080A4C move.b -$466(a5),d0 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b != 0u) {                            /* 0x080A50 beq.b $80a7e */
        if (d0b != rd8(m, a5 - 0x0465u)) {      /* 0x080A52..0x080A56 cmp.b -$465(a5),d0 ; beq.b $80a5c */
            wr16(m, a5 - 0x0468u, 0u);          /* 0x080A58 clr.w -$468(a5) */
        }
        if ((rd8(m, a5 - 0x0467u) & 0x20u) == 0u) { /* 0x080A5C..0x080A62 btst.b #$5,-$467(a5) ; bne.b $80a7a */
            r->a[0] = 0x00080A86u;              /* 0x080A64 lea.l $80a86(pc),a0 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x007Cu; /* 0x080A68 move.w #$7c,d0 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0070u; /* 0x080A6C move.w #$70,d1 */
            r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0127u; /* 0x080A70 move.w #$127,d2 */
            push_long(m, r, 0x00080A7Au);       /* 0x080A74 jsr $8a8a8.l */
            int rc = sPb_08A8A8(m, r);
            if (rc < 0) {
                return rc;
            }
        }
        wr16(m, a5 - 0x0468u, (uint16_t)(rd16(m, a5 - 0x0468u) + 1u)); /* 0x080A7A addq.w #$1,-$468(a5) */
    }
    wr8(m, a5 - 0x0465u, rd8(m, a5 - 0x0466u)); /* 0x080A7E move.b -$466(a5),-$465(a5) */
    r->a[7] = sp + 4u;                          /* 0x080A84 rts */
    return 0;
}
