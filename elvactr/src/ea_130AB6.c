/* ROM 0x130AB6: step the face-fade ramp. While the divider A5+0x34E0 is above
 * zero it only counts down; on expiry it is reloaded with 1 and the next entry
 * of the 0x130B06 table (index A5+0x34E2) is written as one word into the
 * character RAM at 0x626230 (0x6263D0 downwards when A5-0x7EC2 asks for the
 * mirrored copy), then the index advances. */
#include "ea_auto.h"

int Ea_130AB6(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t cnt = (uint16_t)(rd16(m, a5 + 0x34E0u) - 1u); /* 0x130AB6 subq.w #1 */
    uint32_t d0, d1, d2;
    uint32_t a0;

    wr16(m, a5 + 0x34E0u, cnt);
    if ((int16_t)cnt > 0) {                         /* 0x130ABA bgt.w $130b04 */
        r->a[7] += 4u;                              /* 0x130B04 rts */
        return 0;
    }
    wr16(m, a5 + 0x34E0u, 1u);                      /* 0x130ABE move.w #$1,$34e0(a5) */

    d2 = set_word(r->d[2], rd16(m, a5 + 0x34E2u));  /* 0x130AC4 move.w $34e2(a5),d2 */
    /* 0x130AC8 move.w $130b06(pc,d2.w*2),d2 -- word index, scale 2 */
    d2 = set_word(d2, rd16(m, 0x000130B06u
                           + 2u * (uint32_t)(int32_t)(int16_t)(uint16_t)d2));

    if (rd16(m, a5 - 0x7EC2u) != 0) {               /* 0x130AD0 tst.w / 0x130AD4 bne */
        a0 = 0x006263D0u;                           /* 0x130AEE lea.l $6263d0.l,a0 */
        /* 0x130AF4 move.w #$0,d0: MAME's 68020 keeps the upper half of the
         * data register on a word move (see the D1 evidence in this capture),
         * so the zero only replaces the low word. */
        d0 = set_word(r->d[0], 0u);
        d1 = set_word(r->d[1], (uint16_t)d2);       /* 0x130AF8 move.w d2,d1 */
        for (;;) {
            wr16(m, a0, (uint16_t)d1);              /* 0x130AFA move.w d1,-(a0) */
            a0 -= 2u;
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u)); /* 0x130AFC dbra */
            if ((uint16_t)d0 == 0xFFFFu)
                break;
        }
        r->a[0] = a0;
    } else {
        a0 = 0x00626230u;                           /* 0x130AD8 lea.l $626230.l,a0 */
        d0 = set_word(r->d[0], 0u);                 /* 0x130ADE move.w #$0,d0 */
        d1 = set_word(r->d[1], (uint16_t)d2);       /* 0x130AE2 move.w d2,d1 */
        for (;;) {
            wr16(m, a0, (uint16_t)d1);              /* 0x130AE4 move.w d1,(a0)+ */
            a0 += 2u;
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u)); /* 0x130AE6 dbra */
            if ((uint16_t)d0 == 0xFFFFu)
                break;
        }
        r->a[0] = a0;
    }

    wr16(m, a5 + 0x34E2u, (uint16_t)(rd16(m, a5 + 0x34E2u) + 1u)); /* 0x130B00 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] += 4u;                                  /* 0x130B04 rts */
    return 0;
}
