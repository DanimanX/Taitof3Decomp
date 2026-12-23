/* ROM 0x02A70C: unused CPU step that plays the fighter from the pad: wait a frame, then put the wanted distance 0x64 and the walk word of the table 0x02A6EC (pad direction, mirrored by the side) in $58(a2); every rts comes back to 0x02A70C. Only the pea inside it names it: the game never gets there; captured by injecting the PC. */
#include "kk_auto.h"

/* go on at another ROM address (branch out of this piece, or a jsr whose return address is already pushed) */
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

/* jsr: push the return address and run the callee; when it yields at 0x000A86, stop here:
 * the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

int Kk_02A70C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02A714u: goto L_02A714;
    case 0x02A72Eu: goto L_02A72E;
    default: goto L_02A70C;
    }
L_02A70C:
    r->d[1] = rd32(m, r->a[7]);                                         /* 0x02A70C movem.l (a7)+, d1/a0-a1 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[1] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02A714u);                              /* 0x02A710 jsr $2a8a2(pc) */
L_02A714:
    if (rd8(m, r->a[2] + 0x112u) == 0u) goto L_02A76E;                  /* 0x02A714 tst.b $112(a2) ; 0x02A718 beq.w $2a76e */
    wr16(m, r->a[2] + 0x66u, 0xFFFFu);                                  /* 0x02A71C move.w #$ffff, $66(a2) */
    if (rd8(m, r->a[2] + 0x113u) == 0u) goto L_02A72E;                  /* 0x02A722 tst.b $113(a2) ; 0x02A726 beq.w $2a72e */
    CALL(Kk_02A770, 0x02A770u, 0x02A72Eu);                              /* 0x02A72A jsr $2a770(pc) */
L_02A72E:
    r->a[7] -= 12u;                                                     /* 0x02A72E movem.l d1/a0-a1, -(a7) */
    wr32(m, r->a[7], r->d[1]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    wr32(m, r->a[7] + 8u, r->a[1]);
    push_long(m, r, 0x02A70Cu);                                         /* 0x02A732 pea.l $2a70c(pc) */
    wr16(m, r->a[2] + 0x60u, 0x64u);                                    /* 0x02A736 move.w #$64, $60(a2) */
    wr16(m, r->a[2] + 0x58u, 0u);                                       /* 0x02A73C clr.w $58(a2) */
    CALL(Kk_02A5A2, 0x02A5A2u, 0x02A744u);                              /* 0x02A740 jsr $2a5a2(pc) */
    r->d[1] = r->d[0];                                                  /* 0x02A744 move.l d0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 0xFu));            /* 0x02A746 andi.w #$f, d1 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) != 0u) goto L_02A756;             /* 0x02A74A btst.b #$0, $c(a2) ; 0x02A750 bne.b $2a756 */
    r->d[1] ^= 0xCu;                                                    /* 0x02A752 eori.w #$c, d1 */
L_02A756:
    r->d[0] = set_word(r->d[0], rd16(m, 0x02A6ECu + (r->d[1] & 0xFFFFu)));/* 0x02A756 move.w $2a6ec(pc, d1.w), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, 0x02A6ECu + (r->d[1] & 0xFFFFu) * 2u));/* 0x02A75A move.w $2a6ec(pc, d1.w * 2), d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 3u));              /* 0x02A760 andi.w #$3, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));              /* 0x02A764 subq.w #$1, d1 */
    if ((uint16_t)r->d[1] == 0u) return leave(r, 0x02AA3Cu);            /* 0x02A766 beq.w $2aa3c */
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                        /* 0x02A76A move.w d0, $58(a2) */
L_02A76E:
    return rts(m, r);                                                   /* 0x02A76E rts */
}
