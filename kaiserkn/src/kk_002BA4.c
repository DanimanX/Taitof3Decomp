/* ROM 0x002BA4: wait for *(uint16_t *)A2[0x10] != A2[0x14], then decrement A2+7 and fall into 0x002BC8 or clear slot. */
#include "kk_auto.h"

int Kk_002BA4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int16_t acc = (int16_t)rd16(m, a2 + 0x16u);
    uint32_t ptr;
    uint16_t d0w;
    uint8_t cnt;

    if (acc > 0) {                                                 /* 0x002BA4..0x002BA8 tst.w $16(a2) ; ble.b $2bb0 */
        wr16(m, a2 + 0x16u, (uint16_t)(acc - 0x10));               /* 0x002BAA subi.w #$10,$16(a2) */
    }

    ptr = rd32(m, a2 + 0x10u);                                     /* 0x002BB0 move.w ([$10,a2]),d0 */
    d0w = rd16(m, ptr);
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == rd16(m, a2 + 0x14u)) {                              /* 0x002BB6..0x002BBA cmp.w $14(a2),d0 ; beq.b $2ba2 */
        r->a[7] += 4u;                                             /* 0x002BA2 rts */
        return 0;
    }

    cnt = rd8(m, a2 + 7u);                                         /* 0x002BBC subq.b #$1,$7(a2) */
    wr8(m, a2 + 7u, (uint8_t)(cnt - 1u));
    if (cnt == 0u) {                                               /* 0x002BC0 bcs.b $2bd8 */
        wr32(m, a2, 0u);                                           /* 0x002BD8 clr.l (a2) */
        wr16(m, a2 + 4u, 0u);                                      /* 0x002BDA clr.w $4(a2) */
        r->a[7] += 4u;                                             /* 0x002BDE rts */
        return 0;
    }

    wr32(m, a2, 0x00002BC8u);                                      /* 0x002BC2 move.l #$2bc8,(a2) */
    return Kk_002BC8(m, r);                                        /* fall through to 0x002BC8 */
}
