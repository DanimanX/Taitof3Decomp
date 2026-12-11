/* ROM 0x0A83BE: attract-sequence damped sprite slide task; slides 0xC667C vertically using 0x40F05E velocity via 0x02EA7C and yields per frame via 0x0014F2. */
#include "gl_auto.h"

int Gl_0A83BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d4, v;

    r->d[0] = set_word(r->d[0], 0x0080u);                   /* 0x0A83BE move.w #$80, d0 */
    r->d[1] = set_word(r->d[1], 0x008Cu);                   /* 0x0A83C2 move.w #$8c, d1 */
    r->d[2] = set_word(r->d[2], 0x0128u);                   /* 0x0A83C6 move.w #$128, d2 */
    wr32(m, 0x0040F05Eu, 0xFFF80000u);                      /* 0x0A83CA move.l #$fff80000, $40f05e.l */
    r->d[3] = set_word(r->d[3], 0x0126u);                   /* 0x0A83D4 move.w #$126, d3 */

    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0xFFFBu)); /* 0x0A83D8 addi.w #$fffb, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + rd16(m, 0x0040F05Eu))); /* 0x0A83DC add.w $40f05e.l, d1 */
    v = rd32(m, 0x0040F05Eu);                               /* 0x0A83E2 move.l $40f05e.l, d4 */
    d4 = (uint32_t)((int32_t)v >> 5);                       /* 0x0A83E8 asr.l #$5, d4 */
    r->d[4] = d4;
    wr32(m, 0x0040F05Eu, v - d4);                           /* 0x0A83EA sub.l d4, $40f05e.l */

    r->a[7] -= 24u;                                         /* 0x0A83F0 movem.l d0-d5, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);

    r->a[0] = 0x000C667Cu;                                  /* 0x0A83F4 lea.l $c667c.l, a0 */
    push_long(m, r, 0x000A8400u);                           /* 0x0A83FA jsr $2ea7c.l */
    if (Gl_02EA7C(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, r->a[7] + 0u);                        /* 0x0A8400 movem.l (a7)+, d0-d5 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;

    push_word(m, r, 1u);                                    /* 0x0A8404 move.w #$1, -(a7) */
    push_long(m, r, 0x000A840Eu);                           /* 0x0A8408 jsr $14f2.l */
    if (Gl_0014F2(m, r) < 0)
        return -1;
    if (r->pc != 0x000A840Eu)                               /* yielded to scheduler */
        return 0;

    /* 0x0A840E..0x0A841E (no capture reaches it yet, not counted) */
    return -1;
}
