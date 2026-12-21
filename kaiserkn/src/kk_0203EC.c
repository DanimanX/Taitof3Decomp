/* ROM 0x0203EC: animate fighter projectile/effect timer A3+0..0xE with sine offset via 0x000DCE.
 * ROM 0x020458: Ghidra's separate entry for the final rts of the sequence-end path 0x02043E-0x020458 inside this routine (covered by this translation).
 */
#include "kk_auto.h"

/* ROM 0x000DCE: 256-step sine lookup ((D0.b + 0xC0) & 0xFF) in ROM table at 0x000DF6. */
static int sKk_000DCE(const f3mem_t *m, f3regs_t *r)
{
    uint8_t idx = (uint8_t)((uint8_t)r->d[0] + 0xC0u);              /* 0x000DCE..0x000DD2 addi.b #$c0,d0 ; andi.w #$ff,d0 */
    uint16_t val = rd16(m, 0x00000DF6u + (uint32_t)idx * 2u);      /* 0x000DD6 move.w $1e(pc,d0.w*2),d0 */

    r->d[0] = set_word(r->d[0], val);
    r->a[7] += 4u;                                                 /* 0x000DDC rts */
    return 0;
}

int Kk_0203EC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint8_t timer = rd8(m, a3);                                    /* 0x0203EC tst.b (a3) */
    uint8_t phase, seq;
    uint16_t d0w, d7w, val;

    if (timer != 0u) {                                             /* 0x0203EE beq.b $203f4 */
        wr8(m, a3, (uint8_t)(timer - 1u));                         /* 0x0203F0 subq.b #$1,(a3) */
        r->a[7] += 4u;                                             /* 0x0203F2 rts */
        return 0;
    }

    phase = (uint8_t)(rd8(m, a3 + 1u) + 1u);                       /* 0x0203F4..0x0203FA moveq #0,d0 ; move.b $1(a3),d0 ; addq.b #1,d0 */
    wr8(m, a3 + 1u, phase);                                        /* 0x0203FC move.b d0,$1(a3) */
    d7w = (uint16_t)phase;                                         /* 0x020400 move.w d0,d7 */
    d0w = (uint16_t)((d7w << 4) & 0x00FFu);                        /* 0x020402..0x020404 lsl.w #$4,d0 ; andi.w #$ff,d0 */
    r->d[0] = (uint32_t)d0w;
    r->d[7] = set_word(r->d[7], d7w);

    push_long(m, r, 0x0002040Cu);                                  /* 0x020408 jsr $dce.w */
    sKk_000DCE(m, r);

    val = (uint16_t)((int16_t)r->d[0] >> 12);                      /* 0x02040C..0x02040E asr.w #$8,d0 ; asr.w #$4,d0 */
    r->d[0] = set_word(r->d[0], val);
    wr16(m, a3 + 2u, val);                                         /* 0x020410 move.w d0,$2(a3) */
    wr16(m, a3 + 4u, (uint16_t)(rd16(m, a3 + 4u) + 1u));           /* 0x020414 addq.w #$1,$4(a3) */

    if (rd16(m, a3 + 8u) != 0u) {                                  /* 0x020418..0x02041C tst.w $8(a3) ; beq.b $20424 */
        wr16(m, a3 + 8u, (uint16_t)(rd16(m, a3 + 8u) - 0x1111u));  /* 0x02041E subi.w #$1111,$8(a3) */
    }

    d7w >>= 2;                                                     /* 0x020424 lsr.w #$2,d7 */
    r->d[7] = set_word(r->d[7], d7w);
    r->a[1] = rd32(m, a3 + 0x0Au);                                 /* 0x020426 movea.l $a(a3),a1 */
    seq = rd8(m, r->a[1] + (uint32_t)d7w);                         /* 0x02042A move.b (a1,d7.w),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint32_t)seq;
    if ((int8_t)seq >= 0) {                                        /* 0x02042E bmi.b $2043e */
        d0w = (uint16_t)((uint16_t)seq + 0x1237u);                 /* 0x020430..0x020434 andi.w #$ff,d0 ; addi.w #$1237,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a3 + 0x0Eu, d0w);                                  /* 0x020438 move.w d0,$e(a3) */
        r->a[7] += 4u;                                             /* 0x02043C rts */
        return 0;
    }

    wr16(m, a3, 0u);                                               /* 0x02043E clr.w (a3) */
    wr16(m, a3 + 2u, 0u);                                          /* 0x020440 clr.w $2(a3) */
    wr16(m, a3 + 4u, (uint16_t)(0x0060u + rd16(m, a2 + 8u)));      /* 0x020444..0x02044E move.w #$60,$4(a3) ; move.w $8(a2),d0 ; add.w d0,$4(a3) */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 8u));
    wr16(m, a3 + 8u, 0xFFFFu);                                     /* 0x020452 move.w #$ffff,$8(a3) */
    r->a[7] += 4u;                                                 /* 0x020458 rts */
    return 0;
}
