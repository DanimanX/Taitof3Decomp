/* ROM 0x03D4CE: build the 32-entry hitbox/hurtbox edge tile table at A5+0x4508..0x4547 via 0x002F52 from ROM 0xDE250 into sprite RAM 0x603230. */
#include "kk_auto.h"

int Kk_03D4CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0, a2;
    uint16_t cnt;

    r->a[7] = sp - 28u;                                            /* 0x03D4CE movem.l d2-d7/a2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);
    wr32(m, r->a[7] + 12u, r->d[5]);
    wr32(m, r->a[7] + 16u, r->d[6]);
    wr32(m, r->a[7] + 20u, r->d[7]);
    wr32(m, r->a[7] + 24u, r->a[2]);

    r->a[0] = 0x00603230u;                                         /* 0x03D4D2 lea.l $603230.l,a0 */
    r->a[1] = 0x000DE250u;                                         /* 0x03D4D8 lea.l $de250.l,a1 */
    r->a[2] = r->a[0];                                             /* 0x03D4DE movea.l a0,a2 */
    r->d[2] = 0xFFFFFF90u;                                         /* 0x03D4E0 moveq #$90,d2 */
    r->d[3] = 0xFFFFFF90u;                                         /* 0x03D4E2 moveq #$90,d3 */
    r->d[4] = 0u;                                                  /* 0x03D4E4 moveq #0,d4 */
    r->d[5] = 0u;                                                  /* 0x03D4E6 moveq #0,d5 */

    push_long(m, r, 0x0003D4ECu);                                  /* 0x03D4E8 jsr $2f52.w */
    r->pc = 0x002F52u; Kk_002F52(m, r);

    a2 = r->a[2];
    a0 = a5 + 0x4548u;                                             /* 0x03D4EE lea.l $4548(a5),a0 */
    cnt = 0x001Fu;                                                 /* 0x03D4EC moveq #$1f,d0 */
    do {
        a0 -= 2u;                                                  /* 0x03D4F2 move.w (a2),-(a0) */
        wr16(m, a0, rd16(m, a2));
        a2 += 0x10u;                                               /* 0x03D4F4 lea.l $10(a2),a2 */
    } while (cnt-- != 0u);                                         /* 0x03D4F8 dbra d0,$3d4f2 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | cnt;
    r->a[0] = a0;
    r->a[2] = a2;

    r->d[2] = rd32(m, r->a[7] + 0u);                               /* 0x03D4FC movem.l (a7)+,d2-d7/a2 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->d[5] = rd32(m, r->a[7] + 12u);
    r->d[6] = rd32(m, r->a[7] + 16u);
    r->d[7] = rd32(m, r->a[7] + 20u);
    r->a[2] = rd32(m, r->a[7] + 24u);
    r->a[7] = sp + 4u;                                             /* 0x03D500 rts */
    return 0;
}
