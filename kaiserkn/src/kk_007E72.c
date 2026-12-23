/* ROM 0x007E72: sound test: number of the music A5+0x27DA (Z = the line is selected): up/down change it, buttons play or stop it. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_007E72(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x007E82u: goto L_007E82;          /* resumed after a call */
    case 0x007EE4u: goto L_007EE4;          /* resumed after a call */
    case 0x007EF2u: goto L_007EF2;          /* resumed after a call */
    case 0x007F00u: goto L_007F00;          /* resumed after a call */
    case 0x007F0Au: goto L_007F0A;          /* resumed after a call */
    default: break;
    }
    r->a[1] = r->a[5] + 0x27DAu;                                     /* 0x007E72 lea.l $27da(a5), a1 */
    if ((r->sr & 4u) == 0u) goto L_007EA8;                           /* 0x007E76 bne.b $7ea8 */
    push_word(m, r, rd16(m, r->a[5] + 0x27DCu));                     /* 0x007E78 move.w $27dc(a5), -(a7) */
    push_long(m, r, 0x007E82u);                                      /* 0x007E7C jsr $96ed4.l */
    r->pc = 0x096ED4u;
    return 0;
L_007E82:
    r->a[7] += 2u;                                                   /* 0x007E82 addq.l #$2, a7 */
    wr16(m, r->a[5] + 0x27DCu, rd16(m, 0x10DCB8u));                  /* 0x007E84 move.w $10dcb8.l, $27dc(a5) */
    CALL(Kk_0093AC, 0x0093ACu, 0x007E90u);                           /* 0x007E8C jsr $93ac(pc) */
    if ((r->d[0] & 4u) == 0u) goto L_007EB6;                         /* 0x007E90 btst.b #$2, d0 ; 0x007E94 beq.b $7eb6 */
    if ((r->d[0] & 8u) == 0u) goto L_007ECA;                         /* 0x007E96 btst.b #$3, d0 ; 0x007E9A beq.b $7eca */
    if ((r->d[0] & 0x10u) == 0u) goto L_007EDA;                      /* 0x007E9C btst.b #$4, d0 ; 0x007EA0 beq.b $7eda */
    if ((r->d[0] & 0x20u) == 0u) goto L_007EF6;                      /* 0x007EA2 btst.b #$5, d0 ; 0x007EA6 beq.b $7ef6 */
L_007EA8:
    r->d[6] = set_word(r->d[6], 0x8500u);                            /* 0x007EA8 move.w #$8500, d6 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[1]));                   /* 0x007EAC move.w (a1), d0 */
    CALL(Kk_002370, 0x002370u, 0x007EB4u);                           /* 0x007EAE jsr $2370.l */
    r->pc = rd32(m, r->a[7]);                                        /* 0x007EB4 rts */
    r->a[7] += 4u;
    return 0;
L_007EB6:
    wr16(m, r->a[1], rd16(m, r->a[1]) + 1u);                         /* 0x007EB6 addq.w #$1, (a1) */
    r->d[0] = set_word(r->d[0], rd16(m, 0x10DCB8u));                 /* 0x007EB8 move.w $10dcb8.l, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 3u));           /* 0x007EBE subq.w #$3, d0 */
    if ((uint16_t)r->d[0] >= rd16(m, r->a[1])) goto L_007EA8;        /* 0x007EC0 cmp.w (a1), d0 ; 0x007EC2 bcc.b $7ea8 */
    wr16(m, r->a[1], 1u);                                            /* 0x007EC4 move.w #$1, (a1) */
    goto L_007EA8;                                                   /* 0x007EC8 bra.b $7ea8 */
L_007ECA:
    wr16(m, r->a[1], rd16(m, r->a[1]) - 1u);                         /* 0x007ECA subq.w #$1, (a1) */
    if (rd16(m, r->a[1]) != 0u && rd16(m, r->a[1]) != 0xFFFFu) goto L_007EA8; /* 0x007ECC bhi.b $7ea8 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x10DCB8u));                 /* 0x007ECE move.w $10dcb8.l, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 3u));           /* 0x007ED4 subq.w #$3, d0 */
    wr16(m, r->a[1], (uint16_t)r->d[0]);                             /* 0x007ED6 move.w d0, (a1) */
    goto L_007EA8;                                                   /* 0x007ED8 bra.b $7ea8 */
L_007EDA:
    push_word(m, r, rd16(m, r->a[5] + 0x27DCu));                     /* 0x007EDA move.w $27dc(a5), -(a7) */
    push_long(m, r, 0x007EE4u);                                      /* 0x007EDE jsr $96ed4.l */
    r->pc = 0x096ED4u;
    return 0;
L_007EE4:
    r->a[7] += 2u;                                                   /* 0x007EE4 addq.l #$2, a7 */
    wr16(m, r->a[5] + 0x27DCu, rd16(m, r->a[1]));                    /* 0x007EE6 move.w (a1), $27dc(a5) */
    push_word(m, r, rd16(m, r->a[1]));                               /* 0x007EEA move.w (a1), -(a7) */
    push_long(m, r, 0x007EF2u);                                      /* 0x007EEC jsr $96d1a.l */
    r->pc = 0x096D1Au;
    return 0;
L_007EF2:
    r->a[7] += 2u;                                                   /* 0x007EF2 addq.l #$2, a7 */
    goto L_007EA8;                                                   /* 0x007EF4 bra.b $7ea8 */
L_007EF6:
    push_word(m, r, rd16(m, r->a[5] + 0x27DCu));                     /* 0x007EF6 move.w $27dc(a5), -(a7) */
    push_long(m, r, 0x007F00u);                                      /* 0x007EFA jsr $96ed4.l */
    r->pc = 0x096ED4u;
    return 0;
L_007F00:
    r->a[7] += 2u;                                                   /* 0x007F00 addq.l #$2, a7 */
    push_word(m, r, rd16(m, r->a[1]));                               /* 0x007F02 move.w (a1), -(a7) */
    push_long(m, r, 0x007F0Au);                                      /* 0x007F04 jsr $96ed4.l */
    r->pc = 0x096ED4u;
    return 0;
L_007F0A:
    r->a[7] += 2u;                                                   /* 0x007F0A addq.l #$2, a7 */
    wr16(m, r->a[5] + 0x27DCu, rd16(m, 0x10DCB8u));                  /* 0x007F0C move.w $10dcb8.l, $27dc(a5) */
    goto L_007EA8;                                                   /* 0x007F14 bra.b $7ea8 */
}
