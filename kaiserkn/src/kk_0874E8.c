#include "kk_auto.h"

/* ROM 0x0874E8: injected scene and object segments. Calls stop at callee entry.
 * Resume at the saved PC with the caller registers and stack. */
int Kk_0874E8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    int take = 0;
    switch (r->pc) {
    case 0x000874E8u: goto L0874E8;
    case 0x000874F6u: goto L0874F6;
    case 0x00087508u: goto L087508;
    default: return -1;
    }
L0874E8:
    /* 0x0874E8 subq.w #$1, $4(a2) */ wr16(m, r->a[2] + 0x4u, rd16(m, r->a[2] + 0x4u) - 0x1u); take = (int16_t)rd16(m, r->a[2] + 0x4u) < 0;
    /* 0x0874EC bmi.b $874f6 */ if (take) goto L0874F6;
    /* 0x0874EE move.w ([a2]), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, rd32(m, r->a[2])));
    /* 0x0874F2 moveq #$0, d1 */ r->d[1] = 0x0u;
    /* 0x0874F4 rts  */ r->sr = (uint16_t)((r->sr & 0xFFF0u) | 4u); r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
L0874F6:
    /* 0x0874F6 movea.l (a2), a0 */ r->a[0] = rd32(m, r->a[2]);
    /* 0x0874F8 addq.l #$4, a0 */ r->a[0] = r->a[0] + 0x4u;
    /* 0x0874FA tst.w (a0) */ take = (int16_t)(rd16(m, r->a[0])) < (int16_t)(0u);
    /* 0x0874FC bmi.b $87508 */ if (take) goto L087508;
    /* 0x0874FE move.l a0, (a2) */ wr32(m, r->a[2], r->a[0]);
    /* 0x087500 move.w $2(a0), $4(a2) */ wr16(m, r->a[2] + 0x4u, rd16(m, r->a[0] + 0x2u));
    /* 0x087506 bra.b $874e8 */ goto L0874E8;
L087508:
    /* 0x087508 move.w ([a2]), d0 */ r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, rd32(m, r->a[2])));
    /* 0x08750C clr.w $4(a2) */ wr16(m, r->a[2] + 0x4u, 0u);
    /* 0x087510 moveq #$ff, d1 */ r->d[1] = 0xFFFFFFFFu;
    /* 0x087512 rts  */ r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u); r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;
}
