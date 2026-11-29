/* ROM 0x15AD9A: read the word at A4+0x5A, subtract 0x141 and use it as the
 * index into the 12-entry word table at 0x15ADAE; the table word goes to D1
 * and the routine jumps to 0x15ADAE + D1, i.e. the shared tail at 0x15ADC6
 * which pushes D0 and the long at A4+0xD4 and lets 0x0BF810 run the matching
 * per-index handler:
 *
 *   15AD9A  move.w $5a(a4),d0
 *   15AD9E  subi.w #$141,d0
 *   15ADA2  move.w (0x0A,PC,D0.W*2),d1   ; brief ext 0x020A: base 0x15ADAE
 *   15ADA6  nop ; nop
 *   15ADAA  jmp (0x02,PC,D1.W)           ; brief ext 0x1002: base 0x15ADAE
 *
 *   table 0x15ADAE: 12 entries, every one 0x0018  -> 0x15ADAE+0x18 = 0x15ADC6
 *
 *   15ADC6  move.w d0,-(sp)
 *   15ADC8  move.l $d4(a4),-(sp)
 *   15ADCC  jsr $0BF810
 *   15ADD2  addq.w #$6,sp
 *   15ADD4  rts                          <- this rts returns to our caller
 *
 * Only D0 (low word), D1 (low word) and the stack change; 0x0BF810 saves and
 * restores D0/A0 around its dispatch, so every other register survives. */
#include "ea_auto.h"

int Ea_15AD9A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d0w, d1w;
    uint32_t target;

    /* 0x15AD9A move.w $5a(a4),d0 ; 0x15AD9E subi.w #$141,d0 */
    d0w = (uint16_t)(rd16(m, a4 + 0x005Au) - 0x0141u);
    r->d[0] = set_word(r->d[0], d0w);

    /* 0x15ADA2 move.w (0x0A,PC,D0.W*2),d1 ; base = ext word 0x15ADA4+0x0A */
    d1w = rd16(m, 0x0015ADAEu + (uint32_t)((int32_t)(int16_t)d0w * 2));
    r->d[1] = set_word(r->d[1], d1w);

    /* 0x15ADA6 nop ; 0x15ADA8 nop ; 0x15ADAA jmp (0x02,PC,D1.W) */
    target = 0x0015ADAEu + (uint32_t)(int32_t)(int16_t)d1w;
    if (target != 0x0015ADC6u)
        return -1;                 /* a jump target this draft does not carry */

    /* 0x15ADC6 move.w d0,-(sp) */
    push_word(m, r, d0w);
    /* 0x15ADC8 move.l $d4(a4),-(sp) */
    push_long(m, r, rd32(m, a4 + 0x00D4u));
    /* 0x15ADCC jsr $0BF810 (return address 0x15ADD2) */
    push_long(m, r, 0x0015ADD2u);
    Ea_0BF810(m, r);

    r->a[7] += 6u;                 /* 0x15ADD2 addq.w #$6,sp */
    r->a[7] += 4u;                 /* 0x15ADD4 rts pops the caller's PC */
    return 0;
}
