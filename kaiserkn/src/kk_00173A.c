/* ROM 0x00173A, 0x00175A: service switch: one free credit for player 3, or for each of the 4 players (9 at most), with the sound 0x097688. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x097786: put the byte at 4(SP) into the ring of 0x80 bytes at A5+0x302E (D0 = 1), unless it is full (D0 = 0) */
static int sub_097786(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = r->a[5] + 0x302Eu;                                     /* 0x097786 lea.l $302e(a5), a0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x30B0u));         /* 0x09778A move.w $30b0(a5), d0 */
    wr8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[0], rd8(m, r->a[7] + 4u)); /* 0x09778E move.b $4(a7), (a0, d0.w) */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 1u));           /* 0x097794 addq.w #$1, d0 */
    if ((uint16_t)r->d[0] != 0x80u) goto L_09779E;                   /* 0x097796 cmpi.w #$80, d0 ; 0x09779A bne.b $9779e */
    r->d[0] = 0u;                                                    /* 0x09779C moveq #$0, d0 */
L_09779E:
    if ((uint16_t)r->d[0] != rd16(m, r->a[5] + 0x30B2u)) goto L_0977A8; /* 0x09779E cmp.w $30b2(a5), d0 ; 0x0977A2 bne.b $977a8 */
    r->d[0] = 0u;                                                    /* 0x0977A4 moveq #$0, d0 */
    goto L_0977AE;                                                   /* 0x0977A6 bra.b $977ae */
L_0977A8:
    wr16(m, r->a[5] + 0x30B0u, (uint16_t)r->d[0]);                   /* 0x0977A8 move.w d0, $30b0(a5) */
    r->d[0] = 1u;                                                    /* 0x0977AC moveq #$1, d0 */
L_0977AE:
    r->pc = rd32(m, r->a[7]);                                        /* 0x0977AE rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x097688: sound of the service switch */
static int sub_097688(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] -= 2u;                                                   /* 0x097688 move.b #$e5, -(a7) */
    wr8(m, r->a[7], 0xE5u);
    CALL(sub_097786, 0x097786u, 0x097690u);                           /* 0x09768C bsr.w $97786.l */
    r->a[7] += 2u;                                                   /* 0x097690 addq.l #$2, a7 */
    r->a[7] -= 2u;                                                   /* 0x097692 move.b #$ff, -(a7) */
    wr8(m, r->a[7], 0xFFu);
    CALL(sub_097786, 0x097786u, 0x09769Au);                           /* 0x097696 bsr.w $97786.l */
    r->a[7] += 2u;                                                   /* 0x09769A addq.l #$2, a7 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x09769C rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_00173A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00175Au: goto L_00175A;          /* service switch for all the players */
    default: break;
    }
    if (rd16(m, r->a[5] - 0x1E6Cu) != 0u) goto L_001758;             /* 0x00173A cmpi.w #$0, -$1e6c(a5) ; 0x001740 bne.b $1758 */
    if (rd16(m, r->a[5] - 0x1E88u) >= 9u) goto L_001758;             /* 0x001742 cmpi.w #$9, -$1e88(a5) ; 0x001748 bcc.b $1758 */
    wr16(m, r->a[5] - 0x1E88u, rd16(m, r->a[5] - 0x1E88u) + 1u);     /* 0x00174A addq.w #$1, -$1e88(a5) */
    wr8(m, r->a[5] - 0x1E50u, rd8(m, r->a[5] - 0x1E50u) + 1u);       /* 0x00174E addq.b #$1, -$1e50(a5) */
    CALL(sub_097688, 0x097688u, 0x001758u);                           /* 0x001752 jsr $97688.l */
L_001758:
    r->pc = rd32(m, r->a[7]);                                        /* 0x001758 rts */
    r->a[7] += 4u;
    return 0;
L_00175A:
    if (rd16(m, r->a[5] - 0x1E6Eu) != 0u) goto L_0017BA;             /* 0x00175A cmpi.w #$0, -$1e6e(a5) ; 0x001760 bne.b $17ba */
    if (rd16(m, r->a[5] - 0x1E8Cu) >= 9u) goto L_001778;             /* 0x001762 cmpi.w #$9, -$1e8c(a5) ; 0x001768 bcc.b $1778 */
    wr16(m, r->a[5] - 0x1E8Cu, rd16(m, r->a[5] - 0x1E8Cu) + 1u);     /* 0x00176A addq.w #$1, -$1e8c(a5) */
    wr8(m, r->a[5] - 0x1E50u, rd8(m, r->a[5] - 0x1E50u) + 1u);       /* 0x00176E addq.b #$1, -$1e50(a5) */
    CALL(sub_097688, 0x097688u, 0x001778u);                           /* 0x001772 jsr $97688.l */
L_001778:
    if (rd16(m, r->a[5] - 0x1E8Au) >= 9u) goto L_00178E;             /* 0x001778 cmpi.w #$9, -$1e8a(a5) ; 0x00177E bcc.b $178e */
    wr16(m, r->a[5] - 0x1E8Au, rd16(m, r->a[5] - 0x1E8Au) + 1u);     /* 0x001780 addq.w #$1, -$1e8a(a5) */
    wr8(m, r->a[5] - 0x1E50u, rd8(m, r->a[5] - 0x1E50u) + 1u);       /* 0x001784 addq.b #$1, -$1e50(a5) */
    CALL(sub_097688, 0x097688u, 0x00178Eu);                           /* 0x001788 jsr $97688.l */
L_00178E:
    if (rd16(m, r->a[5] - 0x1E88u) >= 9u) goto L_0017A4;             /* 0x00178E cmpi.w #$9, -$1e88(a5) ; 0x001794 bcc.b $17a4 */
    wr16(m, r->a[5] - 0x1E88u, rd16(m, r->a[5] - 0x1E88u) + 1u);     /* 0x001796 addq.w #$1, -$1e88(a5) */
    wr8(m, r->a[5] - 0x1E50u, rd8(m, r->a[5] - 0x1E50u) + 1u);       /* 0x00179A addq.b #$1, -$1e50(a5) */
    CALL(sub_097688, 0x097688u, 0x0017A4u);                           /* 0x00179E jsr $97688.l */
L_0017A4:
    if (rd16(m, r->a[5] - 0x1E86u) >= 9u) goto L_0017BA;             /* 0x0017A4 cmpi.w #$9, -$1e86(a5) ; 0x0017AA bcc.b $17ba */
    wr16(m, r->a[5] - 0x1E86u, rd16(m, r->a[5] - 0x1E86u) + 1u);     /* 0x0017AC addq.w #$1, -$1e86(a5) */
    wr8(m, r->a[5] - 0x1E50u, rd8(m, r->a[5] - 0x1E50u) + 1u);       /* 0x0017B0 addq.b #$1, -$1e50(a5) */
    CALL(sub_097688, 0x097688u, 0x0017BAu);                           /* 0x0017B4 jsr $97688.l */
L_0017BA:
    r->pc = rd32(m, r->a[7]);                                        /* 0x0017BA rts */
    r->a[7] += 4u;
    return 0;
}
