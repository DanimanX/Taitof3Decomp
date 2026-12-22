/* ROM 0x02AB66: walk (command 2, or 1 from 0x02AB70) for D0.w frames; D0 = -1 when the time is over, 0 when a status bit or the range callback A2+0x100 stops it. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* per-fighter AI callbacks (A2+0x100 range check, A2+0x104 per-frame hook) */
static int callback(const f3mem_t *m, f3regs_t *r, uint32_t fn)
{
    r->pc = fn;
    switch (fn) {
    case 0x02A516u: r->d[0] = 0xFFFFFFFFu; r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0; /* 0x02A516 moveq #-1,d0 */
    case 0x02A518u: r->pc = rd32(m, r->a[7]); r->a[7] += 4u; return 0;   /* 0x02A518 rts */
    case 0x02B3E6u: return Kk_02B3E6(m, r);
    case 0x02B3A0u: return Kk_02B3A0(m, r);
    default: return -1;
    }
}

int Kk_02AB66(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x02AB7Cu: goto L_02AB7C;
    case 0x02AB70u: goto L_02AB70;
    default: break;
    }
    wr16(m, r->a[2] + 0x58u, 2u);                                    /* 0x02AB66 move.w #$2, $58(a2) */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                  /* 0x02AB6C move.w d0, d1 */
    goto L_02AB78;                                                   /* 0x02AB6E bra.b $2ab78 */
L_02AB70:                                                            /* entry of the walk with command 1 */
    wr16(m, r->a[2] + 0x58u, 1u);                                    /* 0x02AB70 move.w #$1, $58(a2) */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                  /* 0x02AB76 move.w d0, d1 */
L_02AB78:
    CALL(Kk_02A8A2, 0x02A8A2u, 0x02AB7Cu);                           /* 0x02AB78 jsr $2a8a2(pc) */
L_02AB7C:
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));           /* 0x02AB7C subq.w #$1, d1 */
    if ((uint16_t)r->d[1] == 0u) goto L_02A516;                      /* 0x02AB7E beq.w $2a516 */
    if ((r->d[7] & 0x30000u) != 0u) goto L_02A500;                   /* 0x02AB82 bftst d7{14:2} ; 0x02AB86 bne.w $2a500 */
    if ((int16_t)r->d[2] < 0) { r->pc = 0x02AB9Cu; return 0; }       /* 0x02AB8A tst.w d2 ; 0x02AB8C bmi.w $2ab9c */
    push_long(m, r, 0x02AB96u);                                      /* 0x02AB90 jsr ([$100, a2]) */
    if (callback(m, r, rd32(m, r->a[2] + 0x100u)) < 0) return -1;
    if (r->d[0] == 0u) goto L_02A500;                                /* 0x02AB96 beq.w $2a500 */
    r->pc = 0x02AB9Au; return 0;
L_02A500:
    r->d[0] = 0u;                                                    /* 0x02A500 moveq #$0, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A502 rts */
    r->a[7] += 4u;
    return 0;
L_02A516:
    r->d[0] = 0xFFFFFFFFu;                                           /* 0x02A516 moveq #$ff, d0 */
    r->pc = rd32(m, r->a[7]);                                        /* 0x02A518 rts */
    r->a[7] += 4u;
    return 0;
}
