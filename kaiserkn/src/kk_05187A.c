/* ROM 0x05187A: configure text parameters at A5+0x630C..0x6312 and draw/clear string via 0x051984. */
#include "kk_auto.h"

/* ROM 0x051984: draw null-terminated string A0 or clear A5+0x6314 words in tilemap at 0x61CECE. */
static int helper_051984(const f3mem_t *m, f3regs_t *r)
{
    r->pc = 0x051984u;
    if (Kk_051984(m, r) < 0) return -1;
    return r->pc == 0x000A86u ? -1 : 0;   /* a yield here has no resume point in this file */
}

int Kk_05187A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    if (r->pc == 0x051898u) goto L_051898;
    wr16(m, a5 + 0x630Cu, 0x0008u);                                /* 0x05187A move.w #$8,$630c(a5) */
    wr16(m, a5 + 0x630Eu, rd16(m, r->a[1] + 2u));                  /* 0x051880 move.w $2(a1),$630e(a5) */
    wr16(m, a5 + 0x6310u, 0x0000u);                                /* 0x051886 move.w #$0,$6310(a5) */
    wr8(m, a5 + 0x6312u, 0x12u);                                   /* 0x05188C move.b #$12,$6312(a5) */
    push_long(m, r, 0x00051898u);                                  /* 0x051892 jsr $51984.l */
    rc = helper_051984(m, r);
    if (rc < 0) {
        return rc;
    }
L_051898:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;                                     /* 0x051898 rts */
    return 0;
}
