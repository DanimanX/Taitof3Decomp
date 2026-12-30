/* ROM 0x080242: mask off upper 3 bits (&= 0x1FFF) of count words in line RAM starting at 0x626000 + ((start + A5-0x4A4) & 0xFF) * 2. */
#include "pb_auto.h"

int Pb_080242(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint16_t d0w, d1w;
    uint32_t a0;

    wr32(m, a6, r->a[6]);                           /* 0x080242 link.w a6, #$0 */
    r->a[6] = a6;
    r->a[7] = a6 - 12u;                             /* 0x080246 movem.l d0-d1/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    d0w = rd16(m, a6 + 8u);                         /* 0x08024A move.w $8(a6), d0 */
    d1w = rd16(m, a6 + 0xAu);                       /* 0x08024E move.w $a(a6), d1 */
    d0w = (uint16_t)(d0w + rd16(m, a5 - 0x4A4u));   /* 0x080252 add.w -$4a4(a5), d0 */
    d0w &= 0x00FFu;                                 /* 0x080256 andi.w #$ff, d0 */
    a0 = 0x00626000u + (uint32_t)d0w * 2u;          /* 0x08025A lea.l $626000(d0.w * 2), a0 */

    d1w = (uint16_t)(d1w - 1u);                     /* 0x080266 subq.w #$1, d1 */
    do {                                            /* 0x080268..0x08026A */
        wr16(m, a0, rd16(m, a0) & 0x1FFFu);         /* 0x080268 and.w d0, (a0)+ (d0.w = 0x1FFF) */
        a0 += 2u;
    } while (d1w-- != 0u);                          /* 0x08026A dbra d1, $80268 */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x08026E movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = a6;                                   /* 0x080272 unlk a6 */
    r->a[6] = rd32(m, a6);
    r->a[7] = sp + 4u;                              /* 0x080274 rts */
    return 0;
}
