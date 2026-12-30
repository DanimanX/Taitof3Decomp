/* ROM 0x08CD7C: draw player-specific sprite/HUD element using table 0x0B9FDA via 0x08CDC4. */
#include "pb_auto.h"

int Pb_08CD7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d4_saved = r->d[4];
    uint32_t a0_saved = r->a[0];
    int rc;

    r->a[7] -= 8u;                                 /* 0x08CD7C movem.l d4/a0, -(a7) */
    wr32(m, r->a[7] + 0u, d4_saved);
    wr32(m, r->a[7] + 4u, a0_saved);

    r->d[4] = 0u;                                  /* 0x08CD80 moveq #$0, d4 */
    if ((uint16_t)r->d[1] == 1u &&                 /* 0x08CD82..0x08CD86 cmpi.w #$1, d1 ; bne */
        rd8(m, 0x0041F85Eu) != 1u) {               /* 0x08CD88..0x08CD90 cmpi.b #$1, $41f85e.l ; beq */
        /* 0x08CD92 (no capture reaches it yet, not counted) */
        r->d[4] = set_word(r->d[4], 0x4000u);      /* 0x08CD92 move.w #$4000, d4 */
    }

    r->d[3] = set_word(r->d[3], 3u);               /* 0x08CD96 move.w #$3, d3 */
    r->a[0] = 0x000B9FDAu;                         /* 0x08CD9A lea.l $b9fda.l, a0 */
    push_long(m, r, 0x0008CDA4u);                  /* 0x08CDA0 bsr.w $8cdc4 */
    if ((rc = Pb_08CDC4(m, r)) < 0) return rc;

    r->d[4] = rd32(m, r->a[7] + 0u);               /* 0x08CDA4 movem.l (a7)+, d4/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    r->a[7] += 4u;                                 /* 0x08CDA8 rts */
    return 0;
}
