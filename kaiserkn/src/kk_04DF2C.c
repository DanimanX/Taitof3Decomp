/* ROM 0x04DF2C: initialize randomized-timer stage object handler to 0x04DF3E via Kk_04DAC6 and execute initial step/draw at 0x04DF4A. */
#include "kk_auto.h"

int Kk_04DF2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];

    wr32(m, a2 - 0x0Cu, 0x0004DF3Eu);                              /* 0x04DF2C move.l #$4df3e, -$c(a2) */
    r->a[0] += 6u;                                                 /* 0x04DF34 lea.l $6(a0), a0 */

    push_long(m, r, 0x0004DF3Cu);                                  /* 0x04DF38 jsr $4dac6(pc) ; 0x04DF3C bra.b $4df4a */
    if (Kk_04DAC6(m, r) < 0) {
        return -1;
    }

    r->d[2] = 0u;                                                  /* 0x04DF4A moveq #0, d2 */
    r->d[3] = 0u;                                                  /* 0x04DF4C moveq #0, d3 */
    r->d[4] = (uint32_t)rd16(m, a6 + 8u);                          /* 0x04DF4E..0x04DF50 moveq #0, d4 ; move.w $8(a6), d4 */
    r->d[5] = set_word(r->d[5], rd16(m, a6 + 0x0Au));              /* 0x04DF54 move.w $a(a6), d5 */
    if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {                       /* 0x04DF58..0x04DF5E btst.b #0, $13a9(a5) ; bne */
        push_long(m, r, 0x0004DF66u);                              /* 0x04DF62 jsr $4db2c(pc) */
        if (Kk_04DB2C(m, r) < 0) return -1;
    }
    return Kk_04DBA4(m, r);                                    /* 0x04DF66 bra.w $4dba4 */
}
