/* ROM 0x02A8A2: per-frame wait of the CPU AI: yield one frame (jsr $a86), then refresh D7/D6 (status words of A2/A3), D2 (facing-signed X distance) and D3 (Y distance); hit/stun states leave to 0x02A83C, 0x02A7C4 or 0x02A7EE. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* per-fighter AI callbacks: A2+0x104 holds the per-frame hook that each fighter's AI stored there (move.l #x, $104(a2)) */
static int callback(const f3mem_t *m, f3regs_t *r, uint32_t fn)
{
    r->pc = fn;
    switch (fn) {
    case 0x02A516u: r->d[0] = 0xFFFFFFFFu; r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u); r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0; /* 0x02A516 moveq #-1,d0 */
    case 0x02A518u: r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;   /* 0x02A518 rts */
    case 0x02B3E6u: return Kk_02B3E6(m, r);
    case 0x02B3A0u: return Kk_02B3A0(m, r);
    case 0x02C5A8u: return Kk_02C5A8(m, r);
    case 0x02DA8Au: return Kk_02DA8A(m, r);
    case 0x02EEC6u: return Kk_02EEC6(m, r);
    case 0x0302E0u:
        if (Kk_0302E0(m, r) < 0) return -1;
        if (r->pc == 0x030324u) { r->pc = rd32(m, r->a[7]); r->a[7] += 4u; } /* 0x030324 rts: Kk_0302E0 stops in front of it */
        return 0;
    case 0x031056u: return Kk_031056(m, r);
    case 0x033872u: return Kk_033872(m, r);
    case 0x036CFCu: return Kk_036CFC(m, r);
    case 0x0380E2u: return Kk_0380E2(m, r);
    case 0x0392DCu: return Kk_0392DC(m, r);
    case 0x03A7AAu: return Kk_03A7AA(m, r);
    case 0x03BB82u: return Kk_03BB82(m, r);
    case 0x02A770u: return Kk_02A770(m, r);
    default: return -1;             /* the ROM stores no other value there */
    }
}

int Kk_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x02A8BEu: goto L_02A8BE;                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02A8B6u: goto L_02A8B6;
    case 0x02A8B2u: goto L_02A8B2;
    case 0x02A8AAu: goto L_02A8AA;
    default: break;
    }
L_02A8A2:
    push_word(m, r, 1u);                                             /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x02A8AAu);                                      /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_02A8AA:
    r->a[7] += 2u;                                                   /* 0x02A8AA addq.l #$2, a7 */
    push_long(m, r, 0x02A8B2u);                                      /* 0x02A8AC jsr ([$104, a2]) */
    if (callback(m, r, rd32(m, r->a[2] + 0x104u)) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;                                /* the hook waits: the task goes on inside it */
L_02A8B2:
    CALL(Kk_02A618, 0x02A618u, 0x02A8B6u);                           /* 0x02A8B2 jsr $2a618(pc) */
L_02A8B6:
    r->d[7] = rd32(m, r->a[2]);                                      /* 0x02A8B6 move.l $0(a2), d7 */
    r->d[6] = rd32(m, r->a[3]);                                      /* 0x02A8BA move.l $0(a3), d6 */
L_02A8BE:
    if ((r->d[6] & 0x400u) != 0u) goto L_02A8CC;                     /* 0x02A8BE btst.b #$a, d6 ; 0x02A8C2 bne.b $2a8cc */
    if ((r->d[7] & 0x1000u) != 0u) { r->pc = 0x02A83Cu; return 0; }  /* 0x02A8C4 btst.b #$c, d7 ; 0x02A8C8 bne.w $2a83c */
L_02A8CC:
    if ((r->d[7] & 0x40000u) == 0u) goto L_02A8DE;                   /* 0x02A8CC btst.b #$12, d7 ; 0x02A8D0 beq.b $2a8de */
    if ((r->d[7] & 0x10000000u) != 0u) { r->pc = 0x02A7C4u; return 0; } /* 0x02A8D2 btst.b #$1c, d7 ; 0x02A8D6 bne.w $2a7c4 */
    r->pc = 0x02A7EEu; return 0;                                     /* 0x02A8DA bra.w $2a7ee */
L_02A8DE:
    r->d[2] = set_word(r->d[2], rd16(m, r->a[3] + 4u));              /* 0x02A8DE move.w $4(a3), d2 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] - rd16(m, r->a[2] + 4u))); /* 0x02A8E2 sub.w $4(a2), d2 */
    if ((rd8(m, r->a[2] + 0xCu) & 1u) == 0u) goto L_02A8F0;          /* 0x02A8E6 btst.b #$0, $c(a2) ; 0x02A8EC beq.b $2a8f0 */
    r->d[2] = set_word(r->d[2], (uint16_t)-(int32_t)r->d[2]);        /* 0x02A8EE neg.w d2 */
L_02A8F0:
    r->d[3] = set_word(r->d[3], rd16(m, r->a[3] + 8u));              /* 0x02A8F0 move.w $8(a3), d3 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - rd16(m, r->a[2] + 8u))); /* 0x02A8F4 sub.w $8(a2), d3 */
    if ((r->d[7] & 0x10u) != 0u) goto L_02A8A2;                      /* 0x02A8F8 btst.b #$4, d7 ; 0x02A8FC bne.b $2a8a2 */
    r->d[0] = 0xFFFFFFFFu;                                           /* 0x02A8FE moveq #$ff, d0 */
    r->sr = (uint16_t)((r->sr & 0xFFF0u) | 8u);                      /* its flags: a beq / bmi after the rts reads them */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A900 rts */
    r->a[7] += 4u;
    return 0;
}
