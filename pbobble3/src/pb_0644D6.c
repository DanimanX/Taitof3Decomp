/* ROM 0x0644D6: UNVERIFIED (in unver_ok.tsv, inj.py gives 0 pairs; calls ROM data table 0x003A3A): store D0.w, D1.w, and 0x89 (if A4+0x62 <= 0) or 0x88 (if > 0) at A5-0x60C4..-0x60C0, then call 0x003A3A. */
#include "pb_auto.h"

int Pb_0644D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    int16_t v62;

    r->a[7] = save_sp;                              /* 0x0644D6 movem.l a0, -(a7) */
    wr32(m, save_sp, r->a[0]);

    v62 = (int16_t)rd16(m, a4 + 0x0062u);           /* 0x0644DA tst.w $62(a4) */
    if (v62 <= 0) {                                 /* 0x0644DE bgt.b $644f6 */
        wr16(m, a5 - 0x60C4u, (uint16_t)r->d[0]);   /* 0x0644E0 move.w d0, -$60c4(a5) */
        wr16(m, a5 - 0x60C2u, (uint16_t)r->d[1]);   /* 0x0644E4 move.w d1, -$60c2(a5) */
        wr16(m, a5 - 0x60C0u, 0x0089u);             /* 0x0644E8 move.w #$89, -$60c0(a5) */
        push_long(m, r, 0x000644F4u);               /* 0x0644EE jsr $3a3a.l */
        r->pc = 0x00003A3Au;                        /* 0x003A3A holds ROM data table (3bcc 7566 16cc 0000...) */
        return 0;
        /* 0x0644F4 bra.b $6450a */
    } else {
        wr16(m, a5 - 0x60C4u, (uint16_t)r->d[0]);   /* 0x0644F6 move.w d0, -$60c4(a5) */
        wr16(m, a5 - 0x60C2u, (uint16_t)r->d[1]);   /* 0x0644FA move.w d1, -$60c2(a5) */
        wr16(m, a5 - 0x60C0u, 0x0088u);             /* 0x0644FE move.w #$88, -$60c0(a5) */
        push_long(m, r, 0x0006450Au);               /* 0x064504 jsr $3a3a.l */
        r->pc = 0x00003A3Au;                        /* 0x003A3A holds ROM data table (3bcc 7566 16cc 0000...) */
        return 0;
    }

    r->a[0] = rd32(m, r->a[7]);                     /* 0x06450A movem.l (a7)+, a0 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x06450E rts */
    return 0;
}
