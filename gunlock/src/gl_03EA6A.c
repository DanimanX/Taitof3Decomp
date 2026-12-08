/* ROM 0x03EA6A: hover state of the 0x3E6xx flyer: while the angle byte +0x60
 * is negative the vertical speed +0x20 is ramped to +-0x40 toward the target
 * height +0x10 = 0x4000, then the sine/cosine velocity step 0x03F2B2 and the
 * sprite tail 0x03F344 run. */
#include "gl_auto.h"

/* ROM 0x009E5E: D0.l = (int16)0x9F76[(uint8)D0] (cosine table), A0 = 0x9F76. */
static void sub_9E5E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E62 andi.w #$ff, d0 */

    r->a[0] = 0x00009F76u;                                             /* 0x009E5E lea.l $9f76(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009F76u + (uint32_t)idx * 2u); /* 0x009E66 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E6A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E6C rts */
}

/* ROM 0x009E4E: D0.l = (int16)0x9EF6[(uint8)D0] (sine table), A0 = 0x9EF6. */
static void sub_9E4E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0xFFu);                        /* 0x009E52 andi.w #$ff, d0 */

    r->a[0] = 0x00009EF6u;                                             /* 0x009E4E lea.l $9ef6(pc), a0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, 0x00009EF6u + (uint32_t)idx * 2u); /* 0x009E56 move.w (a0,d0.w*2), d0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x009E5A ext.l d0 */
    r->a[7] += 4u;                                                     /* 0x009E5C rts */
}

int Gl_03EA6A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if ((rd8(m, a4 + 0x60u) & 0x80u) != 0u) {                          /* 0x03EA6A tst.b $60(a4) ; 0x03EA6E bpl.b $3eaa4 */
        if ((int32_t)rd32(m, a4 + 0x10u) < 0x00004000) {               /* 0x03EA70 cmpi.l #$4000, $10(a4) ; 0x03EA78 bmi.b $3ea8a */
            if ((int32_t)rd32(m, a4 + 0x20u) < 0x00000200)             /* 0x03EA8A cmpi.l #$200, $20(a4) ; 0x03EA92 bpl.b $3ea9c */
                wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + 0x40u);      /* 0x03EA94 addi.l #$40, $20(a4) */
        } else if ((int32_t)rd32(m, a4 + 0x20u) > 0) {                 /* 0x03EA7A tst.l $20(a4) ; 0x03EA7E ble.b $3ea9c */
            wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) - 0x40u);          /* 0x03EA80 subi.l #$40, $20(a4) */
        }
        r->d[0] = rd32(m, a4 + 0x20u);                                 /* 0x03EA9C move.l $20(a4), d0 */
        wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[0]);            /* 0x03EAA0 add.l d0, $10(a4) */
    }

    r->d[2] = rd32(m, a4 + 0x64u);                                     /* 0x03EAA4 move.l $64(a4), d2 */
    r->d[6] = 0u;                                                      /* 0x03EAA8 moveq #$0, d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a4 + 0x60u);            /* 0x03EAAA move.b $60(a4), d6 */
    push_long(m, r, 0x03EAB2u);                                        /* 0x03EAAE jsr $3f2b2(pc) */
    Gl_03F2B2(m, r);
    {
        int rc = Gl_03F344(m, r);                                      /* 0x03EAB2 jmp $3f344(pc) */

        if (rc == 0) {
            /* 0x03F408 sne.b $d0(a4) sets the byte from the Z flag of the
             * whole long D2; the accepted Gl_03F344 tests only D2's low word
             * (a long with bits only in the high half writes 0 there), so the
             * byte is restored here from the full value. */
            wr8(m, a4 + 0xD0u, (r->d[2] != 0u) ? 0xFFu : 0x00u);
        }
        return rc;
    }
}
