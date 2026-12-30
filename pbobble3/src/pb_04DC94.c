/* ROM 0x04DC94: poll secret-code descriptor table at 0x04DCD4 using state word A5+0x2F58 and toggle flag on completion. */
#include "pb_auto.h"

int Pb_04DC94(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 32u;                    /* 0x04DC94 movem.l d0-d2/a0-a4, -(a7) */
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x0004DCD4u;                      /* 0x04DC98 lea.l $4dcd4(pc), a0 */
    uint32_t a1 = a5 + 0x2F58u;                     /* 0x04DC9C lea.l $2f58(a5), a1 */
    uint16_t d2w = 0u;                              /* 0x04DCA0 moveq #$0, d2 */

    r->a[7] = save_sp;
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->a[0]);
    wr32(m, save_sp + 16u, r->a[1]);
    wr32(m, save_sp + 20u, r->a[2]);
    wr32(m, save_sp + 24u, r->a[3]);
    wr32(m, save_sp + 28u, r->a[4]);

    do {
        uint32_t a2 = rd32(m, a0);                  /* 0x04DCA2 movea.l (a0)+, a2 */
        uint16_t d0w = rd16(m, a1);                 /* 0x04DCA4 move.w (a1), d0 */
        uint32_t a3 = rd32(m, a2);                  /* 0x04DCA6 movea.l (a2)+, a3 */
        uint32_t a4 = rd32(m, a2 + 4u);             /* 0x04DCA8 movea.l (a2)+, a4 */
        uint8_t d1b;
        a0 += 4u;
        a2 += 8u;

        d1b = rd8(m, a4);                           /* 0x04DCAA move.b (a4), d1 */
        if (d1b != 0u) {                            /* 0x04DCAC beq.b $4dcc4 */
            /* 0x04DCAE (no capture reaches it yet, not counted) */
            if (d1b != rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d0w)) {
                /* 0x04DCC2 (no capture reaches it yet, not counted) */
                d0w = 0u;
            } else {
                /* 0x04DCB4 (no capture reaches it yet, not counted) */
                d0w = (uint16_t)(d0w + 1u);
                if (rd8(m, a2 + (uint32_t)(int32_t)(int16_t)d0w) == 0u) {
                    /* 0x04DCBC (no capture reaches it yet, not counted) */
                    d1b = (rd8(m, a3) == 0u) ? 0xFFu : 0x00u;
                    wr8(m, a3, d1b);
                    d0w = 0u;
                }
            }
        }
        wr16(m, a1, d0w);                           /* 0x04DCC4 move.w d0, (a1)+ */
        a1 += 2u;
        d2w = (uint16_t)(d2w + 1u);                 /* 0x04DCC6 addq.w #$1, d2 */
    } while ((int16_t)d2w < 1);                     /* 0x04DCC8..0x04DCCC cmpi.w #$1, d2 ; blt.b $4dca2 */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04DCCE movem.l (a7)+, d0-d2/a0-a4 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->a[0] = rd32(m, save_sp + 12u);
    r->a[1] = rd32(m, save_sp + 16u);
    r->a[2] = rd32(m, save_sp + 20u);
    r->a[3] = rd32(m, save_sp + 24u);
    r->a[4] = rd32(m, save_sp + 28u);
    r->a[7] = sp + 4u;                              /* 0x04DCD2 rts */
    return 0;
}
