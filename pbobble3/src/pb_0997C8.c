/* ROM 0x0997C8: draw sprite 0x23FAA via Pb_002A70 and wait for (A5-0x03EE & 0x180) == 0x180 unless A5+0x30E2 != 0. */
#include "pb_auto.h"

int Pb_0997C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint32_t d0;
    int rc;

    if (rd8(m, a5 + 0x30E2u) != 0u) {               /* 0x0997C8..0x0997CC tst.b $30e2(a5) ; bne.w $9985a */
        wr32(m, a6, 0u);                            /* 0x09985A clr.l (a6) */
        r->a[7] += 4u;                              /* 0x09985C rts */
        return 0;
    }

    push_word(m, r, 0x0000u);                       /* 0x0997D0 move.w #$0, -(a7) */
    push_word(m, r, 0x01A0u);                       /* 0x0997D4 move.w #$1a0, -(a7) */
    push_word(m, r, 0x0054u);                       /* 0x0997D8 move.w #$54, -(a7) */
    push_word(m, r, 0x0080u);                       /* 0x0997DC move.w #$80, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x0997E0 move.w #$0, -(a7) */
    push_long(m, r, 0x00023FAAu);                   /* 0x0997E4 move.l #$23faa, -(a7) */
    push_long(m, r, 0x000997F0u);                   /* 0x0997EA jsr $2a70.l */
    rc = Pb_002A70(m, r);
    if (rc < 0) {
        return rc;
    }
    r->a[7] += 14u;                                 /* 0x0997F0 lea.l $e(a7), a7 */

    d0 = rd32(m, a5 - 0x03EEu) & 0x00000180u;       /* 0x0997F4..0x0997F8 move.l -$3ee(a5), d0 ; andi.l #$180, d0 */
    r->d[0] = d0;
    if (d0 != 0x00000180u) {                        /* 0x0997FE..0x099804 cmpi.l #$180, d0 ; bne.b $997c0 */
        wr32(m, a6, 0x000997C8u);                   /* 0x0997C0 move.l #$997c8, (a6) */
        r->a[7] += 4u;                              /* 0x0997C6 rts */
        return 0;
    }

    wr16(m, a4 + 0x18u, 0u);                        /* 0x099806 clr.w $18(a4) */
    wr32(m, a6, 0x00099812u);                       /* 0x09980A move.l #$99812, (a6) */
    r->a[7] += 4u;                                  /* 0x099810 rts */
    return 0;
}
