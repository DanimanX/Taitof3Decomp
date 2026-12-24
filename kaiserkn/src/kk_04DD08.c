/* ROM 0x04DD08: arm stage object callback 0x04DD16, advance script offset via Kk_04DAB2, and draw via 0x04DBA4 when A5+0x13A5 bit 0 is set. */
#include "kk_auto.h"

int Kk_04DD08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];

    wr32(m, a2 - 0x0Cu, 0x0004DD16u);                              /* 0x04DD08 move.l #$4dd16,-$c(a2) */
    push_long(m, r, 0x0004DD14u);                                  /* 0x04DD10 jsr $4dab2(pc) */
    Kk_04DAB2(m, r);
    /* 0x04DD14 bra.b $4dd22 */
    if ((rd8(m, a5 + 0x13A5u) & 0x01u) == 0u) {                    /* 0x04DD22..0x04DD28 btst.b #0,$13a5(a5) ; bne.b $4dd6a */
        r->a[7] += 4u;                                             /* 0x04DD2A rts */
        return 0;
    }

    r->d[2] = 0u;                                                  /* 0x04DD6A moveq #0,d2 */
    r->d[3] = 0u;                                                  /* 0x04DD6C moveq #0,d3 */
    r->d[4] = (uint32_t)rd16(m, a6 + 8u);                          /* 0x04DD6E..0x04DD70 moveq #0,d4 ; move.w $8(a6),d4 */
    r->d[5] = set_word(r->d[5], rd16(m, a6 + 0x0Au));              /* 0x04DD74 move.w $a(a6),d5 */
    return Kk_04DBA4(m, r);                                    /* 0x04DD78 bra.w $4dba4 */
}
