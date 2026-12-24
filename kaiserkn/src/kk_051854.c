/* ROM 0x051854: set text position (X=10, Y=A1+2, delay=0) and draw/clear string A1+4 via 0x051984. */
#include "kk_auto.h"

/* ROM 0x051984: draw null-terminated string A0 or clear A5+0x6314 words in tilemap at 0x61CECE. */
static int helper_051984(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x051984u;
    if (Kk_051984(m, r) < 0) return -1;
    return r->pc == 0x000A86u ? -1 : 0;   /* a yield here has no resume point in this file */
}

int Kk_051854(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    int rc;

    if (r->pc == 0x051874u) goto L_051874;
    push_long(m, r, r->a[0]);                                      /* 0x051854 movem.l a0,-(a7) */
    wr16(m, a5 + 0x630Cu, 0x000Au);                                /* 0x051858 move.w #$a,$630c(a5) */
    wr16(m, a5 + 0x630Eu, rd16(m, a1 + 2u));                       /* 0x05185E move.w $2(a1),$630e(a5) */
    wr16(m, a5 + 0x6310u, 0x0000u);                                /* 0x051864 move.w #$0,$6310(a5) */
    r->a[0] = rd32(m, a1 + 4u);                                    /* 0x05186A movea.l $4(a1),a0 */
    push_long(m, r, 0x00051874u);                                  /* 0x05186E jsr $51984.l */
    rc = helper_051984(m, r);
    if (rc < 0) {
        return rc;
    }
L_051874:
    r->a[0] = rd32(m, r->a[7]);                                    /* 0x051874 movem.l (a7)+,a0 */
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                                     /* 0x051878 rts */
    return 0;
}
