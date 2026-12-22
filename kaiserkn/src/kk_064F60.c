/* ROM 0x064F60: scan zero-terminated word table at A1 for (D0.w << 4); D7.b = 0 if found, 0xFF otherwise. */
#include "kk_auto.h"

int Kk_064F60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];

    if (a1 == 0u) {                                                /* 0x064F60..0x064F62 tst.l a1 ; beq.b $64f7a */
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | 0xFFu;                 /* 0x064F7A move.b #$ff,d7 */
        r->a[7] += 4u;                                             /* 0x064F7E rts */
        return 0;
    }

    {
        uint32_t a2 = a1;                                          /* 0x064F64 movea.l a1,a2 */
        uint16_t target = (uint16_t)((uint16_t)r->d[0] << 4);      /* 0x064F66..0x064F68 move.w d0,d7 ; lsl.w #4,d7 */
        uint32_t d7 = set_word(r->d[7], target);

        for (;;) {
            uint16_t w = rd16(m, a2);                              /* 0x064F6A tst.w (a2) */
            if (w == 0u) {                                         /* 0x064F6C beq.b $64f7a */
                r->a[2] = a2;
                r->d[7] = (d7 & 0xFFFFFF00u) | 0xFFu;              /* 0x064F7A move.b #$ff,d7 */
                r->a[7] += 4u;                                     /* 0x064F7E rts */
                return 0;
            }
            a2 += 2u;                                              /* 0x064F6E cmp.w (a2)+,d7 */
            if (w == target) {                                     /* 0x064F70..0x064F72 beq.b $64f74 ; bra.b $64f6a */
                r->a[2] = a2;
                r->d[7] = d7 & 0xFFFFFF00u;                        /* 0x064F74 move.b #0,d7 */
                r->a[7] += 4u;                                     /* 0x064F78 rts */
                return 0;
            }
        }
    }
}
