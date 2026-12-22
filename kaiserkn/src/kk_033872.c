/* ROM 0x033872: AI handlers 0x033872-0x033895 (bne 033878) */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

static int rts(const f3mem_t *m, f3regs_t *r)
{
    r->pc = rd32(m, r->a[7]);
    r->a[7] += 4u;
    return 0;
}

int Kk_033872(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033890u: goto L_033890;
    default: goto L_033872;
    }

L_033872:
    if ((rd8(m, r->a[2]) & 0x80u) == 0u) {                             /* 0x033872 btst.b #$1f, $0(a2); 0x033878 bne.w $33882 */
        if (rd8(m, r->a[5] + 0x139Au) != 0u) goto L_033884;            /* 0x03387C tst.b $139a(a5); 0x033880 bne.b $33884 */
    }
    return rts(m, r);                                                  /* 0x033882 rts */
L_033884:
    wr32(m, r->a[2] + 0x58u, 0u);                                      /* 0x033884 clr.l $58(a2) */
L_033888:
    push_word(m, r, 1u);                                               /* 0x033888 move.w #$1, -(a7) */
    push_long(m, r, 0x033890u);                                        /* 0x03388C jsr $a86.w */
    return leave(r, 0x000A86u);
L_033890:
    r->a[7] += 2u;                                                     /* 0x033890 addq.l #$2, a7 */
    goto L_033888;                                                     /* 0x033892 bra.w $33888 */
}
