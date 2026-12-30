/* ROM 0x08AC0C: enqueue a NUL-terminated table of palette-fade entries at A0 via Pb_00304C with speed/shift D0.w. */
#include "pb_auto.h"

int Pb_08AC0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;

    r->a[7] = save_sp;                              /* 0x08AC0C movem.l d0-d4/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->a[0]);

    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]); /* 0x08AC10 move.w d0, d4 */

    for (;;) {
        uint32_t d3 = rd32(m, r->a[0]);             /* 0x08AC12 move.l (a0)+, d3 */
        r->a[0] += 4u;
        r->d[3] = d3;
        if (d3 == 0u) {                             /* 0x08AC14 beq.b $8ac32 */
            break;
        }
        uint16_t d1 = rd16(m, r->a[0]);             /* 0x08AC16..0x08AC1A moveq #0, d1 ; move.w (a0)+, d1 */
        r->a[0] += 2u;
        r->d[1] = d1;
        uint16_t d2 = rd16(m, r->a[0]);             /* 0x08AC18..0x08AC1C moveq #0, d2 ; move.w (a0)+, d2 */
        r->a[0] += 2u;
        r->d[2] = d2;

        push_word(m, r, d2);                        /* 0x08AC1E move.w d2, -(a7) */
        push_word(m, r, (uint16_t)r->d[4]);         /* 0x08AC20 move.w d4, -(a7) */
        push_word(m, r, d1);                        /* 0x08AC22 move.w d1, -(a7) */
        push_long(m, r, d3);                        /* 0x08AC24 move.l d3, -(a7) */
        push_long(m, r, 0x0008AC2Cu);               /* 0x08AC26 jsr $304c.l */
        if (Pb_00304C(m, r) != 0) {
            return -1;
        }
        r->a[7] += 10u;                             /* 0x08AC2C lea.l $a(a7), a7 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08AC32 movem.l (a7)+, d0-d4/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->a[0] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x08AC36 rts */
    return 0;
}
