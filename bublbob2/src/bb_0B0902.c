/* ROM 0x0B0902: player-select handler 3: clear the reselection request
 * (A5+0x6D08 bit 3) and rotate the selected player immediately.
 *
 * Fixed (stack check): the bsr at 0x0B0908 pushes 0x0B090C (the rts after the
 * 4-byte bsr.w), not 0x0B090A. */
#include "bb_auto.h"

static uint8_t player_state(const f3mem_t *m, uint32_t base, uint8_t player)
{
    return rd8(m, base - 0x3280u + player);     /* cmpi.b #2,$cd80(a5,dN.w) */
}

/* ROM 0x0B0926: rotate the player selection (see bb_0B08F0.c: 0x0B0938
 * bfextu $6d09(a5){8:8},d0 starts at bit 8, so D0 gets the byte at 0x6D0A,
 * i.e. the OLD index). */
static void rotate_player(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5];
    uint8_t player = rd8(m, base + 0x6D09u);
    uint16_t d0;

    wr8(m, base + 0x6D0Au, player);             /* 0x0B0926 move.b $6d09(a5),$6d0a(a5) */
    wr32(m, base + 0x6D00u, rd32(m, base + 0x6CFCu)); /* 0x0B092C move.l $6cfc(a5),$6d00(a5) */
    wr8(m, base + 0x6D09u, (uint8_t)(player ^ 1u)); /* 0x0B0932 eori.b #1,$6d09(a5) */
    d0 = (uint16_t)rd8(m, base + 0x6D0Au);      /* 0x0B0938 bfextu $6d09(a5){8:8},d0 (bit 8 = byte +1) */
    if (player_state(m, base, (uint8_t)d0) != 2u) { /* 0x0B093E cmpi.b #2 ; 0x0B0946 beq.s */
        d0 = (uint16_t)(d0 ^ 1u);               /* 0x0B0948 eori.w #1,d0 */
        if (player_state(m, base, (uint8_t)d0) != 2u) { /* 0x0B094C cmpi.b ; 0x0B0954 bne.s */
            r->d[0] = d0;
            wr32(m, base + 0x6CFCu, 0xFFFFFFFFu); /* 0x0B0964 move.l #$ffffffff,$6cfc(a5) */
            r->a[7] += 4u;                      /* 0x0B096C rts */
            return;
        }
        wr8(m, base + 0x6D09u, (uint8_t)d0);    /* 0x0B0956 move.b d0,$6d09(a5) */
    }
    r->d[0] = d0;                               /* 0x0B095A move.l $ff40(a16,d0.w*4),$6cfc(a5) */
    wr32(m, base + 0x6CFCu, rd32(m, 0x000B089Cu + 4u * (uint32_t)d0));
    r->a[7] += 4u;                              /* 0x0B0962 rts */
}

int Bb_0B0902(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5];

    wr8(m, base + 0x6D08u, (uint8_t)(rd8(m, base + 0x6D08u) & 0xF7u)); /* 0x0B0902 bclr #3,$6d08(a5) */
    push_long(m, r, 0x000B090Cu);               /* 0x0B0908 bsr.w 0x0B0926 */
    rotate_player(m, r);
    r->a[7] += 4u;                              /* 0x0B090C rts */
    return 0;
}
