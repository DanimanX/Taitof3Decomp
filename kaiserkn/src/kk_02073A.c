/* ROM 0x02073A: task body of a falling/bouncing particle (locals on the task stack, A3) */
#include "kk_auto.h"

/* 0x02081C: initialise the local block at A4 from the object A2 */
static int sub_02081C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a4 = r->a[4], d0;

    wr16(m, a4 + 0x02u, rd16(m, a2 + 0x04u));      /* 0x02081C */
    wr16(m, a4 + 0x0Au, rd16(m, a2 + 0x08u));      /* 0x020822 */
    wr16(m, a4 + 0x16u, rd16(m, a2 + 0x12u));      /* 0x020828 */
    wr16(m, a4 + 0x18u, rd16(m, a2 + 0x0Cu));      /* 0x02082E */
    push_long(m, r, 0x020838u);                    /* 0x020834 */
    if (Kk_001FFA(m, r)) return -1; /* passes on the failure of a callee */
    d0 = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x1FFu); /* 0x020838 */
    d0 = (d0 << 16) | (d0 >> 16);                  /* 0x02083C */
    d0 &= 0xFFFF0000u;                             /* 0x02083E */
    d0 >>= 8;                                      /* 0x020840 */
    if (!(rd8(m, a2 + 0x0Cu) & 1u))                /* 0x020842 */
        d0 = 0u - d0;                              /* 0x02084A */
    r->d[0] = d0;
    wr32(m, a4 + 0x06u, d0);                       /* 0x02084C */
    wr32(m, a4 + 0x0Eu, 0u);                       /* 0x020850 */
    wr32(m, a4 + 0x12u, 0xFFFFC000u);              /* 0x020854 */
    r->a[7] += 4u;                                 /* 0x02085C */
    return 0;
}

/* 0x02085E: one step of the motion (speed, gravity), then draw */
static int sub_020876(const f3mem_t *m, f3regs_t *r);
static int sub_02085E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->d[0] = rd32(m, a4 + 0x06u);                 /* 0x02085E */
    wr32(m, a4 + 0x02u, rd32(m, a4 + 0x02u) + r->d[0]);
    r->d[0] = rd32(m, a4 + 0x0Eu);                 /* 0x020866 */
    wr32(m, a4 + 0x0Au, rd32(m, a4 + 0x0Au) + r->d[0]);
    r->d[0] = rd32(m, a4 + 0x12u);                 /* 0x02086E */
    wr32(m, a4 + 0x0Eu, rd32(m, a4 + 0x0Eu) + r->d[0]);
    return sub_020876(m, r);                       /* falls into 0x020876 */
}

/* 0x020876: draw the particle (skipped on odd D7) */
static int sub_020876(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (!(r->d[7] & 1u)) {                         /* 0x020876 */
        r->d[0] = set_word(r->d[0], rd16(m, a4));  /* 0x02087C */
        r->d[2] = set_word(r->d[2], rd16(m, a4 + 0x02u));
        r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0Au));
        r->d[4] = 0x0Du;                           /* 0x020886 */
        r->d[5] = set_word(r->d[5], (uint16_t)(rd16(m, a4 + 0x16u) |
                                               rd16(m, a4 + 0x18u))); /* 0x020888 */
        push_long(m, r, 0x020894u);                /* 0x020890 */
        if (Kk_003E34(m, r)) return -1; /* passes on the failure of a callee */
    }
    r->a[7] += 4u;                                 /* 0x020894 */
    return 0;
}

int Kk_02073A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0002073Au: goto L_02073A;
    case 0x0002077Au: goto L_02077A;
    case 0x00020790u: goto L_020790;
    default: return -1;
    }

L_02073A:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x02073A movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[7] -= 0x4Eu;                                                  /* 0x02073C lea.l -$4e(a7), a7 */
    r->a[3] = r->a[7];                                                 /* 0x020740 movea.l a7, a3 */
    r->a[4] = r->a[3];                                                 /* 0x020742 movea.l a3, a4 */
    wr16(m, r->a[4], 0x0209u);                                         /* 0x020744 move.w #$209, (a4) */
    push_long(m, r, 0x0002074Cu);                                      /* 0x020748 jsr $2081c(pc) */
    if (sub_02081C(m, r) < 0) return -1;
    r->d[7] = 0u;                                                      /* 0x02074C moveq #$0, d7 */
L_02074E:
    r->a[4] = r->a[3];                                                 /* 0x02074E movea.l a3, a4 */
    if ((uint16_t)r->d[7] == 0u) goto L_02075E;                        /* 0x020750..0x020752 tst.w d7 ; beq.b $2075e */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] + 0x0001u)); /* 0x020754 addq.w #$1, d7 */
    if ((uint16_t)r->d[7] == 0x0014u) goto L_020794;                   /* 0x020756..0x02075A cmpi.w #$14, d7 ; beq.b $20794 */
    goto L_02076E;                                                     /* 0x02075C bra.b $2076e */
L_02075E:
    if ((int32_t)rd32(m, r->a[4] + 0xAu) >= 0) goto L_02076E;          /* 0x02075E..0x020762 tst.l $a(a4) ; bpl.b $2076e */
    r->d[7] = 1u;                                                      /* 0x020764 moveq #$1, d7 */
    wr32(m, r->a[4] + 0xEu, 0x00030000u);                              /* 0x020766 move.l #$30000, $e(a4) */
L_02076E:
    push_long(m, r, 0x00020772u);                                      /* 0x02076E jsr $2085e(pc) */
    if (sub_02085E(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x020772 move.w #$1, -(a7) */
    push_long(m, r, 0x0002077Au);                                      /* 0x020776 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_02077A:
    r->a[7] += 2u;                                                     /* 0x02077A addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) == 0u) goto L_02074E;            /* 0x02077C..0x020782 btst.b #$0, $13a9(a5) ; beq.b $2074e */
    push_long(m, r, 0x00020788u);                                      /* 0x020784 jsr $20876(pc) */
    if (sub_020876(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x020788 move.w #$1, -(a7) */
    push_long(m, r, 0x00020790u);                                      /* 0x02078C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_020790:
    r->a[7] += 2u;                                                     /* 0x020790 addq.l #$2, a7 */
    goto L_02074E;                                                     /* 0x020792 bra.b $2074e */
L_020794:
    push_long(m, r, 0x00020798u);                                      /* 0x020794 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
