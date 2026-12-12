/* ROM 0x00A66C: return 0 if (D0b - D1b) == 0, else 1 when (D0b & 7) >= 4, else -1 (word) */
#include "gl_auto.h"

int Gl_00A66C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint8_t diff;

    (void)m;

    /* 0x00A66C negx.b d0 : X = (low byte of D0 == 0); no other flags touched.
     * 0x00A66E sub.b  d1, d0 : D0 low byte = D0b - D1b, Z set when zero.
     * 0x00A670 bne.b  $a676 : taken when the byte difference is non-zero. */
    diff = (uint8_t)((uint8_t)d0 - (uint8_t)d1);
    if (diff == 0u) {
        r->d[0] = 0u;                              /* 0x00A672 moveq #$0,d0 */
        r->a[7] = r->a[7] + 4u;                    /* 0x00A674 rts */
        return 0;
    }

    /* 0x00A676 andi.b #$7,d0 : only the low byte is masked */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)(diff & 0x07u);

    /* 0x00A67A cmpi.b #$4,d0 ; 0x00A67E bcc.b $a686 : unsigned (D0b & 7) >= 4 */
    if ((diff & 0x07u) >= 4u) {
        r->d[0] = 1u;                              /* 0x00A686 moveq #$1,d0 */
        r->a[7] = r->a[7] + 4u;                    /* 0x00A688 rts */
        return 0;
    }

    /* 0x00A680 move.w #$ffff,d0 : .w op touches only the LOW word,
     * the high word (e.g. 0x008A / 0x00CA) is left untouched. */
    r->d[0] = (d0 & 0xFFFF0000u) | 0x0000FFFFu;
    r->a[7] = r->a[7] + 4u;                        /* 0x00A684 rts */
    return 0;
}
