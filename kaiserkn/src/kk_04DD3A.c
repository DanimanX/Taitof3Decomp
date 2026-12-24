/* ROM 0x04DD3A: load stage object descriptor (A6, A4) from A2, run Kk_04DC7C, and draw via 0x04DBA4 when A5+0x13A5 bit 0 is clear. */
#include "kk_auto.h"

int Kk_04DD3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a6;
    uint32_t a4;
    int rc;

    a6 = rd32(m, a2 - 8u);                                         /* 0x04DD3A movea.l -$8(a2),a6 */
    r->a[6] = a6;
    a4 = (uint32_t)((int32_t)a6 + (int32_t)(int16_t)rd16(m, a2));  /* 0x04DD3E..0x04DD40 movea.l a6,a4 ; adda.w (a2),a4 */
    r->a[4] = a4;

    push_long(m, r, 0x0004DD46u);                                  /* 0x04DD42 jsr $4dc7c(pc) */
    rc = Kk_04DC7C(m, r);
    if (rc != 0) return rc < 0 ? rc : 0;                           /* 1: the script went to a new handler, which has returned to our caller */

    if ((rd8(m, a5 + 0x13A5u) & 1u) == 0u) {                       /* 0x04DD46..0x04DD4C btst.b #$0,$13a5(a5) ; beq.b $4dd6a */
        a6 = r->a[6];
        r->d[2] = 0u;                                              /* 0x04DD6A moveq #$0,d2 */
        r->d[3] = 0u;                                              /* 0x04DD6C moveq #$0,d3 */
        r->d[4] = (uint32_t)rd16(m, a6 + 8u);                      /* 0x04DD6E..0x04DD70 moveq #$0,d4 ; move.w $8(a6),d4 */
        r->d[5] = set_word(r->d[5], rd16(m, a6 + 0x0Au));          /* 0x04DD74 move.w $a(a6),d5 */
        {                                /* 0x04DD78 bra.w $4dba4 */
            const uint32_t ret = rd32(m, r->a[7]);
            if (Kk_04DBA4(m, r) < 0) return -1;
            r->pc = ret;
            return 0;
        }
    }

    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;  /* 0x04DD4E rts */
    return 0;
}
