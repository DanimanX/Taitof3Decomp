/* ROM 0x07C0AE: advance the wobble angle (A4+0x82 += A4+0x83), compute the
 * rounded base angle at A4+0x38 (byte + 8, masked to the 16-entry step) and
 * draw the object once through the 0x7C0D0 body with the two angles added,
 * then restore the base angle, subtract the wobble and fall through into
 * 0x7C0D0 again for the second draw.  The shared body ends in 0x3C830's rts. */
#include "gl_auto.h"

/* ROM 0x009E4E: D0 = (int16)sin_tbl[D0 & 0xFF] (256-word table at 0x9EF6) */
static void sine_9E4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t idx = r->d[0] & 0xFFu;

    r->a[0] = 0x0009EF6u;                          /* lea $9ef6(pc),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x9EF6u + idx * 2u); /* ext.l */
}

/* ROM 0x009E5E: D0 = (int16)cos_tbl[D0 & 0xFF] (256-word table at 0x9F76) */
static void cos_9E5E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t idx = r->d[0] & 0xFFu;

    r->a[0] = 0x0009F76u;                          /* lea $9f76(pc),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, 0x9F76u + idx * 2u); /* ext.l */
}

/* ROM 0x03C830: angle table lookup on D4, then sin/cos * D4 into A1->$14/$18
 * (A1 = 0 -> store -1 at (A1)).  Entered with jmp from 0x7C0F8. */
static int tail_3C830(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1, d0, d4, d5;
    int32_t idx;

    push_long(m, r, 0x03C834u);                    /* 0x03C830 jsr $3c61c(pc) */
    if (Gl_03C61C(m, r) < 0) {
        return -1;
    }
    a1 = r->a[1];
    d4 = r->d[4];
    d5 = r->d[5];

    d4 = (d4 & 0xFFFF0000u) | (d4 & 0x0003u);      /* 0x03C834 andi.w #3,d4 */
    d4 = (d4 & 0xFFFF0000u) | (((d4 & 0xFFFFu) << 4) & 0xFFFFu); /* 0x03C838 lsl.w #4 */
    d4 = (d4 & 0xFFFF0000u) |
         (uint16_t)((d4 & 0xFFFFu) + rd16(m, a5 - 0x5CF0u)); /* 0x03C83A add.w */
    idx = (int32_t)(int16_t)(d4 & 0xFFFFu);
    d4 = (d4 & 0xFFFF0000u) | rd16(m, (uint32_t)(0x3C59C + idx * 2)); /* 0x03C83E */
    r->d[4] = d4;

    if (rd8(m, a5 - 0x34EFu) == 0u) {              /* 0x03C844 tst.b ; 0x03C848 beq */
        wr32(m, a1, 0xFFFFFFFFu);                  /* 0x03C87A move.l #-1,(a1) */
        r->a[1] = 0u;                              /* 0x03C880 suba.l a1,a1 */
        return 0;                                  /* 0x03C884 rts */
    }

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (d5 & 0xFFu); /* 0x03C84C move.b d5,d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | (r->d[0] & 0xFFu); /* 0x03C84E move.b d0,d1 */
    push_long(m, r, 0x03C856u);                    /* 0x03C850 jsr $9e5e */
    cos_9E5E(m, r);
    r->a[7] += 4u;
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) *
                         (int32_t)(int16_t)(d4 & 0xFFFFu)); /* 0x03C856 muls.w d4,d0 */
    r->d[0] = r->d[0] << 6;                        /* 0x03C858 asl.l #6,d0 */
    d0 = r->d[0];
    d0 = (d0 << 16) | (d0 >> 16);                  /* 0x03C85A swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu); /* 0x03C85C ext.l d0 */
    wr32(m, a1 + 0x14u, r->d[0]);                  /* 0x03C85E move.l d0,$14(a1) */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[1] & 0xFFu); /* 0x03C862 move.b d1,d0 */
    push_long(m, r, 0x03C86Au);                    /* 0x03C864 jsr $9e4e */
    sine_9E4E(m, r);
    r->a[7] += 4u;
    r->d[0] = (uint32_t)((int32_t)(int16_t)(r->d[0] & 0xFFFFu) *
                         (int32_t)(int16_t)(d4 & 0xFFFFu)); /* 0x03C86A muls.w d4,d0 */
    r->d[0] = r->d[0] << 6;                        /* 0x03C86C asl.l #6,d0 */
    d0 = r->d[0];
    d0 = (d0 << 16) | (d0 >> 16);                  /* 0x03C86E swap d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu); /* 0x03C870 ext.l d0 */
    wr32(m, a1 + 0x18u, r->d[0]);                  /* 0x03C872 move.l d0,$18(a1) */

    return 0;                                      /* 0x03C878 rts */
}

/* ROM 0x07C0D0 .. 0x07C0FE: one draw pass.  Ends with the jmp into 0x3C830,
 * whose rts pops the *caller's* return address (left to the caller here). */
static int body_07C0D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[5] & 0xFFu); /* 0x07C0D0 move.b d5,d0 */
    push_long(m, r, 0x07C0D8u);                    /* 0x07C0D2 jsr $9e4e */
    sine_9E4E(m, r);
    r->a[7] += 4u;
    d0 = (uint32_t)((int32_t)r->d[0] >> 2);        /* 0x07C0D8 asr.l #2,d0 */
    d0 += rd32(m, a4 + 0xCu);                      /* 0x07C0DA add.l $c(a4),d0 */
    r->d[0] = d0;
    r->d[1] = d0;                                  /* 0x07C0DE move.l d0,d1 */

    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[5] & 0xFFu); /* 0x07C0E0 move.b d5,d0 */
    push_long(m, r, 0x07C0E8u);                    /* 0x07C0E2 jsr $9e5e */
    cos_9E5E(m, r);
    r->a[7] += 4u;
    d0 = (uint32_t)((int32_t)r->d[0] >> 2);        /* 0x07C0E8 asr.l #2,d0 */
    d0 += rd32(m, a4 + 0x8u);                      /* 0x07C0EA add.l $8(a4),d0 */
    r->d[0] = d0;

    r->d[4] = 0x00070001u;                         /* 0x07C0EE move.l #$70001,d4 */
    r->a[0] = a4 + 0x8u;                           /* 0x07C0F4 lea $8(a4),a0 */

    return tail_3C830(m, r);                       /* 0x07C0F8 jmp $3c830 */
}

int Gl_07C0AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d7;

    /* 0x07C0AE move.b $82(a4),d7 ; 0x07C0B2 add.b $83(a4),d7 */
    d7 = (r->d[7] & 0xFFFFFF00u) |
         ((rd8(m, a4 + 0x82u) + rd8(m, a4 + 0x83u)) & 0xFFu);
    r->d[7] = d7;
    wr8(m, a4 + 0x82u, (uint8_t)d7);               /* 0x07C0B6 move.b d7,$82(a4) */

    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 0x38u); /* 0x07C0BA */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (((r->d[5] & 0xFFu) + 8u) & 0xFFu); /* 0x07C0BE */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | ((r->d[5] & 0xFFu) & 0xF0u);       /* 0x07C0C0 */

    push_word(m, r, r->d[5] & 0xFFFFu);            /* 0x07C0C4 move.w d5,-(a7) */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (((r->d[5] & 0xFFu) + (d7 & 0xFFu)) & 0xFFu);
                                                   /* 0x07C0C6 add.b d7,d5 */

    push_long(m, r, 0x07C0CCu);                    /* 0x07C0C8 jsr $7c0d0(pc) */
    if (body_07C0D0(m, r) < 0) {                   /* its tail rts pops 0x7C0CC */
        return -1;
    }
    r->a[7] += 4u;                                 /* 0x07C0C8 jsr return popped */

    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, r->a[7]); /* 0x07C0CC move.w (a7)+,d5 */
    r->a[7] += 2u;
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (((r->d[5] & 0xFFu) - (d7 & 0xFFu)) & 0xFFu);
                                                   /* 0x07C0CE sub.b d7,d5 */

    if (body_07C0D0(m, r) < 0) {                   /* falls into 0x7C0D0 again */
        return -1;
    }
    r->a[7] += 4u;                                 /* 0x03C878 rts pops our caller */
    return 0;
}
