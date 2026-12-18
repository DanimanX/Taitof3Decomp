/* ROM 0x027A74: allocate a free 16-byte particle slot in A6-0x100..A6-0x10 and initialize its random X offset and Y velocity. */
#include "kk_auto.h"

int Kk_027A74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint32_t a1 = a6 - 0x0100u;                           /* 0x027A76 lea.l -$100(a6),a1 */
    uint16_t d1w = 0x000Fu;                               /* 0x027A74 moveq #$f,d1 */
    int found = 0;

    for (;;) {
        if ((int16_t)rd16(m, a1) < 0) {                   /* 0x027A7A..0x027A7C tst.w (a1) ; bmi.b $27a88 */
            found = 1;
            break;
        }
        a1 += 0x10u;                                      /* 0x027A7E lea.l $10(a1),a1 */
        d1w = (uint16_t)(d1w - 1u);                       /* 0x027A82 dbra d1,$27a7a */
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    if (!found) {
        /* 0x027A86 (no capture reaches it yet, not counted) */
        r->d[1] = set_word(r->d[1], d1w);
        r->a[1] = a1;
        r->a[7] += 4u;                                    /* 0x027A86 rts */
        return 0;
    }

    wr16(m, a1, 0u);                                      /* 0x027A88 clr.w (a1) */
    {
        uint32_t d0 = rd32(m, a6 - 0x010Cu);              /* 0x027A8A move.l -$10c(a6),d0 */
        uint16_t d0w, shift_val;

        d0 = (uint32_t)(d0 + 0x5D6C7B8Au);                /* 0x027A8E addi.l #$5d6c7b8a,d0 */
        d0 = (d0 >> 5) | (d0 << 27);                      /* 0x027A94 ror.l #5,d0 */
        wr32(m, a6 - 0x010Cu, d0);                        /* 0x027A96 move.l d0,-$10c(a6) */

        d0w = (uint16_t)(d0 & 0x003Fu);                   /* 0x027A9A andi.w #$3f,d0 */
        shift_val = (uint16_t)((int16_t)d0w >> 2);        /* 0x027A9E..0x027AA0 move.w d0,d1 ; asr.w #2,d1 */
        d0w = (uint16_t)(d0w + shift_val - 0x0028u);      /* 0x027AA2..0x027AA4 add.w d1,d0 ; subi.w #$28,d0 */
        wr16(m, a1 + 2u, d0w);                            /* 0x027AA8 move.w d0,$2(a1) */
        wr32(m, a1 + 4u, 0u);                             /* 0x027AAC clr.l $4(a1) */
        wr32(m, a1 + 8u, 0x00008000u);                    /* 0x027AB0 move.l #$8000,$8(a1) */

        r->d[0] = set_word(d0, d0w);
        r->d[1] = (uint32_t)shift_val;                    /* d1 upper word was 0 from moveq #$f,d1 */
        r->a[1] = a1;
    }

    r->a[7] += 4u;                                        /* 0x027AB8 rts */
    return 0;
}
