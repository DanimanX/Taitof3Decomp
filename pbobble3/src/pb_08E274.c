/* ROM 0x08E274: update secret-code input sequence state at A5+0x2FCE and toggle flag at 0x40AFD0 on match. */
#include "pb_auto.h"

int Pb_08E274(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;
    uint32_t a0 = 0x0008E2B4u;                      /* 0x08E278 lea.l $8e2b4(pc), a0 */
    uint32_t a1 = a5 + 0x2FCEu;                     /* 0x08E27C lea.l $2fce(a5), a1 */
    uint16_t d2 = 0u;                               /* 0x08E280 moveq #$0, d2 */

    r->a[7] = save_sp;                              /* 0x08E274 movem.l d0-d2/a0-a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);
    wr32(m, save_sp + 24u, r->a[3]);
    wr32(m, save_sp + 28u, r->a[4]);

    do {                                            /* 0x08E282..0x08E2AC */
        uint32_t a2 = rd32(m, a0);                  /* 0x08E282 movea.l (a0)+, a2 */
        uint16_t d0 = rd16(m, a1);                  /* 0x08E284 move.w (a1), d0 */
        uint32_t a3 = rd32(m, a2);                  /* 0x08E286 movea.l (a2)+, a3 */
        uint32_t a4 = rd32(m, a2 + 4u);             /* 0x08E288 movea.l (a2)+, a4 */
        uint8_t d1b = rd8(m, a4);                   /* 0x08E28A move.b (a4), d1 */

        a0 += 4u;
        a2 += 8u;
        if (d1b != 0u) {                            /* 0x08E28C beq.b $8e2a4 */
            if (d1b != rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d0)) { /* 0x08E28E..0x08E292 */
                d0 = 0u;                            /* 0x08E2A2 moveq #$0, d0 */
            } else {
                d0 = (uint16_t)(d0 + 1u);           /* 0x08E294 addq.w #$1, d0 */
                if (rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d0) == 0u) { /* 0x08E296..0x08E29A */
                    wr8(m, a3, (rd8(m, a3) == 0u) ? 0xFFu : 0x00u); /* 0x08E29C..0x08E2A0 */
                    d0 = 0u;                        /* 0x08E2A2 moveq #$0, d0 */
                }
            }
        }
        wr16(m, a1, d0);                            /* 0x08E2A4 move.w d0, (a1)+ */
        a1 += 2u;
        d2 = (uint16_t)(d2 + 1u);                   /* 0x08E2A6 addq.w #$1, d2 */
    } while ((int16_t)d2 < 1);                      /* 0x08E2A8..0x08E2AC cmpi.w #$1, d2 ; blt.b $8e282 */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08E2AE movem.l (a7)+, d0-d2/a0-a4 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[3] = rd32(m, save_sp + 24u);
    r->a[4] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x08E2B2 rts */
    return 0;
}
