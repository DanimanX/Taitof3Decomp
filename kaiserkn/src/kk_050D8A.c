/* ROM 0x050D8A: format fighter A2/A3 position deltas and status words as hex tilemap text via Kk_002370. */
#include "kk_auto.h"

static int s_hex16(const f3mem_t *m, f3regs_t *r, uint16_t val, uint32_t ret_pc)
{
    r->d[0] = set_word(r->d[0], val);
    push_long(m, r, ret_pc);
    return Kk_002370(m, r);
}

int Kk_050D8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp_entry = r->a[7];
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t sp;
    int16_t dx, dy;

    sp = sp_entry - 40u;                                           /* 0x050D8A movem.l d0-d7/a0-a1,-(a7) */
    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[0]);
    wr32(m, sp + 4u, r->d[1]);
    wr32(m, sp + 8u, r->d[2]);
    wr32(m, sp + 12u, r->d[3]);
    wr32(m, sp + 16u, r->d[4]);
    wr32(m, sp + 20u, r->d[5]);
    wr32(m, sp + 24u, r->d[6]);
    wr32(m, sp + 28u, r->d[7]);
    wr32(m, sp + 32u, r->a[0]);
    wr32(m, sp + 36u, r->a[1]);

    r->d[6] = set_word(r->d[6], 0x8500u);                          /* 0x050D8E move.w #$8500,d6 */
    r->a[0] = 0x0061CC30u;                                         /* 0x050D92 lea.l $61cc30.l,a0 */

    dx = (int16_t)(rd16(m, a2 + 4u) - rd16(m, a3 + 4u));           /* 0x050D98..0x050D9C move.w $4(a2),d0 ; sub.w $4(a3),d0 */
    if (dx < 0) {                                                  /* 0x050DA0 bpl.b $50da4 */
        dx = (int16_t)(-dx);                                       /* 0x050DA2 neg.w d0 */
    }
    if (s_hex16(m, r, (uint16_t)dx, 0x00050DA8u) < 0) {            /* 0x050DA4 jsr $2370.w */
        return -1;
    }

    r->d[6] = (r->d[6] & 0xFFFFFF00u) | 0x3Au;                     /* 0x050DA8 move.b #$3a,d6 */
    r->a[0] -= 2u;                                                 /* 0x050DAC move.w d6,-(a0) */
    wr16(m, r->a[0], (uint16_t)r->d[6]);

    dy = (int16_t)(rd16(m, a2 + 8u) - rd16(m, a3 + 8u));           /* 0x050DAE..0x050DB2 move.w $8(a2),d0 ; sub.w $8(a3),d0 */
    if (dy < 0) {                                                  /* 0x050DB6 bpl.b $50dba */
        dy = (int16_t)(-dy);                                       /* 0x050DB8 neg.w d0 */
    }
    if (s_hex16(m, r, (uint16_t)dy, 0x00050DBEu) < 0) {            /* 0x050DBA jsr $2370.w */
        return -1;
    }

    r->a[0] = 0x0061CBC8u;                                         /* 0x050DBE lea.l $61cbc8.l,a0 */
    if (s_hex16(m, r, rd16(m, a2 + 0u), 0x00050DCCu) < 0 ||        /* 0x050DC4..0x050DC8 move.w (a2),d0 ; jsr $2370.w */
        s_hex16(m, r, rd16(m, a2 + 2u), 0x00050DD4u) < 0) {        /* 0x050DCC..0x050DD0 move.w $2(a2),d0 ; jsr $2370.w */
        return -1;
    }

    r->a[0] = 0x0061CBA0u;                                         /* 0x050DD4 lea.l $61cba0.l,a0 */
    if (s_hex16(m, r, rd16(m, a3 + 0u), 0x00050DE2u) < 0 ||        /* 0x050DDA..0x050DDE move.w (a3),d0 ; jsr $2370.w */
        s_hex16(m, r, rd16(m, a3 + 2u), 0x00050DEAu) < 0) {        /* 0x050DE2..0x050DE6 move.w $2(a3),d0 ; jsr $2370.w */
        return -1;
    }

    r->d[0] = rd32(m, sp + 0u);                                    /* 0x050DEA movem.l (a7)+,d0-d7/a0-a1 */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->d[5] = rd32(m, sp + 20u);
    r->d[6] = rd32(m, sp + 24u);
    r->d[7] = rd32(m, sp + 28u);
    r->a[0] = rd32(m, sp + 32u);
    r->a[1] = rd32(m, sp + 36u);
    r->a[7] = sp_entry + 4u;                                       /* 0x050DEE rts */
    return 0;
}
