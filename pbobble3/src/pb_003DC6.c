/* ROM 0x003DC6: emit sound/FM packet 0x068E via Pb_003C32 and store byte 5 of (A0) to the address popped from the stack. */
#include "pb_auto.h"

int Pb_003DC6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a2 = a5 - 0x1AD4u;                     /* 0x003DC6 lea.l -$1ad4(a5), a2 */
    int rc;

    wr16(m, a2, 0x068Eu);                           /* 0x003DCA move.w #$68e, (a2)+ */
    a2 += 2u;
    wr8(m, a2, rd8(m, a0));                         /* 0x003DCE move.b (a0), (a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 2u));                    /* 0x003DD0 move.b $2(a0), (a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 5u));                    /* 0x003DD4 move.b $5(a0), (a2)+ */
    a2 += 1u;
    wr8(m, a2, rd8(m, a0 + 1u));                    /* 0x003DD8 move.b $1(a0), (a2)+ */
    a2 += 1u;
    r->a[2] = a2;

    push_long(m, r, 0x00003DE0u);                   /* 0x003DDC bsr.w $3c32 */
    rc = Pb_003C32(m, r);
    if (rc < 0) {
        return rc;
    }

    a2 = rd32(m, r->a[7]);                          /* 0x003DE0 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[2] = a2;
    wr8(m, a2, rd8(m, a0 + 5u));                    /* 0x003DE2 move.b $5(a0), (a2) */

    r->a[7] += 4u;                                  /* 0x003DE6 rts */
    return 0;
}
