/* ROM 0x009D08: palette viewer of the test menu: add or subtract 1 from the selected part of the selected colour in the palette RAM. */
#include "kk_auto.h"

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x009D94: split the palette word D0 into its red, green, blue (5 bits) and low bit parts at A5+0x27E4 */
static int sub_009D94(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                  /* 0x009D94 move.w d0, d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);                  /* 0x009D96 move.w d0, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[0]);                  /* 0x009D98 move.w d0, d3 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xF008u));      /* 0x009D9A andi.w #$f008, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] & 0xF04u));       /* 0x009D9E andi.w #$f04, d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] & 0xF2u));        /* 0x009DA2 andi.w #$f2, d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] & 1u));           /* 0x009DA6 andi.w #$1, d3 */
    r->sr = (r->d[0] & 0x8u) != 0u ? r->sr & ~4u : r->sr | 4u;       /* 0x009DAA bclr.b #$3, d0 */
    r->d[0] = r->d[0] & ~0x8u;
    if ((r->sr & 4u) != 0u) goto L_009DB4;                           /* 0x009DAE beq.b $9db4 */
    r->d[0] = r->d[0] | 0x800u;                                      /* 0x009DB0 bset.b #$b, d0 */
L_009DB4:
    r->sr = (r->d[1] & 0x4u) != 0u ? r->sr & ~4u : r->sr | 4u;       /* 0x009DB4 bclr.b #$2, d1 */
    r->d[1] = r->d[1] & ~0x4u;
    if ((r->sr & 4u) != 0u) goto L_009DBE;                           /* 0x009DB8 beq.b $9dbe */
    r->d[1] = r->d[1] | 0x80u;                                       /* 0x009DBA bset.b #$7, d1 */
L_009DBE:
    r->sr = (r->d[2] & 0x2u) != 0u ? r->sr & ~4u : r->sr | 4u;       /* 0x009DBE bclr.b #$1, d2 */
    r->d[2] = r->d[2] & ~0x2u;
    if ((r->sr & 4u) != 0u) goto L_009DC8;                           /* 0x009DC2 beq.b $9dc8 */
    r->d[2] = r->d[2] | 0x8u;                                        /* 0x009DC4 bset.b #$3, d2 */
L_009DC8:
    r->d[0] = set_word(r->d[0], (uint16_t)(((uint16_t)r->d[0] << 5) | ((uint16_t)r->d[0] >> 11))); /* 0x009DC8 rol.w #$5, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] >> 7)); /* 0x009DCA lsr.w #$7, d1 */
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] >> 3)); /* 0x009DCC lsr.w #$3, d2 */
    wr16(m, r->a[5] + 0x27E4u, (uint16_t)r->d[0]);                   /* 0x009DCE move.w d0, $27e4(a5) */
    wr16(m, r->a[5] + 0x27E6u, (uint16_t)r->d[1]);                   /* 0x009DD2 move.w d1, $27e6(a5) */
    wr16(m, r->a[5] + 0x27E8u, (uint16_t)r->d[2]);                   /* 0x009DD6 move.w d2, $27e8(a5) */
    wr16(m, r->a[5] + 0x27EAu, (uint16_t)r->d[3]);                   /* 0x009DDA move.w d3, $27ea(a5) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x009DDE rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x009D64: add 1 to the selected colour part */
static int sub_009D64(const f3mem_t *m, f3regs_t *r)
{
    r->d[7] = set_word(r->d[7], rd16(m, r->a[5] + 0x27FCu));         /* 0x009D64 move.w $27fc(a5), d7 */
    r->a[0] = r->a[5] + 0x27E4u;                                     /* 0x009D68 lea.l $27e4(a5), a0 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + r->d[7]));      /* 0x009D6C add.w d7, d7 */
    wr16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[7], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[7]) + 1u); /* 0x009D6E addi.w #$1, (a0, d7.w) */
    wr16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[7], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[7]) & 0x1Fu); /* 0x009D74 andi.w #$1f, (a0, d7.w) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x009D7A rts */
    r->a[7] += 4u;
    return 0;
}

/* 0x009D7C: subtract 1 from the selected colour part */
static int sub_009D7C(const f3mem_t *m, f3regs_t *r)
{
    r->d[7] = set_word(r->d[7], rd16(m, r->a[5] + 0x27FCu));         /* 0x009D7C move.w $27fc(a5), d7 */
    r->a[0] = r->a[5] + 0x27E4u;                                     /* 0x009D80 lea.l $27e4(a5), a0 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + r->d[7]));      /* 0x009D84 add.w d7, d7 */
    wr16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[7], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[7]) - 1u); /* 0x009D86 subi.w #$1, (a0, d7.w) */
    wr16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[7], rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)r->d[7]) & 0x1Fu); /* 0x009D8C andi.w #$1f, (a0, d7.w) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x009D92 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_009D08(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = 0x440000u;                                             /* 0x009D08 lea.l $440000.l, a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x27F4u));         /* 0x009D0E move.w $27f4(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] << 6));           /* 0x009D12 lsl.w #$6, d0 */
    r->a[1] = r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[0];         /* 0x009D14 lea.l (a1, d0.w), a1 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x27F8u));         /* 0x009D18 move.w $27f8(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x009D1C add.w d0, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));      /* 0x009D1E add.w d0, d0 */
    r->a[1] = r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[0];         /* 0x009D20 lea.l (a1, d0.w), a1 */
    r->d[0] = rd32(m, r->a[1]);                                      /* 0x009D24 move.l (a1), d0 */
    CALL(Kk_00A04C, 0x00A04Cu, 0x009D2Au);                           /* 0x009D26 jsr $a04c(pc) */
    CALL(sub_009D94, 0x009D94u, 0x009D2Eu);                           /* 0x009D2A jsr $9d94(pc) */
    if ((rd8(m, r->a[5] + 0x3019u) & 1u) != 0u) goto L_009D3A;       /* 0x009D2E btst.b #$0, $3019(a5) ; 0x009D34 bne.b $9d3a */
    CALL(sub_009D64, 0x009D64u, 0x009D3Au);                           /* 0x009D36 jsr $9d64(pc) */
L_009D3A:
    if ((rd8(m, r->a[5] + 0x3019u) & 2u) != 0u) goto L_009D46;       /* 0x009D3A btst.b #$1, $3019(a5) ; 0x009D40 bne.b $9d46 */
    CALL(sub_009D7C, 0x009D7Cu, 0x009D46u);                           /* 0x009D42 jsr $9d7c(pc) */
L_009D46:
    wr16(m, r->a[5] + 0x27ECu, rd16(m, r->a[5] + 0x27E4u));          /* 0x009D46 move.w $27e4(a5), $27ec(a5) */
    wr16(m, r->a[5] + 0x27EEu, rd16(m, r->a[5] + 0x27E6u));          /* 0x009D4C move.w $27e6(a5), $27ee(a5) */
    wr16(m, r->a[5] + 0x27F0u, rd16(m, r->a[5] + 0x27E8u));          /* 0x009D52 move.w $27e8(a5), $27f0(a5) */
    CALL(Kk_009DE0, 0x009DE0u, 0x009D5Cu);                           /* 0x009D58 jsr $9de0(pc) */
    CALL(Kk_00A00C, 0x00A00Cu, 0x009D60u);                           /* 0x009D5C jsr $a00c(pc) */
    wr32(m, r->a[1], r->d[0]);                                       /* 0x009D60 move.l d0, (a1) */
    r->pc = rd32(m, r->a[7]);                                        /* 0x009D62 rts */
    r->a[7] += 4u;
    return 0;
}
