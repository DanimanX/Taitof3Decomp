/* ROM 0x04BAA0: clear plane bit in A5+0x2DA4 and, if it was set, fill tilemap span A(A6)..C(A6) with 0x003F. */
#include "pb_auto.h"

/* ROM 0x04B74E: look up long flag bit index from table 0x04B75C by (D0 & 3) into D0. */
static int sub_04B74E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0_w = (uint16_t)(r->d[0] & 3u);           /* 0x04B74E andi.w #$3, d0 */

    r->d[0] = rd32(m, 0x0004B75Cu + (uint32_t)d0_w * 4u); /* 0x04B752 move.l $4b75c(pc,d0.w*4), d0 */
    r->a[7] += 4u;                                      /* 0x04B75A rts */
    return 0;
}

/* ROM 0x04B824: select tilemap plane A0 from table 0x04B83A by (D0 & 3) and offset by (A5-0x626) + 2*D1.w. */
static int sub_04B824(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0_w = (uint16_t)(r->d[0] & 3u);           /* 0x04B824 andi.w #$3, d0 */
    uint32_t a0 = rd32(m, 0x0004B83Au + (uint32_t)d0_w * 4u); /* 0x04B828 movea.l $4b83a(pc,d0.w*4), a0 */
    uint32_t d1_ext = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1];

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x0626u); /* 0x04B830 adda.w -$626(a5), a0 */
    a0 += d1_ext;                                       /* 0x04B834 adda.w d1, a0 */
    a0 += d1_ext;                                       /* 0x04B836 adda.w d1, a0 */

    r->d[0] = set_word(r->d[0], d0_w);
    r->a[0] = a0;
    r->a[7] += 4u;                                      /* 0x04B838 rts */
    return 0;
}

int Pb_04BAA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint32_t save_sp = a6 - 12u;
    uint32_t save2_sp;
    uint32_t bit_addr;
    uint16_t d0_w, d1_w;
    uint8_t bit, cur;

    wr32(m, a6, r->a[6]);                               /* 0x04BAA0 link.w a6, #$0 */
    r->a[7] = save_sp;                                  /* 0x04BAA4 movem.l d0-d1/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);

    r->d[0] = set_word(r->d[0], rd16(m, a6 + 8u));      /* 0x04BAA8 move.w $8(a6), d0 */
    push_long(m, r, 0x0004BAB0u);                       /* 0x04BAAC bsr.w $4b74e */
    sub_04B74E(m, r);

    save2_sp = r->a[7] - 12u;                           /* 0x04BAB0 movem.l d0-d1/a0, -(a7) */
    r->a[7] = save2_sp;
    wr32(m, save2_sp + 0u, r->d[0]);
    wr32(m, save2_sp + 4u, r->d[1]);
    wr32(m, save2_sp + 8u, r->a[0]);

    d0_w = (uint16_t)r->d[0];
    push_word(m, r, d0_w);                              /* 0x04BAB8..0x04BABA move.w d0,-(a7) ; move.w (a7)+,d0 */
    r->a[7] += 2u;

    d1_w = (uint16_t)(d0_w >> 3);                       /* 0x04BABC..0x04BABE move.w d0,d1 ; lsr.w #3,d1 */
    bit_addr = a5 + 0x2DA4u + (uint32_t)(int32_t)(int16_t)d1_w; /* 0x04BAB4..0x04BAC0 lea $2da4(a5),a0 ; adda.w d1,a0 */
    bit = (uint8_t)(d0_w & 7u);                         /* 0x04BAC2 andi.w #$7, d0 */
    cur = rd8(m, bit_addr);                             /* 0x04BAC6 bclr.b d0, (a0) */
    wr8(m, bit_addr, (uint8_t)(cur & ~(1u << bit)));

    r->d[0] = rd32(m, save2_sp + 0u);                   /* 0x04BAC8 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save2_sp + 4u);
    r->a[0] = rd32(m, save2_sp + 8u);
    r->a[7] = save_sp;

    if ((cur & (1u << bit)) != 0u) {                    /* 0x04BACC beq.b $4baea */
        r->d[0] = set_word(r->d[0], rd16(m, a6 + 8u));  /* 0x04BACE move.w $8(a6), d0 */
        r->d[1] = set_word(r->d[1], rd16(m, a6 + 10u)); /* 0x04BAD2 move.w $a(a6), d1 */
        push_long(m, r, 0x0004BADAu);                   /* 0x04BAD6 bsr.w $4b824 */
        sub_04B824(m, r);

        d0_w = (uint16_t)(rd16(m, a6 + 12u) - (uint16_t)r->d[1]); /* 0x04BADA..0x04BADE move.w $c(a6),d0 ; sub.w d1,d0 */
        do {                                            /* 0x04BAE0..0x04BAE6 move.w #$3f,d1 ; move.w d1,(a0)+ ; dbra d0 */
            wr16(m, r->a[0], 0x003Fu);
            r->a[0] += 2u;
        } while (d0_w-- != 0u);
    }

    r->d[0] = rd32(m, save_sp + 0u);                    /* 0x04BAEA movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[6] = rd32(m, a6);                              /* 0x04BAEE unlk a6 */
    r->a[7] = sp + 4u;                                  /* 0x04BAF0 rts */
    return 0;
}
