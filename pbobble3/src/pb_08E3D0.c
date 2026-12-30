/* ROM 0x08E3D0: clear object/task tables (0x08A480, 0x08A62A, 0x08E260) and reset mode flags/state. */
#include "pb_auto.h"

/* ROM 0x08E260: clear word at A5+0x2FCE and byte at A5+0x2FD0. */
static int Pb_08E260_helper(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = a5 + 0x2FCEu;                     /* 0x08E260 lea.l $2fce(a5), a0 */
    uint16_t d0 = 0u;                               /* 0x08E264 move.w #$0, d0 */

    do {
        wr16(m, a0, 0u);                            /* 0x08E268 clr.w (a0)+ */
        a0 += 2u;
    } while (d0-- != 0u);                           /* 0x08E26A dbra d0, $8e268 */

    wr8(m, a5 + 0x2FD0u, 0u);                       /* 0x08E26E sf.b $2fd0(a5) */
    r->a[0] = a0;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] = sp + 4u;                              /* 0x08E272 rts */
    return 0;
}

int Pb_08E3D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x08E3D6u);                     /* 0x08E3D0 jsr $8a480.l */
    if (Pb_08A480(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x08E3DCu);                     /* 0x08E3D6 jsr $8a62a.l */
    if (Pb_08A62A(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x08E3E2u);                     /* 0x08E3DC jsr $8e260.l */
    Pb_08E260_helper(m, r);

    wr8(m, a5 + 0x2FD4u, 0u);                       /* 0x08E3E2 sf.b $2fd4(a5) */
    wr8(m, a5 - 0x03F0u, 0u);                       /* 0x08E3E6 sf.b -$3f0(a5) */
    wr16(m, a5 - 0x03F6u, 0xFFFFu);                 /* 0x08E3EA move.w #$ffff, -$3f6(a5) */

    r->a[7] += 4u;                                  /* 0x08E3F0 rts */
    return 0;
}
