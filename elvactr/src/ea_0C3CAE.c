/* ROM 0x0C3CAE: allocate one of the 16 particle-slot records (0x20 bytes each
 * at A4+0x414, helper 0x0C3A90), stamp the frame's X/Y from the record's
 * frame table (helper 0x0BFA46, selector 6), store them packed as
 * (x<<16|0x8000, y<<16|0x8000) at +0x8/+0xC of the slot, set its handler
 * 0x0C446C and its timer (+0x2), then arm/expire the A4+0xB2 timeout.
 * Returns D0 = -1. */
#include "ea_auto.h"

/* 0x0BFA46: frame (X,Y) lookup -- word `sel` of the table at record+0xA, high
 * byte = X, low byte = Y (both signed); with `flag` set the frame index is
 * flipped (sel^1 for 0..3), X is negated and slid by ((cols+1)<<4)-1 where
 * cols is the word 2 bytes into the pointer held at (record). */
static void s_bfa46(const f3mem_t *m, uint32_t a0, uint16_t sel, uint16_t flag,
                    uint16_t *ox, uint16_t *oy)
{
    uint16_t d0 = 0u, d1 = 0u, d2 = sel;

    /* 0x0BFA56 bmi */
    if ((int16_t)d2 >= 0) {
        /* 0x0BFA58 cmpi.w #$3,d2 ; 0x0BFA5C bhi.b $bfa68 */
        if ((uint16_t)d2 <= 3u) {
            /* 0x0BFA5E tst.w $1a(a7) ; 0x0BFA62 beq.b $bfa68 */
            if (flag != 0u)
                d2 = (uint16_t)(d2 ^ 1u);                    /* 0x0BFA64 eori.w #$1 */
        }
        d1 = rd16(m, a0 + 0x0Au + (uint32_t)(uint16_t)(d2 * 2u)); /* 0x0BFA68 */
        /* 0x0BFA6C bfexts d1{16:8},d0 = sign-extended bits 15..8 */
        d0 = (uint16_t)(int16_t)(int8_t)(uint8_t)(d1 >> 8);
        d1 = (uint16_t)(int16_t)(int8_t)(uint8_t)(d1 & 0xFFu);    /* 0x0BFA70 ext.w */
    }
    /* 0x0BFA72 tst.w $1a(a7) ; 0x0BFA76 beq.b $bfa88 */
    if (flag != 0u) {
        uint16_t t;
        d0 = (uint16_t)(-(int16_t)d0);                       /* 0x0BFA78 neg.w */
        t = rd16(m, rd32(m, a0) + 2u);                       /* 0x0BFA7A ([a0],$2) */
        t = (uint16_t)(t + 1u);                              /* 0x0BFA80 */
        t = (uint16_t)(t << 4);                              /* 0x0BFA82 */
        t = (uint16_t)(t - 1u);                              /* 0x0BFA84 */
        d0 = (uint16_t)(d0 + t);                             /* 0x0BFA86 */
    }
    *ox = d0;                                                /* 0x0BFA88 */
    *oy = d1;                                                /* 0x0BFA8C */
}

/* 0x0C3A90: take the next free particle slot among the 16 records at A4+0x414
 * (0x20 bytes each, a used slot has bit 7 of its first byte set), walking from
 * the rotating index A4+0x212, mark it used, add it to the pointer list at
 * A4+0x190 indexed by the new count A4+0x14E, and return D0 = -1 in A0 = slot.
 * When the count is already 15 it returns D0 = 0 and leaves A0 alone. */
static void s_0c3a90(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t d0, d1;

    /* 0x0C3A94 cmpi.w #$f,$14e(a4) ; 0x0C3A9A bge.b $c3ad4 */
    if ((int16_t)rd16(m, a4 + 0x014Eu) >= 0xF) {
        r->d[0] = 0u;                                        /* 0x0C3AD4 moveq #$0,d0 */
        return;
    }
    d0 = rd16(m, a4 + 0x0212u);                              /* 0x0C3A9C */
    a0 = a4 + 0x0414u;                                       /* 0x0C3AA0 lea.l $414(a4),a0 */
    for (;;) {
        d0 = (uint16_t)((d0 + 1u) & 0x000Fu);                /* 0x0C3AA4 addq.w / 0x0C3AA6 andi.w */
        d1 = (uint16_t)(d0 << 5);                            /* 0x0C3AAC lsl.w #$5,d1 */
        /* 0x0C3AAE tst.b (a0,d1.w) ; 0x0C3AB2 bmi.b $c3aa4 */
        if ((rd8(m, a0 + (uint32_t)d1) & 0x80u) == 0u)
            break;
    }
    wr16(m, a4 + 0x0212u, d0);                               /* 0x0C3AB4 */
    a0 += (uint32_t)d1;                                      /* 0x0C3AB8 adda.w d1,a0 */
    wr8(m, a0, 0xFFu);                                       /* 0x0C3ABA st.b (a0) */
    wr16(m, a4 + 0x014Eu, (uint16_t)(rd16(m, a4 + 0x014Eu) + 1u)); /* 0x0C3ABC */
    d0 = rd16(m, a4 + 0x014Eu);                              /* 0x0C3AC0 */
    /* 0x0C3AC4 lea.l $190(a4),a1 ; 0x0C3AC8 move.l a0,(a1,d0.w*4) */
    wr32(m, a4 + 0x0190u + (uint32_t)d0 * 4u, a0);

    r->d[0] = 0xFFFFFFFFu;                                   /* 0x0C3ACC moveq #$ff,d0 */
    r->a[0] = a0;
}

static int ea_0c3cae_body(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0];
    uint32_t obj;
    uint16_t x, y;
    uint16_t w;

    wr16(m, a4 + 0x082Eu, (uint16_t)d1);                     /* 0x0C3CAE move.w d1,$82e(a4) */

    push_long(m, r, 0x0C3CB6u);                              /* 0x0C3CB2 bsr.w $c3a90 */
    s_0c3a90(m, r);
    a0 = r->a[0];
    d0 = r->d[0];

    /* 0x0C3CB6 beq.b $c3d0c */
    if ((uint16_t)d0 != 0u) {
        d2 = set_word(d2, rd16(m, a4 + 0x006Au));            /* 0x0C3CB8 */
        obj = rd32(m, a4 + 0x009Cu);

        /* 0x0C3CBC..0x0C3CC6: push (long)record, (word)6, (word)A4+0x6A */
        r->a[7] -= 8u;
        wr32(m, r->a[7] + 0u, obj);
        wr16(m, r->a[7] + 4u, 6u);
        wr16(m, r->a[7] + 6u, (uint16_t)d2);
        push_long(m, r, 0x0C3CCCu);                          /* 0x0C3CC6 jsr $bfa46.l */
        s_bfa46(m, obj, 6u, (uint16_t)d2, &x, &y);
        r->a[7] += 4u;                                       /* the helper's rts */
        wr16(m, r->a[7] + 0u, x);                            /* 0x0BFA88 move.w d0,$14(a7) */
        wr16(m, r->a[7] + 2u, y);                            /* 0x0BFA8C move.w d1,$16(a7) */

        d0 = set_word(d0, rd16(m, r->a[7] + 0u));            /* 0x0C3CCC move.w (a7)+,d0 */
        d1 = set_word(d1, rd16(m, r->a[7] + 2u));            /* 0x0C3CCE move.w (a7)+,d1 */
        r->a[7] += 4u;                                       /* 0x0C3CD0 addq.w #$4,a7 */

        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x00A0u))); /* 0x0C3CD2 */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x00A4u))); /* 0x0C3CD6 */
        d0 = (d0 << 16) | (d0 >> 16);                        /* 0x0C3CDA swap d0 */
        d1 = (d1 << 16) | (d1 >> 16);                        /* 0x0C3CDC swap d1 */
        d0 = set_word(d0, 0x8000u);                          /* 0x0C3CDE move.w #$8000,d0 */
        d1 = set_word(d1, 0x8000u);                          /* 0x0C3CE2 move.w #$8000,d1 */
        wr32(m, a0 + 0x08u, d0);                             /* 0x0C3CE6 move.l d0,$8(a0) */
        wr32(m, a0 + 0x0Cu, d1);                             /* 0x0C3CEA move.l d1,$c(a0) */
        wr8(m, a0 + 0x01u, (uint8_t)(d2 & 0xFFu));           /* 0x0C3CEE move.b d2,$1(a0) */
        wr32(m, a0 + 0x04u, 0x000C446Cu);                    /* 0x0C3CF2 move.l #$c446c,$4(a0) */
        wr16(m, a0 + 0x02u, 0x003Cu);                        /* 0x0C3CFA move.w #$3c,$2(a0) */
        /* 0x0C3D00 tst.w $b2(a4) ; 0x0C3D04 beq.b $c3d0c */
        if (rd16(m, a4 + 0x00B2u) != 0u)
            wr16(m, a0 + 0x02u, 0x0028u);                    /* 0x0C3D06 move.w #$28,$2(a0) */
    }

    /* 0x0C3D0C tst.w $b2(a4) ; 0x0C3D10 beq.b $c3d20 */
    if (rd16(m, a4 + 0x00B2u) != 0u) {
        w = (uint16_t)(rd16(m, a4 + 0x00B4u) - 1u);          /* 0x0C3D12 subq.w #$1,$b4(a4) */
        wr16(m, a4 + 0x00B4u, w);
        /* 0x0C3D16 bgt.b $c3d20 */
        if ((int16_t)w <= 0) {
            wr16(m, a4 + 0x00B4u, 0u);                       /* 0x0C3D18 clr.w $b4(a4) */
            wr16(m, a4 + 0x00B2u, 0u);                       /* 0x0C3D1C clr.w $b2(a4) */
        }
    }

    r->d[1] = d1;                                            /* the packed Y word */
    r->d[0] = 0xFFFFFFFFu;                                   /* 0x0C3D20 moveq #$ff,d0 */
    r->a[7] += 4u;                                           /* 0x0C3D22 rts */
    return 0;
}

/* 0x0C3CAE leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_0C3CAE(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_0c3cae_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
