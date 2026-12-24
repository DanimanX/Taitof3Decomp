/* ROM 0x03A5EA: AI handlers 0x03A5EA-0x03A635 (reached by jsr 0x03AB3C), ending in 0x03A640 */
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

int Kk_03A5EA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03A62Au: goto L_03A62A;   /* other entry of this span */
    case 0x03A62Eu: goto L_03A62E;   /* other entry of this span */
    case 0x03A632u: goto L_03A632;   /* other entry of this span */
    default: goto L_03A5EA;
    }

L_03A5EA:
    if ((uint16_t)r->d[2] >= 0x3Cu) {                                  /* 0x03A5EA cmpi.w #$3c, d2; 0x03A5EE bcs.w $3a61a */
        if ((uint16_t)r->d[2] <= 0x74u) goto L_03A61E;                 /* 0x03A5F2 cmpi.w #$74, d2; 0x03A5F6 bls.w $3a61e */
        if ((uint16_t)r->d[2] >= 0x68u) {                              /* 0x03A5FA cmpi.w #$68, d2; 0x03A5FE bcs.w $3a61a */
            if ((uint16_t)r->d[2] <= 0xA0u) goto L_03A622;             /* 0x03A602 cmpi.w #$a0, d2; 0x03A606 bls.w $3a622 */
            if ((uint16_t)r->d[2] >= 0xA0u) {                          /* 0x03A60A cmpi.w #$a0, d2; 0x03A60E bcs.w $3a61a */
                if ((uint16_t)r->d[2] >= 0xD8u) goto L_03A626;         /* 0x03A612 cmpi.w #$d8, d2; 0x03A616 bcc.w $3a626 */
            }
        }
    }
    r->d[0] = 0u;                                                      /* 0x03A61A moveq #$0, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 4u);                  /* its flags: a beq / bmi after the rts reads them */
    return rts(m, r);                                                  /* 0x03A61C rts */
L_03A61E:
    r->d[0] = 1u;                                                      /* 0x03A61E moveq #$1, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 0u);                  /* its flags: a beq / bmi after the rts reads them */
    return rts(m, r);                                                  /* 0x03A620 rts */
L_03A622:
    r->d[0] = 2u;                                                      /* 0x03A622 moveq #$2, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 0u);                  /* its flags: a beq / bmi after the rts reads them */
    return rts(m, r);                                                  /* 0x03A624 rts */
L_03A626:
    r->d[0] = 3u;                                                      /* 0x03A626 moveq #$3, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 0u);                  /* its flags: a beq / bmi after the rts reads them */
    return rts(m, r);                                                  /* 0x03A628 rts */
L_03A62A:
    r->d[0] = 1u;                                                      /* 0x03A62A moveq #$1, d0 */
    return leave(r, 0x03A640u);                                        /* 0x03A62C bra.b $3a640 */
L_03A62E:
    r->d[0] = 2u;                                                      /* 0x03A62E moveq #$2, d0 */
    return leave(r, 0x03A640u);                                        /* 0x03A630 bra.b $3a640 */
L_03A632:
    r->d[0] = 3u;                                                      /* 0x03A632 moveq #$3, d0 */
    return leave(r, 0x03A640u);                                        /* 0x03A634 bra.b $3a640 */
}
