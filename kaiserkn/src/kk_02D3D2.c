/* ROM 0x02D3D2: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02D3D2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002D3F0u: goto L_02D3F0;
    case 0x0002D40Eu: goto L_02D40E;
    default: goto L_02D3D2;
    }

L_02D3D2:
    push_long(m, r, 0x0002D3D8u);                                        /* 0x02D3D2 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0002D48Au);           /* 0x02D3D8 beq.w $2d48a */
    push_long(m, r, 0x0002D3E0u);                                        /* 0x02D3DC jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x02D3E0 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_02D3F4;                        /* 0x02D3E4 beq.b $2d3f4 */
    r->d[0] = set_word(r->d[0], 0x33u);                                /* 0x02D3E6 move.w #$33, d0 */
    push_long(m, r, 0x0002D3F0u);                                        /* 0x02D3EA jsr $2a96a.l */
    return leave(r, 0x0002A96Au);
L_02D3F0:
    return leave(r, 0x0002C068u);                                        /* 0x02D3F0 bra.w $2c068 */
L_02D3F4:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x0002C068u);     /* 0x02D3F4 btst.b #$1d, d6; 0x02D3F8 beq.w $2c068 */
    push_long(m, r, 0x0002D402u);                                        /* 0x02D3FC jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0xCu);                                    /* 0x02D402 move.w #$c, $58(a2) */
    push_long(m, r, 0x0002D40Eu);                                        /* 0x02D408 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02D40E:
    goto L_02D3F4;                                                     /* 0x02D40E bra.b $2d3f4 */
}
