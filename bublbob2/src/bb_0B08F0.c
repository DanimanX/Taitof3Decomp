/* ROM 0x0B08F0: player-select handler 1: count down A5+0x6D04 and, when it
 * underflows (the value was 0), rotate the selected player and reload the
 * countdown from A5+0x6D06. */
#include "bb_auto.h"

static uint8_t player_state(const f3mem_t *m, uint32_t base, uint8_t player)
{
    return rd8(m, base - 0x3280u + player);     /* cmpi.b #2,$cd80(a5,dN.w) */
}

/* ROM 0x0B0926: rotate the player selection: save the previous target, toggle
 * A5+0x6D09 and keep the toggled player only when it is active (state 2),
 * else fall back to the other one; 0xFFFFFFFF in A5+0x6CFC when neither is.
 * Quirk (checked with F3_LOG on the capture): 0x0B0938 is
 * bfextu $6d09(a5){8:8},d0 - the bit field starts at bit 8, i.e. one byte
 * AFTER 0x6D09, so D0 gets A5+0x6D0A (the OLD index written at 0x0B0926),
 * not the freshly toggled one. The first state test is therefore made with
 * the old index (as in the host copy in bb_0B08D0.c). */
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
            r->d[0] = d0;                       /* (d0 keeps the bfextu zero high word) */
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

int Bb_0B08F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5], timer = base + 0x6D04u;
    uint16_t count = rd16(m, timer);

    wr16(m, timer, (uint16_t)(count - 1u));     /* 0x0B08F0 subq.w #1,$6d04(a5) */
    if (count == 0u) {                          /* 0x0B08F4 bcc.s -> 0x0B0900 (no borrow) */
        push_long(m, r, 0x000B08FAu);           /* 0x0B08F6 bsr.w 0x0B0926 */
        rotate_player(m, r);
        wr16(m, timer, rd16(m, base + 0x6D06u)); /* 0x0B08FA move.w $6d06(a5),$6d04(a5) */
    }
    r->a[7] += 4u;                              /* 0x0B0900 rts */
    return 0;
}
