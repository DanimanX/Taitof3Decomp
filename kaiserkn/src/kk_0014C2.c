/* ROM 0x0014C2, 0x00154C, 0x0015EA: once per frame: coin switches, service switches, coin counters and lock-out coils. One entry for
 * each cabinet type: 4 coin slots with a credit counter each, 2 x 2 slots with 2 counters, 2 slots with 1 counter. */
#include "kk_auto.h"
int Kk_0016AA(const f3mem_t *m, f3regs_t *r);
int Kk_00173A(const f3mem_t *m, f3regs_t *r);
int Kk_001854(const f3mem_t *m, f3regs_t *r);
int Kk_00190E(const f3mem_t *m, f3regs_t *r);
int Kk_001954(const f3mem_t *m, f3regs_t *r);

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x0018EC: lock-out coil of coin slots 1 and 2: on while the credits (A2) are below 9 */
static int sub_0018EC(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[2]) < 9u) goto L_001900;                        /* 0x0018EC cmpi.w #$9, (a2) ; 0x0018F0 bcs.b $1900 */
    wr8(m, r->a[5] - 0x1E7Au, rd8(m, r->a[5] - 0x1E7Au) & 0xFEu);    /* 0x0018F2 bclr.b #$0, -$1e7a(a5) */
    wr8(m, r->a[5] - 0x1E7Au, rd8(m, r->a[5] - 0x1E7Au) & 0xFDu);    /* 0x0018F8 bclr.b #$1, -$1e7a(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0018FE rts */
    r->a[7] += 4u;
    return 0;
L_001900:
    wr8(m, r->a[5] - 0x1E7Au, rd8(m, r->a[5] - 0x1E7Au) | 0x01u);    /* 0x001900 bset.b #$0, -$1e7a(a5) */
    wr8(m, r->a[5] - 0x1E7Au, rd8(m, r->a[5] - 0x1E7Au) | 0x02u);    /* 0x001906 bset.b #$1, -$1e7a(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00190C rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_0014C2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00154Cu: goto L_00154C;          /* other coin modes */
    case 0x0015EAu: goto L_0015EA;          /* other coin modes */
    default: break;
    }
    r->a[2] = r->a[5] - 0x1E8Cu;                                     /* 0x0014C2 lea.l -$1e8c(a5), a2 */
    r->a[3] = r->a[5] - 0x1E68u;                                     /* 0x0014C6 lea.l -$1e68(a5), a3 */
    r->a[4] = r->a[5] - 0x1E84u;                                     /* 0x0014CA lea.l -$1e84(a5), a4 */
    CALL(Kk_00163A, 0x00163Au, 0x0014D2u);                           /* 0x0014CE jsr $163a(pc) */
    r->a[2] = r->a[5] - 0x1E8Au;                                     /* 0x0014D2 lea.l -$1e8a(a5), a2 */
    r->a[3] = r->a[5] - 0x1E66u;                                     /* 0x0014D6 lea.l -$1e66(a5), a3 */
    r->a[4] = r->a[5] - 0x1E84u;                                     /* 0x0014DA lea.l -$1e84(a5), a4 */
    CALL(Kk_001672, 0x001672u, 0x0014E2u);                           /* 0x0014DE jsr $1672(pc) */
    r->a[2] = r->a[5] - 0x1E88u;                                     /* 0x0014E2 lea.l -$1e88(a5), a2 */
    r->a[3] = r->a[5] - 0x1E64u;                                     /* 0x0014E6 lea.l -$1e64(a5), a3 */
    r->a[4] = r->a[5] - 0x1E84u;                                     /* 0x0014EA lea.l -$1e84(a5), a4 */
    CALL(Kk_0016AA, 0x0016AAu, 0x0014F2u);                           /* 0x0014EE jsr $16aa(pc) */
    r->a[2] = r->a[5] - 0x1E86u;                                     /* 0x0014F2 lea.l -$1e86(a5), a2 */
    r->a[3] = r->a[5] - 0x1E62u;                                     /* 0x0014F6 lea.l -$1e62(a5), a3 */
    r->a[4] = r->a[5] - 0x1E84u;                                     /* 0x0014FA lea.l -$1e84(a5), a4 */
    CALL(Kk_0016E2, 0x0016E2u, 0x001502u);                           /* 0x0014FE jsr $16e2(pc) */
    CALL(Kk_00173A, 0x00175Au, 0x001506u);                           /* 0x001502 jsr $175a(pc) */
    r->d[0] = set_byte(r->d[0], (uint8_t)(rd8(m, r->a[5] - 0x1E5Cu))); /* 0x001506 move.b -$1e5c(a5), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] + rd8(m, r->a[5] - 0x1E5Bu))); /* 0x00150A add.b -$1e5b(a5), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] + rd8(m, r->a[5] - 0x1E5Au))); /* 0x00150E add.b -$1e5a(a5), d0 */
    r->d[0] = set_byte(r->d[0], (uint8_t)(r->d[0] + rd8(m, r->a[5] - 0x1E59u))); /* 0x001512 add.b -$1e59(a5), d0 */
    wr8(m, r->a[5] - 0x1E5Cu, (uint8_t)r->d[0]);                     /* 0x001516 move.b d0, -$1e5c(a5) */
    wr8(m, r->a[5] - 0x1E5Bu, 0u);                                   /* 0x00151A clr.b -$1e5b(a5) */
    wr8(m, r->a[5] - 0x1E5Au, 0u);                                   /* 0x00151E clr.b -$1e5a(a5) */
    wr8(m, r->a[5] - 0x1E59u, 0u);                                   /* 0x001522 clr.b -$1e59(a5) */
    CALL(Kk_0017BC, 0x0017BCu, 0x00152Au);                           /* 0x001526 jsr $17bc(pc) */
    r->a[2] = r->a[5] - 0x1E8Cu;                                     /* 0x00152A lea.l -$1e8c(a5), a2 */
    CALL(Kk_001954, 0x001954u, 0x001532u);                           /* 0x00152E jsr $1954(pc) */
    r->a[2] = r->a[5] - 0x1E8Au;                                     /* 0x001532 lea.l -$1e8a(a5), a2 */
    CALL(Kk_001954, 0x00196Au, 0x00153Au);                           /* 0x001536 jsr $196a(pc) */
    r->a[2] = r->a[5] - 0x1E88u;                                     /* 0x00153A lea.l -$1e88(a5), a2 */
    CALL(Kk_001954, 0x001980u, 0x001542u);                           /* 0x00153E jsr $1980(pc) */
    r->a[2] = r->a[5] - 0x1E86u;                                     /* 0x001542 lea.l -$1e86(a5), a2 */
    CALL(Kk_001954, 0x001996u, 0x00154Au);                           /* 0x001546 jsr $1996(pc) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x00154A rts */
    r->a[7] += 4u;
    return 0;
L_00154C:
    r->a[2] = r->a[5] - 0x1E8Cu;                                     /* 0x00154C lea.l -$1e8c(a5), a2 */
    r->a[3] = r->a[5] - 0x1E68u;                                     /* 0x001550 lea.l -$1e68(a5), a3 */
    r->a[4] = r->a[5] - 0x1E84u;                                     /* 0x001554 lea.l -$1e84(a5), a4 */
    CALL(Kk_00163A, 0x00163Au, 0x00155Cu);                           /* 0x001558 jsr $163a(pc) */
    if (rd16(m, r->a[5] - 0x1E48u) == 2u) goto L_001576;             /* 0x00155C cmpi.w #$2, -$1e48(a5) ; 0x001562 beq.b $1576 */
    r->a[2] = r->a[5] - 0x1E8Cu;                                     /* 0x001564 lea.l -$1e8c(a5), a2 */
    r->a[3] = r->a[5] - 0x1E66u;                                     /* 0x001568 lea.l -$1e66(a5), a3 */
    r->a[4] = r->a[5] - 0x1E80u;                                     /* 0x00156C lea.l -$1e80(a5), a4 */
    CALL(Kk_001672, 0x001672u, 0x001574u);                           /* 0x001570 jsr $1672(pc) */
    goto L_001586;                                                   /* 0x001574 bra.b $1586 */
L_001576:
    r->a[2] = r->a[5] - 0x1E8Cu;                                     /* 0x001576 lea.l -$1e8c(a5), a2 */
    r->a[3] = r->a[5] - 0x1E68u;                                     /* 0x00157A lea.l -$1e68(a5), a3 */
    r->a[4] = r->a[5] - 0x1E84u;                                     /* 0x00157E lea.l -$1e84(a5), a4 */
    CALL(Kk_001672, 0x001672u, 0x001586u);                           /* 0x001582 jsr $1672(pc) */
L_001586:
    r->a[2] = r->a[5] - 0x1E88u;                                     /* 0x001586 lea.l -$1e88(a5), a2 */
    r->a[3] = r->a[5] - 0x1E64u;                                     /* 0x00158A lea.l -$1e64(a5), a3 */
    r->a[4] = r->a[5] - 0x1E84u;                                     /* 0x00158E lea.l -$1e84(a5), a4 */
    CALL(Kk_0016AA, 0x0016AAu, 0x001596u);                           /* 0x001592 jsr $16aa(pc) */
    if (rd16(m, r->a[5] - 0x1E48u) == 2u) goto L_0015B0;             /* 0x001596 cmpi.w #$2, -$1e48(a5) ; 0x00159C beq.b $15b0 */
    r->a[2] = r->a[5] - 0x1E88u;                                     /* 0x00159E lea.l -$1e88(a5), a2 */
    r->a[3] = r->a[5] - 0x1E62u;                                     /* 0x0015A2 lea.l -$1e62(a5), a3 */
    r->a[4] = r->a[5] - 0x1E80u;                                     /* 0x0015A6 lea.l -$1e80(a5), a4 */
    CALL(Kk_0016E2, 0x0016E2u, 0x0015AEu);                           /* 0x0015AA jsr $16e2(pc) */
    goto L_0015C0;                                                   /* 0x0015AE bra.b $15c0 */
L_0015B0:
    r->a[2] = r->a[5] - 0x1E88u;                                     /* 0x0015B0 lea.l -$1e88(a5), a2 */
    r->a[3] = r->a[5] - 0x1E64u;                                     /* 0x0015B4 lea.l -$1e64(a5), a3 */
    r->a[4] = r->a[5] - 0x1E84u;                                     /* 0x0015B8 lea.l -$1e84(a5), a4 */
    CALL(Kk_0016E2, 0x0016E2u, 0x0015C0u);                           /* 0x0015BC jsr $16e2(pc) */
L_0015C0:
    CALL(Kk_00171A, 0x00171Au, 0x0015C4u);                           /* 0x0015C0 jsr $171a(pc) */
    CALL(Kk_00173A, 0x00173Au, 0x0015C8u);                           /* 0x0015C4 jsr $173a(pc) */
    CALL(Kk_0017BC, 0x0017BCu, 0x0015CCu);                           /* 0x0015C8 jsr $17bc(pc) */
    CALL(Kk_001808, 0x001808u, 0x0015D0u);                           /* 0x0015CC jsr $1808(pc) */
    CALL(Kk_001854, 0x001854u, 0x0015D4u);                           /* 0x0015D0 jsr $1854(pc) */
    CALL(Kk_001854, 0x0018A0u, 0x0015D8u);                           /* 0x0015D4 jsr $18a0(pc) */
    r->a[2] = r->a[5] - 0x1E8Cu;                                     /* 0x0015D8 lea.l -$1e8c(a5), a2 */
    CALL(sub_0018EC, 0x0018ECu, 0x0015E0u);                           /* 0x0015DC jsr $18ec(pc) */
    r->a[2] = r->a[5] - 0x1E88u;                                     /* 0x0015E0 lea.l -$1e88(a5), a2 */
    CALL(Kk_00190E, 0x00190Eu, 0x0015E8u);                           /* 0x0015E4 jsr $190e(pc) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x0015E8 rts */
    r->a[7] += 4u;
    return 0;
L_0015EA:
    r->a[2] = r->a[5] - 0x1E8Cu;                                     /* 0x0015EA lea.l -$1e8c(a5), a2 */
    r->a[3] = r->a[5] - 0x1E68u;                                     /* 0x0015EE lea.l -$1e68(a5), a3 */
    r->a[4] = r->a[5] - 0x1E84u;                                     /* 0x0015F2 lea.l -$1e84(a5), a4 */
    CALL(Kk_00163A, 0x00163Au, 0x0015FAu);                           /* 0x0015F6 jsr $163a(pc) */
    if (rd16(m, r->a[5] - 0x1E48u) == 2u) goto L_001614;             /* 0x0015FA cmpi.w #$2, -$1e48(a5) ; 0x001600 beq.b $1614 */
    r->a[2] = r->a[5] - 0x1E8Cu;                                     /* 0x001602 lea.l -$1e8c(a5), a2 */
    r->a[3] = r->a[5] - 0x1E66u;                                     /* 0x001606 lea.l -$1e66(a5), a3 */
    r->a[4] = r->a[5] - 0x1E80u;                                     /* 0x00160A lea.l -$1e80(a5), a4 */
    CALL(Kk_001672, 0x001672u, 0x001612u);                           /* 0x00160E jsr $1672(pc) */
    goto L_001624;                                                   /* 0x001612 bra.b $1624 */
L_001614:
    r->a[2] = r->a[5] - 0x1E8Cu;                                     /* 0x001614 lea.l -$1e8c(a5), a2 */
    r->a[3] = r->a[5] - 0x1E68u;                                     /* 0x001618 lea.l -$1e68(a5), a3 */
    r->a[4] = r->a[5] - 0x1E84u;                                     /* 0x00161C lea.l -$1e84(a5), a4 */
    CALL(Kk_001672, 0x001672u, 0x001624u);                           /* 0x001620 jsr $1672(pc) */
L_001624:
    CALL(Kk_00171A, 0x00171Au, 0x001628u);                           /* 0x001624 jsr $171a(pc) */
    CALL(Kk_0017BC, 0x0017BCu, 0x00162Cu);                           /* 0x001628 jsr $17bc(pc) */
    CALL(Kk_001808, 0x001808u, 0x001630u);                           /* 0x00162C jsr $1808(pc) */
    r->a[2] = r->a[5] - 0x1E8Cu;                                     /* 0x001630 lea.l -$1e8c(a5), a2 */
    CALL(sub_0018EC, 0x0018ECu, 0x001638u);                           /* 0x001634 jsr $18ec(pc) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x001638 rts */
    r->a[7] += 4u;
    return 0;
}
