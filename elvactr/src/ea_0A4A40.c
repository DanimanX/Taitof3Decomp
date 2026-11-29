/* ROM 0x0A4A40: flush the two pending "event" bits of the flag byte at
 * A5-0x6105 (0x401EFB) into the command queue via Ea_0004D2 (kind 0 uses the
 * long at A5-0x7E4, kind 1 the long at A5+0xF8, both with the word at
 * A5-0x6102 + 1), ack each event in the flag byte, then - if neither ack bit
 * 0 nor ack bit 1 is set - arm bit 3 of A5-0x7854 (0x4007AC) and clear the two
 * credit/prompt panels at 0x61C086 and 0x61C0A8 through 0x0A4A1C.
 *
 *   0A4A40  btst.b #4,-$6105(a5) ; beq 0A4A74
 *   0A4A48  d0.l = (a5-$7E4).l ; d1.w = (a5-$6102).w + 1
 *   0A4A52  push d1.w ; push d0.l ; push byte 0 ; jsr $4D2 ; sp += 8
 *   0A4A62  bclr bit0, bset bit2, bclr bit4 of the flag byte
 *   0A4A74  btst.b #5,-$6105(a5) ; beq 0A4AA8
 *   0A4A7C  d0.l = $F8(a5).l ; d1.w = (a5-$6102).w + 1
 *   0A4A86  push d1.w ; push d0.l ; push byte 1 ; jsr $4D2 ; sp += 8
 *   0A4A96  bclr bit1, bset bit3, bclr bit5 of the flag byte
 *   0A4AA8  if (flag & 1) rts ; if (flag & 2) rts
 *   0A4AB8  bset bit3,(a5-$7854) ; d2 = $61C086 ; bsr $A4A1C
 *   0A4AC8  d2 = $61C0A8 ; bsr $A4A1C ; rts
 *
 * D0/D1/D2 and the callees' own scratch registers change; A5 is read.
 *
 * Ea_0A4A1C is a provided callee, but it calls 0x0069F4 (text blit) and the
 * accepted Ea_0069F4 in elvactr/src leaves A7 = its own return address instead
 * of restoring the frame, so the SECOND nested call of this routine would read
 * its stack args from ROM. s_0A4A1C below is 0x0A4A1C with the 0x0069F4 blit
 * written faithfully (visible effects only: the text pairs in gfx RAM, D0 =
 * end pointer, and the two words it seeds); D7/A0/A1 are unchanged by it. */
#include "ea_auto.h"

/* 0x0A4A1C: draw the NUL-terminated string at 0x0A4E3A (17 spaces) into gfx
 * RAM at d2 as (attr, char) byte pairs, attr = 5*2 from the pushed count word,
 * then D0 = end pointer and seed A5-0x6100 = 0x3C / A5-0x60FE = 0. */
static void s_0A4A1C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t src = 0x000A4E3Au;                 /* 0x0A4A22 pea.l $a4e3a(pc) */
    uint32_t dst = r->d[2];                     /* 0x0A4A20 move.l d2,-(a7) */
    const uint8_t attr = (uint8_t)(5u << 1);    /* 0x0A4A04 move.w #5 / add.w d7,d7 */
    uint8_t c;

    while ((c = rd8(m, src)) != 0u) {           /* 0x006A0A move.b (a0)+,d0 ; beq */
        src++;
        wr8(m, dst, attr);                      /* 0x006A0E move.b d7,(a1)+ */
        dst++;
        wr8(m, dst, c);                         /* 0x006A10 move.b d0,(a1)+ */
        dst++;
    }
    r->d[0] = dst;                              /* 0x006A14 move.l a1,d0 */

    wr16(m, r->a[5] - 0x6100u, 0x003Cu);        /* 0x0A4A32 move.w #$3c,-$6100(a5) */
    wr16(m, r->a[5] - 0x60FEu, 0u);             /* 0x0A4A38 move.w #$0,-$60fe(a5) */
}

int Ea_0A4A40(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t fl = a5 - 0x6105u;      /* 0x401EFB event/ack flag byte */
    const uint32_t w  = a5 - 0x6102u;      /* 0x401EFE event counter word */
    uint8_t f;
    uint16_t v;

    /* 0x0A4A40 btst.b #4 ; 0x0A4A46 beq 0A4A74 */
    if (rd8(m, fl) & 0x10u) {
        r->d[0] = rd32(m, a5 - 0x07E4u);            /* 0x0A4A48 move.l -$7e4(a5),d0 */
        v = (uint16_t)(rd16(m, w) + 1u);            /* 0x0A4A4C move.w / 0x0A4A50 addq.w #1 */
        r->d[1] = set_word(r->d[1], v);
        push_word(m, r, v);                         /* 0x0A4A52 move.w d1,-(SP) */
        push_long(m, r, r->d[0]);                   /* 0x0A4A54 move.l d0,-(SP) */
        r->a[7] -= 2u;                              /* 0x0A4A56 move.b #0,-(SP) */
        wr8(m, r->a[7], 0u);
        push_long(m, r, 0x0A4A60u);                 /* 0x0A4A5A jsr $4D2 */
        Ea_0004D2(m, r);
        r->a[7] += 8u;                              /* 0x0A4A60 addq.l #8,SP */
        f = (uint8_t)(rd8(m, fl) & ~0x01u);         /* 0x0A4A62 bclr.b #0 */
        wr8(m, fl, f);
        f = (uint8_t)(f | 0x04u);                   /* 0x0A4A68 bset.b #2 */
        wr8(m, fl, f);
        f = (uint8_t)(f & ~0x10u);                  /* 0x0A4A6E bclr.b #4 */
        wr8(m, fl, f);
    }

    /* 0x0A4A74 btst.b #5 ; 0x0A4A7A beq 0A4AA8 */
    if (rd8(m, fl) & 0x20u) {
        r->d[0] = rd32(m, a5 + 0x00F8u);            /* 0x0A4A7C move.l $f8(a5),d0 */
        v = (uint16_t)(rd16(m, w) + 1u);            /* 0x0A4A80 move.w / 0x0A4A84 addq.w #1 */
        r->d[1] = set_word(r->d[1], v);
        push_word(m, r, v);                         /* 0x0A4A86 move.w d1,-(SP) */
        push_long(m, r, r->d[0]);                   /* 0x0A4A88 move.l d0,-(SP) */
        r->a[7] -= 2u;                              /* 0x0A4A8A move.b #1,-(SP) */
        wr8(m, r->a[7], 1u);
        push_long(m, r, 0x0A4A94u);                 /* 0x0A4A8E jsr $4D2 */
        Ea_0004D2(m, r);
        r->a[7] += 8u;                              /* 0x0A4A94 addq.l #8,SP */
        f = (uint8_t)(rd8(m, fl) & ~0x02u);         /* 0x0A4A96 bclr.b #1 */
        wr8(m, fl, f);
        f = (uint8_t)(f | 0x08u);                   /* 0x0A4A9C bset.b #3 */
        wr8(m, fl, f);
        f = (uint8_t)(f & ~0x20u);                  /* 0x0A4AA2 bclr.b #5 */
        wr8(m, fl, f);
    }

    /* 0x0A4AA8 btst.b #0 ; bne 0A4AD2 ; 0x0A4AB0 btst.b #1 ; bne 0A4AD2 */
    f = rd8(m, fl);
    if ((f & 0x01u) == 0u && (f & 0x02u) == 0u) {
        f = (uint8_t)(rd8(m, a5 - 0x7854u) | 0x08u); /* 0x0A4AB8 bset.b #3,-$7854(a5) */
        wr8(m, a5 - 0x7854u, f);

        r->d[2] = 0x0061C086u;                      /* 0x0A4ABE move.l #$61C086,d2 */
        s_0A4A1C(m, r);                             /* 0x0A4AC4 bsr.w $A4A1C */

        r->d[2] = 0x0061C0A8u;                      /* 0x0A4AC8 move.l #$61C0A8,d2 */
        s_0A4A1C(m, r);                             /* 0x0A4ACE bsr.w $A4A1C */
    }

    r->a[7] += 4u;                                  /* 0x0A4AD2 rts */
    return 0;
}
