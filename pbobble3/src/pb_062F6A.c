/* ROM 0x062F6A: append a length-prefixed packet at (A0) to the 0xC00000 sound DPRAM ring buffer (cursor at 0xC00480). */
#include "pb_auto.h"

/* ROM 0x0631DC: copy length-prefixed packet (A0) into the 0x400-byte ring buffer at A1 indexed by D1.w. */
static int pb_0631DC_sub(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d1 = r->d[1];
    uint32_t d0 = rd8(m, a0++);                     /* 0x0631DC..0x0631DE moveq #$0,d0 ; move.b (a0)+,d0 */

    for (;;) {                                      /* 0x0631E0 bra.b $631ec */
        uint16_t cnt = (uint16_t)(d0 - 1u);         /* 0x0631EC dbra d0,$631e2 */
        d0 = set_word(d0, cnt);
        if (cnt == 0xFFFFu) {
            break;
        }
        wr8(m, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1, rd8(m, a0++)); /* 0x0631E2 move.b (a0)+,(a1,d1.w) */
        d1 = set_word(d1, (uint16_t)((uint16_t)(d1 + 1u) & 0x03FFu)); /* 0x0631E6..0x0631E8 addq.w #$1,d1 ; andi.w #$3ff,d1 */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x0631F0 rts */
    return 0;
}

int Pb_062F6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 20u;
    uint32_t a1;
    uint16_t d1w;

    r->a[7] = save_sp;                              /* 0x062F6A movem.l d0-d1/a0-a2,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    wr32(m, save_sp + 16u, r->a[2]);

    a1 = 0x00C00000u;                               /* 0x062F6E lea.l $c00000,a1 */
    d1w = (uint16_t)(rd16(m, a1 + 0x0480u) >> 1);   /* 0x062F74..0x062F78 move.w $480(a1),d1 ; lsr.w #$1,d1 */
    r->a[1] = a1;
    r->d[1] = set_word(r->d[1], d1w);

    push_long(m, r, 0x00062F7Eu);                   /* 0x062F7A bsr.w $631dc */
    if (pb_0631DC_sub(m, r) < 0) {
        return -1;
    }

    d1w = (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1]); /* 0x062F7E add.w d1,d1 */
    wr16(m, a1 + 0x0480u, d1w);                     /* 0x062F80 move.w d1,$480(a1) */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x062F84 movem.l (a7)+,d0-d1/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[7] = sp + 4u;                              /* 0x062F88 rts */
    return 0;
}
