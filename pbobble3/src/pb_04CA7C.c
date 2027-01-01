/* ROM 0x04CA7C: UNVERIFIED (in unver_ok.tsv, inj.py gives 0 pairs; calls Pb_04CAC4 with hardcoded D3=3 and A0=0x011742, which triggers 0x04CB00 jsr ([0x12E4AE, D0*4]) into ROM data): set D4=0x4000 when D1.w==1 and 0x41F84E!=1, then call Pb_04CAC4 with D3=3 and A0=0x011742. */
#include "pb_auto.h"

int Pb_04CA7C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 8u;
    int rc;

    r->a[7] = save_sp;                              /* 0x04CA7C movem.l d4/a0, -(a7) */
    wr32(m, save_sp + 0u, r->d[4]);
    wr32(m, save_sp + 4u, r->a[0]);

    r->d[4] = 0u;                                   /* 0x04CA80 moveq #$0, d4 */
    if ((uint16_t)r->d[1] == 1u &&                  /* 0x04CA82..0x04CA86 cmpi.w #$1, d1 ; bne.b $4ca96 */
        rd8(m, 0x0041F84Eu) != 1u) {                /* 0x04CA88..0x04CA90 cmpi.b #$1, $41f84e.l ; beq.b $4ca96 */
        r->d[4] = set_word(r->d[4], 0x4000u);       /* 0x04CA92 move.w #$4000, d4 */
    }

    r->d[3] = set_word(r->d[3], 0x0003u);           /* 0x04CA96 move.w #$3, d3 */
    r->a[0] = 0x00011742u;                          /* 0x04CA9A lea.l $11742.l, a0 */
    push_long(m, r, 0x0004CAA4u);                   /* 0x04CAA0 bsr.w $4cac4 */
    if ((rc = Pb_04CAC4(m, r)) < 0) {
        return rc;
    }

    r->d[4] = rd32(m, save_sp + 0u);                /* 0x04CAA4 movem.l (a7)+, d4/a0 */
    r->a[0] = rd32(m, save_sp + 4u);
    r->a[7] = sp + 4u;                              /* 0x04CAA8 rts */
    return 0;
}
