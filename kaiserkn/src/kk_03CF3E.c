/* ROM 0x03CF3E: if A5+0x139A is 0, score, apply damage, and accumulate stun via defender (A1+0x6C). */
#include "kk_auto.h"

int Kk_03CF3E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t tmp;

    /* 0x03CF42 bne.b $3cf5e (no capture reaches taken branch yet, not counted) */
    if (rd8(m, a5 + 0x139Au) == 0u) {                             /* 0x03CF3E tst.b $139a(a5) */
        push_long(m, r, r->a[2]);                                  /* 0x03CF44 move.l a2,-(a7) */
        r->a[2] = rd32(m, r->a[1] + 0x6Cu);                        /* 0x03CF46 movea.l $6c(a1),a2 */
        tmp = r->a[1];                                             /* 0x03CF4A exg.l a1,a2 */
        r->a[1] = r->a[2];
        r->a[2] = tmp;

        push_long(m, r, 0x0003CF50u);                              /* 0x03CF4C jsr $3cf1a(pc) */
        if (Kk_03CF1A(m, r) < 0) {
            return -1;
        }

        push_long(m, r, 0x0003CF54u);                              /* 0x03CF50 jsr $3cdea(pc) */
        if (Kk_03CDEA(m, r) < 0) {
            return -1;
        }

        /* 0x03CF54 bcs.b $3cf5a (no capture reaches taken branch yet, not counted): Kk_03CDEA sets C iff KO (d0.w == 0xFFFF). */
        if ((uint16_t)r->d[0] == 0u) {
            push_long(m, r, 0x0003CF5Au);                          /* 0x03CF56 jsr $3ceaa(pc) */
            if (Kk_03CEAA(m, r) < 0) {
                return -1;
            }
        }

        r->a[2] = rd32(m, r->a[7]);                                /* 0x03CF5A movea.l (a7)+,a2 */
        r->a[7] += 4u;
        tmp = r->a[2];                                             /* 0x03CF5C exg.l a2,a1 */
        r->a[2] = r->a[1];
        r->a[1] = tmp;
    }

    r->a[7] += 4u;                                                 /* 0x03CF5E rts */
    return 0;
}
