/* ROM 0x09712A: pick a target X coordinate (A4+0x64) from the active player(s)
 * at A5-0x34EC / A5-0x33EC (midpoint when both are active), clamped inside
 * (-0x4000, 0x4000) and pushed at least 0x3000 away from this object's X. */
#include "gl_auto.h"

int Gl_09712A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2;
    uint32_t a0;

    /* 0x09712A move.b -$34ef(a5), d0 ; andi.b #$3, d0 ; cmpi.b #$3, d0 */
    d0 = (d0 & 0xFFFFFF00u) | (rd8(m, a5 - 0x34EFu) & 0x03u);
    if ((uint8_t)d0 == 3u) {                    /* 0x097136 bne.b $9714e */
        /* 0x097138..0x09714C (no capture reaches it yet, not counted) */
        a0 = a5 - 0x34ECu;
        r->a[1] = a5 - 0x33ECu;
        d0 = rd32(m, a0 + 0x08u);
        d2 = rd32(m, r->a[1] + 0x08u);
        d2 += d0;
        d2 = (uint32_t)((int32_t)d2 >> 1);
    } else {
        a0 = a5 - 0x34ECu;                      /* 0x09714E lea.l -$34ec(a5), a0 */
        if ((uint8_t)d0 != 1u) {                /* 0x097152 cmpi.b #$1, d0 ; beq.b $9715c */
            a0 = a5 - 0x33ECu;                  /* 0x097158 lea.l -$33ec(a5), a0 */
        }
        d2 = rd32(m, a0 + 0x08u);               /* 0x09715C move.l $8(a0), d2 */
    }
    r->a[0] = a0;

    /* 0x097160 cmpi.l #$ffffc000, d2 ; ble.b $9719a ; cmpi.l #$4000, d2 ; bge.b $9719a */
    if ((int32_t)d2 <= -0x4000 || (int32_t)d2 >= 0x4000) {
        /* 0x09719A */
        d0 = 0x00004000u;
        d1 = rd32(m, a4 + 0x08u);               /* 0x0971A0 move.l $8(a4), d1 */
        if ((int32_t)d2 <= (int32_t)d1) {       /* 0x0971A4 cmp.l d1, d2 ; bgt.b $971aa */
            d0 = (uint32_t)(-(int32_t)d0);      /* 0x0971A8 neg.l d0 */
        }
        d2 = d0;                                /* 0x0971AA move.l d0, d2 */
    }

    /* 0x097170 */
    d0 = rd32(m, a4 + 0x08u) - d2;              /* 0x097170 move.l $8(a4), d0 ; sub.l d2, d0 */
    if ((d0 & 0x80000000u) != 0u) {             /* 0x097176 bpl.b $9717a */
        d0 = (uint32_t)(-(int32_t)d0);          /* 0x097178 neg.l d0 */
    }
    if ((int32_t)d0 <= 0x3000) {                /* 0x09717A cmpi.l #$3000, d0 ; bgt.b $971ae */
        d0 = 0x00003000u;                       /* 0x097182 move.l #$3000, d0 */
        d1 = rd32(m, a4 + 0x08u);               /* 0x097188 move.l $8(a4), d1 */
        if ((int32_t)d2 <= (int32_t)d1) {       /* 0x09718C cmp.l d1, d2 ; bgt.b $97192 */
            d0 = (uint32_t)(-(int32_t)d0);      /* 0x097190 neg.l d0 */
        }
        d2 = d0 + rd32(m, a4 + 0x08u);          /* 0x097192 move.l d0, d2 ; add.l $8(a4), d2 */
    }

    wr32(m, a4 + 0x64u, d2);                    /* 0x0971AE move.l d2, $64(a4) */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] += 4u;                              /* 0x0971B2 rts */
    return 0;
}
