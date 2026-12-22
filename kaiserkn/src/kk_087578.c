/* ROM 0x087578: place both fighters at (D2 + stage offset, D3) and restart the camera; 0x050682 and 0x0507C2 yield inside. */
#include "kk_auto.h"

static void pop_long(const f3mem_t *m, f3regs_t *r, uint32_t *reg)
{
    *reg = rd32(m, r->a[7]);
    r->a[7] += 4u;
}

/* jsr: push the return address, run the callee */
static int call(const f3mem_t *m, f3regs_t *r, uint32_t ret, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    return fn(m, r);
}

int Kk_087578(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0875B2u: goto L_0875B2;
    case 0x0875B8u: goto L_0875B8;
    default: goto L_087578;
    }

L_087578:
    push_long(m, r, r->d[3]);                                       /* 0x087578 movem.l d2-d3, -(a7) */
    push_long(m, r, r->d[2]);
    r->a[2] = a5 + 0x31CCu;                                         /* 0x08757C lea.l $31cc(a5), a2 */
    r->a[3] = a5 + 0x33CCu;                                         /* 0x087580 lea.l $33cc(a5), a3 */
    if (call(m, r, 0x0008758Au, Kk_080BAC) < 0) return -1;          /* 0x087584 jsr $80bac.l */
    pop_long(m, r, &r->d[2]);                                       /* 0x08758A movem.l (a7)+, d2-d3 */
    pop_long(m, r, &r->d[3]);
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + (uint16_t)r->d[0])); /* 0x08758E add.w d0, d2 */
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);                    /* 0x087590 swap d2 */
    r->d[2] = set_word(r->d[2], 0u);                                /* 0x087592 clr.w d2 */
    r->d[3] = (r->d[3] << 16) | (r->d[3] >> 16);                    /* 0x087594 swap d3 */
    r->d[3] = set_word(r->d[3], 0u);                                /* 0x087596 clr.w d3 */
    wr32(m, r->a[2] + 0x0004u, r->d[2]);                            /* 0x087598 move.l d2, $4(a2) */
    wr32(m, r->a[3] + 0x0004u, r->d[2]);                            /* 0x08759C move.l d2, $4(a3) */
    wr32(m, r->a[2] + 0x0008u, r->d[3]);                            /* 0x0875A0 move.l d3, $8(a2) */
    wr32(m, r->a[3] + 0x0008u, r->d[3]);                            /* 0x0875A4 move.l d3, $8(a3) */
    push_long(m, r, r->d[0]);                                       /* 0x0875A8 movem.l d0, -(a7) */
    r->pc = 0x00050682u;
    return call(m, r, 0x000875B2u, Kk_050682);                      /* 0x0875AC jsr $50682.l: yields inside, comes back at 0x0875B2 */
L_0875B2:
    r->pc = 0x000507C2u;
    return call(m, r, 0x000875B8u, Kk_0507C2);                      /* 0x0875B2 jsr $507c2.l: yields inside, comes back at 0x0875B8 */
L_0875B8:
    wr16(m, a5 + 0x615Au, 0x0010u);                                 /* 0x0875B8 move.w #$10, $615a(a5) */
    pop_long(m, r, &r->d[0]);                                       /* 0x0875BE movem.l (a7)+, d0 */
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;              /* 0x0875C2 rts */
}
