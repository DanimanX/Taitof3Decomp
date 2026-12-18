/* ROM 0x047B08: disarm slot tick to 0x047AE0 and fill 0x110 words at A5+0x5034 with 0x0080 and A5+0x5474 with 0x003F. */
#include "kk_auto.h"

int Kk_047B08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 + 0x5034u;                                    /* 0x047B08 lea.l $5034(a5),a0 */
    uint32_t a1 = a5 + 0x5474u;                                    /* 0x047B0C lea.l $5474(a5),a1 */
    uint32_t d0 = 0x00800080u;                                     /* 0x047B18 move.l #$800080,d0 */
    uint32_t d1 = 0x003F003Fu;                                     /* 0x047B1E move.l #$3f003f,d1 */
    uint16_t d2w;

    wr32(m, r->a[2] - 0x0Cu, 0x00047AE0u);                         /* 0x047B10 move.l #$47ae0,-$c(a2) */
    if ((int16_t)rd16(m, a5 - 0x7EFAu) >= 0) {                     /* 0x047B24..0x047B28 tst.w -$7efa(a5) ; bmi.b $47b2e */
        d0 = (d0 << 16) | (d0 >> 16);                              /* 0x047B2A swap d0 */
        d1 = (d1 << 16) | (d1 >> 16);                              /* 0x047B2C swap d1 */
    }

    d2w = 0x010Fu;                                                 /* 0x047B2E move.w #$10f,d2 */
    for (;;) {
        wr16(m, a0, (uint16_t)d0);                                 /* 0x047B32 move.w d0,(a0)+ */
        a0 += 2u;
        wr16(m, a1, (uint16_t)d1);                                 /* 0x047B34 move.w d1,(a1)+ */
        a1 += 2u;
        d2w = (uint16_t)(d2w - 1u);                                /* 0x047B36 dbra d2,$47b32 */
        if (d2w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->a[1] = a1;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = set_word(r->d[2], d2w);
    r->a[7] += 4u;                                                 /* 0x047B3A rts */
    return 0;
}
