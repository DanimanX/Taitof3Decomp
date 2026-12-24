/* ROM 0x04DD7C: arm stage object callback 0x04DD8A, advance script offset via Kk_04DAB2, load D4 high word from A6+0xE, and draw via 0x04DBA4. */
#include "kk_auto.h"

int Kk_04DD7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a6 = r->a[6];
    uint32_t d4;

    wr32(m, a2 - 0x0Cu, 0x0004DD8Au);                              /* 0x04DD7C move.l #$4dd8a,-$c(a2) */
    push_long(m, r, 0x0004DD88u);                                  /* 0x04DD84 jsr $4dab2(pc) */
    Kk_04DAB2(m, r);
    /* 0x04DD88 bra.b $4dd96 */
    r->d[2] = 0u;                                                  /* 0x04DD96 moveq #0,d2 */
    r->d[3] = 0u;                                                  /* 0x04DD98 moveq #0,d3 */
    d4 = (uint32_t)rd16(m, a6 + 8u);                               /* 0x04DD9A..0x04DD9C moveq #0,d4 ; move.w $8(a6),d4 */
    r->d[5] = set_word(r->d[5], rd16(m, a6 + 0x0Au));              /* 0x04DDA0 move.w $a(a6),d5 */
    d4 = ((uint32_t)rd16(m, a6 + 0x0Eu) << 16) | d4;               /* 0x04DDA4..0x04DDAA swap d4 ; move.w $e(a6),d4 ; swap d4 */
    r->d[4] = d4;
    return Kk_04DBA4(m, r);                                    /* 0x04DDAC bra.w $4dba4 */
}
