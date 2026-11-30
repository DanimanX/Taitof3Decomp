/* ROM 0x0C960C: boss part links: with none of the 4 parts at A5-0x43B8
 * (0x40 apart) alive the state A5+0x6EAB and the 4 "destroyed" flags
 * A5+0x6ED0 are cleared; otherwise state 1 (0x0C9654) walks the list of
 * part numbers at A5+0x6EA6 (ended by a negative byte): for each part flagged
 * destroyed every live part runs its link handler (+0x30: 1 = 0x0C96E2, drop
 * the link to it), and when none did, the parts pointing at it (+0x3C) are
 * released (+0x31 = 1, bit 7 of +1). d0-d5/a0-a3 are saved and restored. */
#include "bb_auto.h"

/* 0x0C96E2 (no capture reaches it yet, not counted): part A2 linked to the destroyed part A1: unlink it, and give
 * the part that was linked to A2 the link A2 had; D2 counts the unlinks */
static void h_0C96E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a2 = r->a[2], a1 = r->a[1], a0, a3, sp = r->a[7];
    int i;

    wr32(m, sp - 20u, r->d[0]); wr32(m, sp - 16u, r->a[0]); /* 0x0C96E2 movem.l d0/a0-a3,-(a7) */
    wr32(m, sp - 12u, r->a[1]); wr32(m, sp - 8u, r->a[2]); wr32(m, sp - 4u, r->a[3]);
    wr8(m, a2 + 0x30u, 0u);                    /* 0x0C96E6 */
    a3 = rd32(m, a2 + 0x3Cu);                  /* 0x0C96EA */
    if (a3 != a1) {                            /* 0x0C96EE */
        wr32(m, a2 + 0x3Cu, 0u);               /* 0x0C96F2 */
        a0 = a5 - 0x43B8u;                     /* 0x0C96F6 */
        for (i = 3; i >= 0; i--) {             /* 0x0C96FA moveq #3,d0 ... dbra */
            if ((rd8(m, a0) & 0x80u) && rd32(m, a0 + 0x3Cu) == a1) { /* 0x0C96FC-0x0C9706 */
                wr32(m, a0 + 0x3Cu, a3);       /* 0x0C970A */
                break;
            }
            a0 += 0x40u;                       /* 0x0C9710 */
        }
    }
    r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[2] + 1u); /* 0x0C971C addq.w #1,d2 */
    r->a[7] = sp + 4u;                         /* 0x0C9718 movem.l (a7)+ ; 0x0C971E rts */
}

/* 0x0C9654 (no capture reaches it yet, not counted): state 1, see above */
static int h_0C9654(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int k;

    r->a[0] = a5 + 0x6EA6u;                    /* 0x0C9654 */
    r->d[1] = 0u;                              /* 0x0C9658 */
    for (;;) {
        uint32_t d0 = rd8(m, r->a[0]);         /* 0x0C965A-0x0C965C */

        r->d[0] = d0;
        if (d0 & 0x80u)                        /* 0x0C965E tst.b d0 ; bmi */
            break;
        r->a[1] = rd32(m, 0x000C9B78u + d0 * 4u); /* 0x0C9662 */
        if (rd8(m, a5 + 0x6ED0u + d0) != 0u) { /* 0x0C966A */
            wr8(m, a5 + 0x6ED0u + d0, 0u);     /* 0x0C9672 */
            r->a[2] = a5 - 0x43B8u;            /* 0x0C9678 */
            r->d[2] = 0u;                      /* 0x0C967C */
            for (k = 3; k >= 0; k--) {         /* 0x0C967E moveq #3,d0 ... dbra */
                r->d[0] = (uint32_t)k;
                if (rd8(m, r->a[2]) & 0x80u) { /* 0x0C9680 */
                    uint32_t t;

                    r->d[1] = rd8(m, r->a[2] + 0x30u); /* 0x0C9686-0x0C9688 */
                    t = rd32(m, 0x000C96D8u + r->d[1] * 4u); /* 0x0C968C jsr ([$c96d8,pc,d1.w*4]) */
                    push_long(m, r, 0x000C9692u);
                    if (t == 0x000C96E0u)
                        r->a[7] += 4u;         /* bare rts */
                    else if (t == 0x000C96E2u)
                        h_0C96E2(m, r);
                    else
                        return -1;
                }
                r->a[2] += 0x40u;              /* 0x0C9694 */
            }
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
            if ((uint16_t)r->d[2] == 0u) {     /* 0x0C969C */
                uint32_t o;

                r->d[1] = 3u;                  /* 0x0C96A2 */
                for (o = 0; o < 0x100u; o += 0x40u) { /* 0x0C96A0 moveq #0,d0 ... dbra d1 */
                    if ((rd8(m, a5 - 0x43B8u + o) & 0x80u) && rd32(m, a5 - 0x437Cu + o) == r->a[1]) { /* 0x0C96A4-0x0C96B6 */
                        r->a[3] = rd32(m, a5 - 0x437Cu + o);
                        wr8(m, a5 - 0x4387u + o, 1u); /* 0x0C96B8 */
                        wr8(m, a5 - 0x43B7u + o, (uint8_t)(rd8(m, a5 - 0x43B7u + o) | 0x80u)); /* 0x0C96C0 */
                    } else if (rd8(m, a5 - 0x43B8u + o) & 0x80u) {
                        r->a[3] = rd32(m, a5 - 0x437Cu + o);
                    }
                }
                r->d[0] = 0x100u;
                r->d[1] = 0x0000FFFFu;
            }
        }
        r->a[0] += 1u;                         /* 0x0C96D0 adda.w #1,a0 */
    }
    r->a[7] += 4u;                             /* 0x0C96D6 rts */
    return 0;
}

int Bb_0C960C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7], a0 = a5 - 0x43B8u, t;
    uint32_t sv[10] = { r->d[0], r->d[1], r->d[2], r->d[3], r->d[4], r->d[5], r->a[0], r->a[1], r->a[2], r->a[3] };
    uint16_t n = 0u;
    int i, rc = 0;

    for (i = 0; i < 10; i++)                   /* 0x0C960C movem.l d0-d5/a0-a3,-(a7) */
        wr32(m, sp - 40u + 4u * (uint32_t)i, sv[i]);
    r->a[7] = sp - 40u;
    for (i = 0; i < 4; i++, a0 += 0x40u)       /* 0x0C9614-0x0C9624 */
        if (rd8(m, a0) & 0x80u)
            n++;
    if (n == 0u) {                             /* 0x0C9628 */
        wr8(m, a5 + 0x6EABu, 0u);              /* 0x0C962C */
        wr32(m, a5 + 0x6ED0u, 0u);             /* 0x0C9630 */
    } else {
        r->d[0] = rd8(m, a5 + 0x6EABu);        /* 0x0C9636-0x0C9638 */
        r->d[1] = n;
        t = rd32(m, 0x000C964Au + r->d[0] * 4u); /* 0x0C963C jsr ([$c964a,pc,d0.w*4]) */
        push_long(m, r, 0x000C9642u);
        if (t == 0x000C9652u)
            r->a[7] += 4u;                     /* 0x0C9652 rts */
        else if (t == 0x000C9654u)
            rc = h_0C9654(m, r);
        else
            rc = -1;
        if (rc < 0)
            return -1;
    }
    r->d[0] = sv[0]; r->d[1] = sv[1]; r->d[2] = sv[2]; r->d[3] = sv[3]; r->d[4] = sv[4]; r->d[5] = sv[5];
    r->a[0] = sv[6]; r->a[1] = sv[7]; r->a[2] = sv[8]; r->a[3] = sv[9]; /* 0x0C9644 movem.l (a7)+ */
    r->a[7] = sp + 4u;                         /* 0x0C9648 rts */
    return 0;
}
