/* ROM 0x06A59C: task: fade 129 colours down by steps (0x06A63A), then 0x0055B2. ROM 0x06A5C6: fade them up by steps (0x06A670).
 * ROM 0x06A5EA: up at once (0x06A60E). Bit 5 of A5+0x67C2 is set meanwhile. */
#include "kk_auto.h"

/* dbra: decrement the low word, true while the loop goes on */
static int dbra(uint32_t *reg)
{
    *reg = set_word(*reg, (uint16_t)(*reg - 1u));
    return (uint16_t)*reg != 0xFFFFu;
}

/* jsr: push the return address, run the callee */
static int call(const f3mem_t *m, f3regs_t *r, uint32_t ret, int (*fn)(const f3mem_t *, f3regs_t *))
{
    push_long(m, r, ret);
    return fn(m, r);
}

/* move.w #frames,-(a7) ; jsr $a86.w: end of the segment, the task goes on at resume */
static int yield(const f3mem_t *m, f3regs_t *r, uint16_t frames, uint32_t resume)
{
    push_word(m, r, frames);
    push_long(m, r, resume);
    r->pc = 0x00000A86u;
    return 0;
}

/* ROM 0x000CFE: free the current task slot and leave to the scheduler. */
static int sKk_000CFE(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x0040E162u);                                 /* 0x000CFE movea.l $40e162.l, a6 */
    wr16(m, r->a[6] - 2u, 0u);                                      /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x00000A92u;                                            /* 0x000D08 bra.w $a92 */
    return 0;
}

int Kk_06A59C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x06A5B0u: goto L_06A5B0;
    case 0x06A5D6u: goto L_06A5D6;
    case 0x06A59Cu: goto L_06A59C;
    case 0x06A5AAu: goto L_06A5AA;
    case 0x06A5C6u: goto L_06A5C6;
    case 0x06A5E4u: goto L_06A5E4;
    case 0x06A5EAu: goto L_06A5EA;
    case 0x06A608u: goto L_06A608;
    case 0x06A60Eu: goto L_06A60E;
    case 0x06A63Au: goto L_06A63A;
    case 0x06A668u: goto L_06A668;
    case 0x06A670u: goto L_06A670;
    case 0x06A6A0u: goto L_06A6A0;
    default: return -1;
    }

L_06A59C:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x20u));  /* 0x06A59C bset.b #$5, $67c2(a5) */
    return yield(m, r, 0x0001u, 0x0006A5AAu);                       /* 0x06A5A2..0x06A5A6 move.w #$1, -(a7) ; jsr $a86.w */
L_06A5AA:
    r->a[7] += 2u;                                                  /* 0x06A5AA addq.l #$2, a7 */
    push_long(m, r, 0x0006A5B0u); goto L_06A63A;                    /* 0x06A5AC jsr $6a63a(pc) */
L_06A5B0:
    if (call(m, r, 0x0006A5B6u, Kk_0055B2) < 0) return -1;          /* 0x06A5B0 jsr $55b2.l */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x20u)); /* 0x06A5B6 bclr.b #$5, $67c2(a5) */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x40u)); /* 0x06A5BC bclr.b #$6, $67c2(a5) */
    return call(m, r, 0x0006A5C6u, sKk_000CFE);                     /* 0x06A5C2 jsr $cfe.w */
L_06A5C6:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x40u));  /* 0x06A5C6 bset.b #$6, $67c2(a5) */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x20u));  /* 0x06A5CC bset.b #$5, $67c2(a5) */
    push_long(m, r, 0x0006A5D6u); goto L_06A670;                    /* 0x06A5D2 jsr $6a670(pc) */
L_06A5D6:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x20u)); /* 0x06A5D6 bclr.b #$5, $67c2(a5) */
    return yield(m, r, 0x0001u, 0x0006A5E4u);                       /* 0x06A5DC..0x06A5E0 move.w #$1, -(a7) ; jsr $a86.w */
L_06A5E4:
    r->a[7] += 2u;                                                  /* 0x06A5E4 addq.l #$2, a7 */
    return call(m, r, 0x0006A5EAu, sKk_000CFE);                     /* 0x06A5E6 jsr $cfe.w */
L_06A5EA:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x40u));  /* 0x06A5EA bset.b #$6, $67c2(a5) */
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) | 0x20u));  /* 0x06A5F0 bset.b #$5, $67c2(a5) */
    push_long(m, r, 0x0006A5FAu); goto L_06A60E;                    /* 0x06A5F6 jsr $6a60e(pc) */
L_06A5FA:
    wr8(m, a5 + 0x67C2u, (uint8_t)(rd8(m, a5 + 0x67C2u) & ~0x20u)); /* 0x06A5FA bclr.b #$5, $67c2(a5) */
    return yield(m, r, 0x0001u, 0x0006A608u);                       /* 0x06A600..0x06A604 move.w #$1, -(a7) ; jsr $a86.w */
L_06A608:
    r->a[7] += 2u;                                                  /* 0x06A608 addq.l #$2, a7 */
    return call(m, r, 0x0006A60Eu, sKk_000CFE);                     /* 0x06A60A jsr $cfe.w */
L_06A60E:
    r->a[0] = 0x00626200u;                                          /* 0x06A60E lea.l $626200.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);   /* 0x06A614 adda.w -$7ef8(a5), a0 */
    r->a[0] += 128u;                                                /* 0x06A618 adda.w #$80, a0 */
    r->d[0] = set_word(r->d[0], 0x0080u);                           /* 0x06A61C move.w #$80, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0]));                  /* 0x06A620 move.w (a0), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0F00u)); /* 0x06A622 andi.w #$f00, d1 */
    if ((uint16_t)r->d[1] == 0x0F00u) goto L_06A638;                /* 0x06A626..0x06A62A cmpi.w #$f00, d1 ; beq.b $6a638 */
L_06A62C:
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) + 0x0101u)); r->a[0] += 2u; /* 0x06A62C addi.w #$101, (a0)+ */
    if (dbra(&r->d[0])) goto L_06A62C; else goto L_06A60E;          /* 0x06A630..0x06A634 dbra d0, $6a62c ; bra.w $6a60e */
L_06A638:
    goto RTS;                                                       /* 0x06A638 rts */
L_06A63A:
    r->a[0] = 0x00626200u;                                          /* 0x06A63A lea.l $626200.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);   /* 0x06A640 adda.w -$7ef8(a5), a0 */
    r->a[0] += 128u;                                                /* 0x06A644 adda.w #$80, a0 */
    r->d[0] = set_word(r->d[0], 0x0080u);                           /* 0x06A648 move.w #$80, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0]));                  /* 0x06A64C move.w (a0), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0F00u)); /* 0x06A64E andi.w #$f00, d1 */
    if ((uint16_t)r->d[1] == 0x0700u) goto L_06A66E;                /* 0x06A652..0x06A656 cmpi.w #$700, d1 ; beq.b $6a66e */
L_06A658:
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) - 0x0101u)); r->a[0] += 2u; /* 0x06A658 subi.w #$101, (a0)+ */
    if (dbra(&r->d[0])) goto L_06A658;                              /* 0x06A65C dbra d0, $6a658 */
    return yield(m, r, 0x000Au, 0x0006A668u);                       /* 0x06A660..0x06A664 move.w #$a, -(a7) ; jsr $a86.w */
L_06A668:
    r->a[7] += 2u; goto L_06A63A;                                   /* 0x06A668 addq.l #$2, a7 ; 0x06A66A bra.w $6a63a */
L_06A66E:
    goto RTS;                                                       /* 0x06A66E rts */
L_06A670:
    r->a[0] = 0x00626200u;                                          /* 0x06A670 lea.l $626200.l, a0 */
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);   /* 0x06A676 adda.w -$7ef8(a5), a0 */
    r->a[0] += 128u;                                                /* 0x06A67A adda.w #$80, a0 */
    r->d[0] = set_word(r->d[0], 0x0080u);                           /* 0x06A67E move.w #$80, d0 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[0]));                  /* 0x06A682 move.w (a0), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] & 0x0F00u)); /* 0x06A684 andi.w #$f00, d1 */
    if ((uint16_t)r->d[1] == 0x0F00u) goto L_06A638;                /* 0x06A688..0x06A68C cmpi.w #$f00, d1 ; beq.w $6a638 */
L_06A690:
    wr16(m, r->a[0], (uint16_t)(rd16(m, r->a[0]) + 0x0101u)); r->a[0] += 2u; /* 0x06A690 addi.w #$101, (a0)+ */
    if (dbra(&r->d[0])) goto L_06A690;                              /* 0x06A694 dbra d0, $6a690 */
    return yield(m, r, 0x000Au, 0x0006A6A0u);                       /* 0x06A698..0x06A69C move.w #$a, -(a7) ; jsr $a86.w */
L_06A6A0:
    r->a[7] += 2u; goto L_06A670;                                   /* 0x06A6A0 addq.l #$2, a7 ; 0x06A6A2 bra.w $6a670 */
RTS:
    r->pc = rd32(m, r->a[7]); r->a[7] += 4u;
    switch (r->pc) {                                                /* back to a caller inside this file */
    case 0x06A5B0u: goto L_06A5B0;
    case 0x06A5D6u: goto L_06A5D6;
    case 0x06A5FAu: goto L_06A5FA;
    default: return 0;
    }
}
