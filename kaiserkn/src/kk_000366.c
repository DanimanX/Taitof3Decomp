/* ROM 0x000366: copy 0x800 longs (8 KiB) from ROM 0x0A0000 to GFX RAM 0x61E000 and return via jmp (A0). */
#include "kk_auto.h"

int Kk_000366(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x000A0000u;                                     /* 0x000366 movea.l #$a0000,a2 */
    uint32_t a1 = 0x0061E000u;                                     /* 0x00036C movea.l #$61e000,a1 */
    uint16_t cnt = 0x07FFu;                                        /* 0x000372 move.l #$7ff,d0 */

    if (r->pc == 0x000378u) { a2 = r->a[2]; a1 = r->a[1]; cnt = (uint16_t)r->d[0]; goto L_000378; }
    for (;;) {
L_000378:
        wr32(m, a1, rd32(m, a2));                                  /* 0x000378 move.l (a2)+,(a1)+ */
        a2 += 4u;
        a1 += 4u;
        cnt = (uint16_t)(cnt - 1u);                                /* 0x00037A dbra d0,$378 */
        if (cnt == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = r->pc == 0x000378u ? set_word(r->d[0], 0xFFFFu) : 0x0000FFFFu;
    r->a[1] = a1;
    r->a[2] = a2;
    r->pc = r->a[0];
    return 0;                                                      /* 0x00037E jmp (a0) (stack untouched) */
}
