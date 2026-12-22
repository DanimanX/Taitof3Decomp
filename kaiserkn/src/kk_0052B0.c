/* ROM 0x0052B0: fade the palette rows at 0x626200 to white in 0x20 steps, one per frame. */
#include "kk_auto.h"

int Kk_0052B0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x00530Au: goto L_00530A;
    default: break;
    }
    push_long(m, r, r->d[7]);                                        /* 0x0052B0 movem.l d4-d7, -(a7) */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, r->d[4]);
    r->d[7] = 0x1Fu;                                                 /* 0x0052B4 moveq #$1f, d7 */
    r->d[4] = 0xFu;                                                  /* 0x0052B6 moveq #$f, d4 */
L_0052B8:
    r->d[6] = 6u;                                                    /* 0x0052B8 moveq #$6, d6 */
    r->a[0] = 0x626200u;                                             /* 0x0052BA lea.l $626200.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x7EF8u); /* 0x0052C0 adda.w -$7ef8(a5), a0 */
    r->a[1] = r->a[0] + 0x10u;                                       /* 0x0052C4 lea.l $10(a0), a1 */
L_0052C8:
    r->a[0] = r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[4] * 2u;    /* 0x0052C8 lea.l (a0, d4.w * 2), a0 */
    r->d[5] = 0x10u;                                                 /* 0x0052CC moveq #$10, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - r->d[4]));      /* 0x0052CE sub.w d4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + r->d[5]));      /* 0x0052D0 add.w d5, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 1u));           /* 0x0052D2 subq.w #$1, d5 */
L_0052D4:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                   /* 0x0052D4 move.w (a0), d0 */
    if (r->a[0] >= r->a[1]) goto L_0052E8;                           /* 0x0052D6 cmpa.l a1, a0 ; 0x0052D8 bcc.b $52e8 */
    if ((uint16_t)r->d[0] == 0xFFFu) goto L_0052F4;                  /* 0x0052DA cmpi.w #$fff, d0 ; 0x0052DE beq.b $52f4 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x101u));       /* 0x0052E0 addi.w #$101, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                             /* 0x0052E4 move.w d0, (a0) */
    goto L_0052F4;                                                   /* 0x0052E6 bra.b $52f4 */
L_0052E8:
    if ((uint16_t)r->d[0] == 0xFFFFu) goto L_0052F4;                 /* 0x0052E8 cmpi.w #$ffff, d0 ; 0x0052EC beq.b $52f4 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x1101u));      /* 0x0052EE addi.w #$1101, d0 */
    wr16(m, r->a[0], (uint16_t)r->d[0]);                             /* 0x0052F2 move.w d0, (a0) */
L_0052F4:
    r->a[0] += 2u;                                                   /* 0x0052F4 addq.l #$2, a0 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 1u));           /* 0x0052F6 dbra d5, $52d4 */
    if ((uint16_t)r->d[5] != 0xFFFFu) goto L_0052D4;
    r->a[0] = r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[4] * 2u;    /* 0x0052FA lea.l (a0, d4.w * 2), a0 */
    r->d[6] = set_word(r->d[6], (uint16_t)(r->d[6] - 1u));           /* 0x0052FE dbra d6, $52c8 */
    if ((uint16_t)r->d[6] != 0xFFFFu) goto L_0052C8;
    push_word(m, r, 1u);                                             /* 0x005302 move.w #$1, -(a7) */
    push_long(m, r, 0x00530Au);                                      /* 0x005306 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_00530A:
    r->a[7] += 2u;                                                   /* 0x00530A addq.l #$2, a7 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));           /* 0x00530C subq.w #$1, d4 */
    if ((int16_t)r->d[4] >= 0) goto L_005312;                        /* 0x00530E bpl.b $5312 */
    r->d[4] = set_word(r->d[4], 0u);                                 /* 0x005310 clr.w d4 */
L_005312:
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));           /* 0x005312 dbra d7, $52b8 */
    if ((uint16_t)r->d[7] != 0xFFFFu) goto L_0052B8;
    r->d[4] = rd32(m, r->a[7]);                                      /* 0x005316 movem.l (a7)+, d4-d7 */
    r->a[7] += 4u;
    r->d[5] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]);                                        /* 0x00531A rts */
    r->a[7] += 4u;
    return 0;
}
