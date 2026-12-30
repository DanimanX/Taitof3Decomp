/* ROM 0x04A926: iterate null-terminated {long, word, word} entries at A0 and call Pb_002E7E for each. */
#include "pb_auto.h"

int Pb_04A926(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 16u;

    r->a[7] = save_sp;                              /* 0x04A926 movem.l d0-d2/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);

    for (;;) {
        uint32_t d0 = rd32(m, r->a[0]);             /* 0x04A92A move.l (a0)+, d0 */
        r->a[0] += 4u;
        r->d[0] = d0;
        if (d0 == 0u) {                             /* 0x04A92C beq.b $4a948 */
            break;
        }
        r->d[1] = rd16(m, r->a[0]);                 /* 0x04A92E,0x04A932 moveq #0,d1 ; move.w (a0)+,d1 */
        r->a[0] += 2u;
        r->d[2] = rd16(m, r->a[0]);                 /* 0x04A930,0x04A934 moveq #0,d2 ; move.w (a0)+,d2 */
        r->a[0] += 2u;

        push_word(m, r, (uint16_t)r->d[2]);         /* 0x04A936 move.w d2, -(a7) */
        push_word(m, r, (uint16_t)r->d[1]);         /* 0x04A938 move.w d1, -(a7) */
        push_long(m, r, r->d[0]);                   /* 0x04A93A move.l d0, -(a7) */
        push_long(m, r, 0x0004A942u);               /* 0x04A93C jsr $2e7e.l */
        if (Pb_002E7E(m, r) < 0) {
            return -1;
        }
        r->a[7] += 8u;                              /* 0x04A942 lea.l $8(a7), a7 */
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04A948 movem.l (a7)+, d0-d2/a0 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[7] = sp + 4u;                              /* 0x04A94C rts */
    return 0;
}
