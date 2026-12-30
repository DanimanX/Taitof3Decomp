/* ROM 0x000EDA: compute 16-bit negated sum (checksum) over big-endian word array at SP+4 of byte length SP+8. */
#include "pb_auto.h"

int Pb_000EDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    uint32_t d3 = 0u;
    int32_t d2 = 0;
    uint32_t d0 = 0u;
    uint32_t d1;
    uint32_t base;

    r->a[7] = save_sp;                              /* 0x000EDA..0x000EDC move.l d3, -(a7) ; move.l d2, -(a7) */
    wr32(m, save_sp + 4u, r->d[3]);
    wr32(m, save_sp + 0u, r->d[2]);

    base = rd32(m, save_sp + 0x0Cu);
    for (;;) {
        int32_t len = (int32_t)rd32(m, save_sp + 0x10u); /* 0x000EF0 move.l $10(a7), d0 */
        int32_t nwords;

        if (len < 0) {                              /* 0x000EF4..0x000EF8 bpl.b $ef8 ; addq.l #$1, d0 ; asr.l #$1, d0 */
            len += 1;
            nwords = (int32_t)~((~(uint32_t)len) >> 1);
        } else {
            nwords = (int32_t)((uint32_t)len >> 1);
        }
        d0 = (uint32_t)nwords;
        if (d2 >= nwords) {                         /* 0x000EFA..0x000EFC cmp.l d0, d2 ; blt.b $ee4 */
            break;
        }
        d0 = (uint32_t)rd16(m, base + (uint32_t)(d2 * 2)); /* 0x000EE4..0x000EE6 moveq #0, d0 ; move.w ([$c,a7],d2.l*2), d0 */
        d3 += d0;                                   /* 0x000EEC add.l d0, d3 */
        d2 += 1;                                    /* 0x000EEE addq.l #$1, d2 */
    }

    d1 = (uint32_t)(-(int32_t)d3);                  /* 0x000EFE..0x000F00 move.l d3, d1 ; neg.l d1 */
    d0 = d1 & 0xFFFFu;                              /* 0x000F02..0x000F04 moveq #$0, d0 ; move.w d1, d0 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = rd32(m, save_sp + 0u);                /* 0x000F06 move.l (a7)+, d2 */
    r->d[3] = rd32(m, save_sp + 4u);                /* 0x000F08 move.l (a7)+, d3 */
    r->a[7] = sp + 4u;                              /* 0x000F0A rts */
    return 0;
}
