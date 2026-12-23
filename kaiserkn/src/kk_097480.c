/* ROM 0x097480: enqueue sound serial command (arg0 | 0xA8), 4-digit BCD value arg1 via 0x09772C, and 0xFF terminator via 0x097786. */
#include "kk_auto.h"

/* ROM 0x097786: enqueue byte at SP+4 into A5+0x302E ring buffer (write index A5+0x30B0, read index A5+0x30B2). */
static int sKk_097786(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x302Eu;                                    /* 0x097786 lea.l $302e(a5),a0 */
    uint16_t d0w = rd16(m, a5 + 0x30B0u);                          /* 0x09778A move.w $30b0(a5),d0 */

    wr8(m, a0 + (int16_t)d0w, rd8(m, r->a[7] + 4u));               /* 0x09778E move.b $4(a7),(a0,d0.w) */
    d0w = (uint16_t)(d0w + 1u);                                    /* 0x097794 addq.w #$1,d0 */
    if (d0w == 0x0080u) {                                          /* 0x097796..0x09779A cmpi.w #$80,d0 ; bne.b $9779e */
        d0w = 0u;                                                  /* 0x09779C moveq #$0,d0 */
    }
    if (d0w == rd16(m, a5 + 0x30B2u)) {                            /* 0x09779E..0x0977A2 cmp.w $30b2(a5),d0 ; bne.b $977a8 */
        r->d[0] = 0u;                                              /* 0x0977A4 moveq #$0,d0 */
    } else {
        wr16(m, a5 + 0x30B0u, d0w);                                /* 0x0977A8 move.w d0,$30b0(a5) */
        r->d[0] = 1u;                                              /* 0x0977AC moveq #$1,d0 */
    }

    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x0977AE rts */
    return 0;
}

/* ROM 0x09772C: format 32-bit value A6+8 as (A6+12)*2 ASCII digits in A5+0x30B4, pack into BCD bytes, and enqueue via 0x097786. */
static int sKk_09772C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6, a0;
    uint16_t cnt, d2w;

    push_long(m, r, r->a[6]);                                      /* 0x09772C link.w a6,#$0 */
    a6 = r->a[7];
    r->a[6] = a6;
    push_long(m, r, r->d[2]);                                      /* 0x097730 movem.l d2,-(a7) */

    cnt = rd16(m, a6 + 12u);                                       /* 0x097734 move.w $c(a6),d0 */
    push_word(m, r, (uint16_t)(cnt << 1));                         /* 0x097738..0x09773A asl.w #$1,d0 ; move.w d0,-(a7) */
    push_word(m, r, 0x0030u);                                      /* 0x09773C move.w #$30,-(a7) */
    push_long(m, r, a5 + 0x30B4u);                                 /* 0x097740 pea.l $30b4(a5) */
    push_long(m, r, rd32(m, a6 + 8u));                             /* 0x097744 move.l $8(a6),-(a7) */
    push_long(m, r, 0x0009774Cu);                                  /* 0x097748 bsr.w $977b0 */
    Kk_0977B0(m, r);
    r->a[7] += 12u;                                                /* 0x09774C lea.l $c(a7),a7 */

    a0 = a5 + 0x30B4u;                                             /* 0x097750 lea.l $30b4(a5),a0 */
    d2w = (uint16_t)(cnt - 1u);                                    /* 0x097754..0x097758 move.w $c(a6),d2 ; subq.w #$1,d2 */
    for (;;) {
        uint8_t hi = (uint8_t)((rd8(m, a0) - 0x30u) << 4);         /* 0x09775A..0x097760 */
        uint8_t lo = (uint8_t)(rd8(m, a0 + 1u) - 0x30u);           /* 0x097762..0x097764 */
        uint8_t bcd = (uint8_t)(hi | lo);                          /* 0x097768 or.b d1,d0 */
        a0 += 2u;
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | lo;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | bcd;
        push_long(m, r, a0);                                       /* 0x09776A movem.l a0,-(a7) */
        r->a[7] -= 2u;                                             /* 0x09776E move.b d0,-(a7) */
        wr8(m, r->a[7], bcd);
        push_long(m, r, 0x00097774u);                              /* 0x097770 bsr.w $97786 */
        sKk_097786(m, r);
        r->a[7] += 2u;                                             /* 0x097774 addq.l #$2,a7 */
        a0 = rd32(m, r->a[7]);                                     /* 0x097776 movem.l (a7)+,a0 */
        r->a[7] += 4u;
        d2w = (uint16_t)(d2w - 1u);                                /* 0x09777A dbra d2,$9775a */
        if (d2w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->d[2] = rd32(m, r->a[7]);                                    /* 0x09777E movem.l (a7)+,d2 */
    r->a[7] += 4u;
    r->a[7] = a6;                                                  /* 0x097782 unlk a6 */
    r->a[6] = rd32(m, a6);
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x097784 rts */
    return 0;
}

int Kk_097480(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;
    uint8_t cmd;
    uint32_t val;

    push_long(m, r, r->a[6]);                                      /* 0x097480 link.w a6,#$0 */
    a6 = r->a[7];
    r->a[6] = a6;

    cmd = (uint8_t)(rd8(m, a6 + 8u) | 0xA8u);                      /* 0x097484..0x097488 move.b $8(a6),d0 ; ori.b #$a8,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | cmd;
    r->a[7] -= 2u;                                                 /* 0x09748C move.b d0,-(a7) */
    wr8(m, r->a[7], cmd);
    push_long(m, r, 0x00097492u);                                  /* 0x09748E bsr.w $97786 */
    sKk_097786(m, r);
    r->a[7] += 2u;                                                 /* 0x097492 addq.l #$2,a7 */

    val = (uint32_t)(int32_t)(int16_t)rd16(m, a6 + 10u);           /* 0x097494..0x097498 move.w $a(a6),d0 ; ext.l d0 */
    push_word(m, r, 2u);                                           /* 0x09749A move.w #$2,-(a7) */
    push_long(m, r, val);                                          /* 0x09749E move.l d0,-(a7) */
    push_long(m, r, 0x000974A4u);                                  /* 0x0974A0 bsr.w $9772c */
    sKk_09772C(m, r);
    r->a[7] += 6u;                                                 /* 0x0974A4 addq.l #$6,a7 */

    r->a[7] -= 2u;                                                 /* 0x0974A6 move.b #$ff,-(a7) */
    wr8(m, r->a[7], 0xFFu);
    push_long(m, r, 0x000974AEu);                                  /* 0x0974AA bsr.w $97786 */
    sKk_097786(m, r);
    r->a[7] += 2u;                                                 /* 0x0974AE addq.l #$2,a7 */

    r->a[7] = a6;                                                  /* 0x0974B0 unlk a6 */
    r->a[6] = rd32(m, a6);
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x0974B2 rts */
    return 0;
}
