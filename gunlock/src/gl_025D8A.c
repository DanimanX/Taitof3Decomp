/* ROM 0x025D8A: Yield, then run one frame of updates for both player slots. */
#include "gl_auto.h"

/* Gl_025DF0 stops just before either transfer to the shot routine. */
static int update_player(const f3mem_t *m, f3regs_t *r)
{
    if (Gl_025DF0(m, r) == 0) return 0;
    if ((rd8(m, r->a[5] - 0x5D1Cu) & 0x80u) &&
        !rd8(m, r->a[5] - 0x5D4Bu))                    /* 0x025EE8..0x025EF2 */
        return Gl_026BD6(m, r);                        /* 0x025F28 */
    push_long(m, r, 0x25F16u);                         /* 0x025F12 */
    if (Gl_026BD6(m, r) < 0) return -1;
    uint8_t timer = rd8(m, r->a[4] + 0x85u);          /* 0x025F16 */
    if (timer)                                         /* 0x025F1A */
        wr8(m, r->a[4] + 0x85u, timer - 1u);           /* 0x025F1C */
    r->a[7] += 4u;                                     /* 0x025F20 */
    return 0;
}

int Gl_025D8A(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                /* 0x025D8A */
    push_long(m, r, 0x25D94u);                          /* 0x025D8E */
    if (Gl_0014F2(m, r) < 0) return -1;
    if (r->pc != 0x25D94u) return 0;
    r->a[7] += 2u;                                      /* 0x025D94 */
    r->a[4] = r->a[5] - 0x34ECu;                        /* 0x025D96 */
    if (rd8(m, r->a[5] - 0x5D1Au)) {                    /* 0x025D9A, 0x025D9E */
        push_long(m, r, 0x25DA4u);                          /* 0x025DA0 */
        if (update_player(m, r) < 0) return -1;
        r->d[3] = 4u;                                   /* 0x025DA4 */
        push_long(m, r, 0x25DAAu);                          /* 0x025DA6 */
        if (Gl_025F2C(m, r) < 0) return -1;
    }
    r->a[4] = r->a[5] - 0x33ECu;                        /* 0x025DAA */
    if (rd8(m, r->a[5] - 0x5D18u)) {                    /* 0x025DAE, 0x025DB2 */
        push_long(m, r, 0x25DB8u);                          /* 0x025DB4 */
        if (update_player(m, r) < 0) return -1;
        r->d[3] = 6u;                                   /* 0x025DB8 */
        push_long(m, r, 0x25DBEu);                          /* 0x025DBA */
        if (Gl_025F2C(m, r) < 0) return -1;
    }
    push_long(m, r, 0x25DC4u);                          /* 0x025DBE */
    if (Gl_028A4E(m, r) < 0) return -1;
    push_long(m, r, 0x25DCAu);                          /* 0x025DC4 */
    if (Gl_027568(m, r) < 0) return -1;
    push_long(m, r, 0x25DD0u);                          /* 0x025DCA */
    if (Gl_027BC4(m, r) < 0) return -1;
    push_long(m, r, 0x25DD6u);                          /* 0x025DD0 */
    if (Gl_027D36(m, r) < 0) return -1;
    r->a[4] = r->a[5] - 0x34ECu;                        /* 0x025DD6 */
    push_long(m, r, 0x25DDEu);                          /* 0x025DDA */
    if (Gl_02621A(m, r) < 0) return -1;
    push_long(m, r, 0x25DE2u);                          /* 0x025DDE */
    if (Gl_026A04(m, r) < 0) return -1;
    r->a[4] = r->a[5] - 0x33ECu;                        /* 0x025DE2 */
    push_long(m, r, 0x25DEAu);                          /* 0x025DE6 */
    if (Gl_02621A(m, r) < 0) return -1;
    push_long(m, r, 0x25DEEu);                          /* 0x025DEA */
    if (Gl_026A04(m, r) < 0) return -1;
    r->pc = 0x25DEEu;                                   /* before the loop back to 0x025D8A */
    return 0;
}
