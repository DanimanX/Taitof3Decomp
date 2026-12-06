/* ROM 0x00E3BC: chunk entry of 0x00E29A (entered right after the caller's
 * `move.w D7,-(a7)` at 0x00E3BA; A5 = 0x408000, A6 = the countdown HUD
 * object, A7 = E with the pushed D7 word at (E)): spawn the one-shot HUD
 * prompt via 0x0AA238, mark the player slot's state byte, then run the
 * active-player countdown tick 0x00E3DE..0x00E4C8:
 *   00E3BC  jsr $0AA238 / 00E3C2 adda.w #2,a7
 *   00E3C6  move.b #1,$185(a5,d7.w*2)
 *   00E3CE  bra $E3DE
 *   00E3D0  inline data (word table for 0x00E29A)
 *   00E3DE  countdown tick: decrement +0x38, refresh the sprite through
 *           0x00E824 / 0x00E4CA / 0x00E596 / 0x00E648, set the digit via
 *           0x00E60A, 00E4C8 rts.
 * SP bookkeeping: entry SP = E; 0x0AA238's jsr/rts pair is balanced and its
 * word argument is read at (SP-4)+4 = E; adda.w #2 -> E+2; the tick keeps SP
 * balanced and its rts at 0x00E4C8 pops the caller's return address from
 * (E+2) -> the routine ends with A7 = E+6. */
#include "bb_auto.h"

#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

/* ROM 0x0AA238: spawn one-shot player HUD prompt object via 0x0AFC24 if
 * flag bit (4 + (player & 1)) of A5+0x6A61 is clear. */
static int h_0AA238(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2];
    uint16_t d0;
    uint8_t bit;

    /* 0x0AA238 movem.l d0-d2,-(a7): 3 longs, d0 at the lowest address */
    r->a[7] = sp - 12u;
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);
    wr32(m, r->a[7] + 8u, sv_d2);
    d0 = (uint16_t)(rd16(m, sp + 4u) & 1u);            /* 0x0AA240 move.w $10(a7),d0 */
    bit = (d0 == 0u) ? 4u : 5u;                        /* 0x0AA23C, 0x0AA248-0x0AA24A */

    if ((rd8(m, a5 + 0x6A61u) & (1u << bit)) == 0u) {  /* 0x0AA24E btst */
        uint16_t x = rd16(m, 0x000AA278u + SX(d0) * 2u); /* 0x0AA254 */
        r->d[0] = (sv_d0 & 0xFFFF0000u) | x;
        r->d[1] = (sv_d1 & 0xFFFF0000u) | bit;
        r->a[7] = sp - 12u;
        push_word(m, r, 0x011Bu);                      /* 0x0AA25A */
        push_word(m, r, x);                            /* 0x0AA25E */
        push_word(m, r, 0x00A0u);                      /* 0x0AA260 */
        push_long(m, r, 0x000AA26Au);                  /* 0x0AA264 jsr 0x0AFC24 */
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                 /* 0x0AA26A */
        wr8(m, a5 + 0x6A61u, (uint8_t)(rd8(m, a5 + 0x6A61u) | (1u << bit))); /* 0x0AA26E */
    }
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->a[7] = sp + 4u;                                 /* 0x0AA276 rts */
    return 0;
}

/* ROM 0x00E3DE: active player countdown state tick. */
static int h_00E3DE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0;
    uint16_t d7 = (uint16_t)r->d[7], t;

    r->d[1] = 0u;                                      /* 0x00E3DE moveq #0,d1 */
    t = (uint16_t)(rd16(m, a6 + 0x38u) - 1u);
    wr16(m, a6 + 0x38u, t);                            /* 0x00E3E0 subq.w #1,$38(a6) */
    if (t & 0x8000u) {                                 /* 0x00E3E4 bmi.w 0x00E484 */
        /* 0x00E484 (no capture reaches it yet, not counted) */
        return -1;
    }
    a0 = rd32(m, 0x0000E6D2u + SX(d7) * 4u);           /* 0x00E3E8 */
    r->a[0] = a0;
    if (rd8(m, a0 + 2u) & 0x10u) {                     /* 0x00E3EE btst #4,$2(a0) */
        /* 0x00E3F6: round the counter down to a whole 0x3C and step it */
        uint32_t d1 = rd16(m, a6 + 0x38u);
        uint16_t q = (uint16_t)(d1 / 0x3Cu);
        d1 = (uint32_t)((int16_t)q * 0x3C);
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 - 1u);
        r->d[1] = d1;
        wr16(m, a6 + 0x38u, (uint16_t)d1);
    }
    if (rd8(m, a0 + 2u) & 0x80u) {                     /* 0x00E408 btst #7,$2(a0) */
        /* 0x00E412 (no capture reaches it yet, not counted) */
        return -1;
    }
    push_long(m, r, 0x0000E4B8u);                      /* 0x00E4B4 bsr.w 0x00E824 */
    if (Bb_00E824(m, r) < 0) return -1;
    push_long(m, r, 0x0000E4BCu);                      /* 0x00E4B8 bsr.w 0x00E4CA */
    if (Bb_00E4CA(m, r) < 0) return -1;
    push_long(m, r, 0x0000E4C0u);                      /* 0x00E4BC bsr.w 0x00E596 */
    if (Bb_00E596(m, r) < 0) return -1;
    push_long(m, r, 0x0000E4C4u);                      /* 0x00E4C0 bsr.w 0x00E648 */
    if (Bb_00E648(m, r) < 0) return -1;
    push_long(m, r, 0x0000E4C8u);                      /* 0x00E4C4 bsr.w 0x00E60A */
    if (Bb_00E60A(m, r) < 0) return -1;
    r->a[7] += 4u;                                     /* 0x00E4C8 rts */
    return 0;
}

int Bb_00E3BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d7 = (uint16_t)r->d[7];

    push_long(m, r, 0x0000E3C2u);                      /* 0x00E3BC jsr 0x0AA238 */
    if (h_0AA238(m, r) < 0) return -1;
    r->a[7] += 2u;                                     /* 0x00E3C2 adda.w #$2,a7 */

    wr8(m, a5 + 0x0185u + SX(d7) * 2u, 1u);            /* 0x00E3C6 move.b #1,$185(a5,d7.w*2) */

    return h_00E3DE(m, r);                             /* 0x00E3CE bra.b 0x00E3DE */
}
