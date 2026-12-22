/* ROM 0x0049CA: end of a round by energy (continuation of 0x00462E): count the round for the winner (A2 winner, A3 loser), or the draw / double KO. Goes on at 0x004AD8 with D0 = energy difference (Z = game mode 4) or at 0x004C24. */
#include "kk_auto.h"

static inline uint32_t set_byte(uint32_t reg, uint8_t b) { return (reg & 0xFFFFFF00u) | b; }

/* jsr: push the return address and run the callee; when it (or a helper below it) yields
 * at 0x000A86, stop here: the task goes on later at one of the resume PCs of the switch. */
#define CALL(fn, target, ret) do { \
        push_long(m, r, ret); r->pc = (target); \
        if (fn(m, r) < 0) return -1; \
        if (r->pc == 0x000A86u) return 0; } while (0)

/* 0x096D0A: play sound: nothing while the sound is off (gate), else 0x096D1A */
static int sub_096D0A(const f3mem_t *m, f3regs_t *r)
{
    if ((int8_t)rd8(m, r->a[5] + 0x1398u) < 0) { r->pc = 0x096D1Au; return Kk_096D1A(m, r); } /* 0x096D0A tst.b $1398(a5) ; 0x096D0E bmi.b $96d1a */
    if ((rd8(m, r->a[5] + 0x3156u) & 0x40u) != 0u) { r->pc = 0x096D1Au; return Kk_096D1A(m, r); } /* 0x096D10 btst.b #$6, $3156(a5) ; 0x096D16 bne.b $96d1a */
    r->pc = rd32(m, r->a[7]);                                        /* 0x096D18 rts */
    r->a[7] += 4u;
    return 0;
}

int Kk_0049CA(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {                /* a yield (jsr $a86 inside a callee) resumes here */
    case 0x0049CEu: goto L_0049CE;
    case 0x004A2Eu: goto L_004A2E;
    case 0x004A48u: goto L_004A48;
    case 0x004A68u: goto L_004A68;
    default: break;
    }
    push_long(m, r, 0x0049CEu);                                      /* 0x0049CA jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_0049CE:
    r->a[7] += 2u;                                                   /* 0x0049CE addq.l #$2, a7 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x60u));           /* 0x0049D0 move.w $60(a2), d0 */
    if ((uint16_t)r->d[0] == rd16(m, r->a[3] + 0x60u)) goto L_0049E4; /* 0x0049D4 cmp.w $60(a3), d0 ; 0x0049D8 beq.b $49e4 */
    if ((int16_t)r->d[0] > (int16_t)rd16(m, r->a[3] + 0x60u)) goto L_004A6E; /* 0x0049DA bgt.w $4a6e */
    { uint32_t t = r->a[2]; r->a[2] = r->a[3]; r->a[3] = t; }        /* 0x0049DE exg.l a2, a3 */
    goto L_004A6E;                                                   /* 0x0049E0 bra.w $4a6e */
L_0049E4:
    if (rd8(m, r->a[5] + 0x32C0u) == 0x63u) goto L_0049F0;           /* 0x0049E4 cmpi.b #$63, $32c0(a5) ; 0x0049EA beq.b $49f0 */
    wr8(m, r->a[5] + 0x32C0u, rd8(m, r->a[5] + 0x32C0u) + 1u);       /* 0x0049EC addq.b #$1, $32c0(a5) */
L_0049F0:
    if (rd8(m, r->a[5] + 0x34C0u) == 0x63u) goto L_0049FC;           /* 0x0049F0 cmpi.b #$63, $34c0(a5) ; 0x0049F6 beq.b $49fc */
    wr8(m, r->a[5] + 0x34C0u, rd8(m, r->a[5] + 0x34C0u) + 1u);       /* 0x0049F8 addq.b #$1, $34c0(a5) */
L_0049FC:
    CALL(Kk_004FE4, 0x004FE4u, 0x004A00u);                           /* 0x0049FC jsr $4fe4(pc) */
    if ((int16_t)r->d[0] >= 0) goto L_004A34;                        /* 0x004A00 tst.w d0 ; 0x004A02 bpl.b $4a34 */
    push_word(m, r, 0x1E7u);                                         /* 0x004A04 move.w #$1e7, -(a7) */
    CALL(sub_096D0A, 0x096D0Au, 0x004A0Eu);                           /* 0x004A08 jsr $96d0a.l */
    r->a[7] += 2u;                                                   /* 0x004A0E addq.l #$2, a7 */
    push_long(m, r, 0x5462u);                                        /* 0x004A10 move.l #$5462, -(a7) */
    push_word(m, r, 3u);                                             /* 0x004A16 move.w #$3, -(a7) */
    CALL(Kk_000CDC, 0x000CDCu, 0x004A1Eu);                           /* 0x004A1A jsr $cdc.w */
    r->a[7] += 6u;                                                   /* 0x004A1E addq.l #$6, a7 */
    r->d[7] = 0u;                                                    /* 0x004A20 moveq #$0, d7 */
    CALL(Kk_004C7A, 0x004C7Au, 0x004A26u);                           /* 0x004A22 jsr $4c7a(pc) */
    push_word(m, r, 0x5Au);                                          /* 0x004A26 move.w #$5a, -(a7) */
    push_long(m, r, 0x004A2Eu);                                      /* 0x004A2A jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_004A2E:
    r->a[7] += 2u;                                                   /* 0x004A2E addq.l #$2, a7 */
    r->pc = 0x004C24u; return 0;                                     /* 0x004A30 bra.w $4c24 */
L_004A34:
    wr16(m, r->a[2] + 0x58u, 0x28u);                                 /* 0x004A34 move.w #$28, $58(a2) */
    wr16(m, r->a[3] + 0x58u, 0x28u);                                 /* 0x004A3A move.w #$28, $58(a3) */
    push_word(m, r, 0x3Cu);                                          /* 0x004A40 move.w #$3c, -(a7) */
    push_long(m, r, 0x004A48u);                                      /* 0x004A44 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_004A48:
    r->a[7] += 2u;                                                   /* 0x004A48 addq.l #$2, a7 */
    push_long(m, r, 0x5470u);                                        /* 0x004A4A move.l #$5470, -(a7) */
    push_word(m, r, 3u);                                             /* 0x004A50 move.w #$3, -(a7) */
    CALL(Kk_000CDC, 0x000CDCu, 0x004A58u);                           /* 0x004A54 jsr $cdc.w */
    r->a[7] += 6u;                                                   /* 0x004A58 addq.l #$6, a7 */
    r->d[7] = 0u;                                                    /* 0x004A5A moveq #$0, d7 */
    CALL(Kk_004C7A, 0x004C7Au, 0x004A60u);                           /* 0x004A5C jsr $4c7a(pc) */
    push_word(m, r, 0x5Au);                                          /* 0x004A60 move.w #$5a, -(a7) */
    push_long(m, r, 0x004A68u);                                      /* 0x004A64 jsr $a86.w */
    r->pc = 0x000A86u; return 0;
L_004A68:
    r->a[7] += 2u;                                                   /* 0x004A68 addq.l #$2, a7 */
    r->pc = 0x004C24u; return 0;                                     /* 0x004A6A bra.w $4c24 */
L_004A6E:
    if (rd8(m, r->a[2] + 0xF2u) == 0x63u) goto L_004A7A;             /* 0x004A6E cmpi.b #$63, $f2(a2) ; 0x004A74 beq.b $4a7a */
    wr8(m, r->a[2] + 0xF2u, rd8(m, r->a[2] + 0xF2u) + 1u);           /* 0x004A76 addq.b #$1, $f2(a2) */
L_004A7A:
    if (rd8(m, r->a[3] + 0xF3u) == 0x63u) goto L_004A86;             /* 0x004A7A cmpi.b #$63, $f3(a3) ; 0x004A80 beq.b $4a86 */
    wr8(m, r->a[3] + 0xF3u, rd8(m, r->a[3] + 0xF3u) + 1u);           /* 0x004A82 addq.b #$1, $f3(a3) */
L_004A86:
    wr32(m, r->a[5] + 0x13B4u, r->a[2]);                             /* 0x004A86 move.l a2, $13b4(a5) */
    wr32(m, r->a[5] + 0x13B8u, r->a[3]);                             /* 0x004A8A move.l a3, $13b8(a5) */
    if (rd16(m, r->a[2] + 0x60u) != 0x64u) goto L_004ACA;            /* 0x004A8E cmpi.w #$64, $60(a2) ; 0x004A94 bne.b $4aca */
    r->d[0] = set_byte(r->d[0], 0x65u);                              /* 0x004A96 move.b #$65, d0 */
    if (rd8(m, r->a[2] + 0xE9u) != 0u) goto L_004AD2;                /* 0x004A9A tst.b $e9(a2) ; 0x004A9E bne.b $4ad2 */
    push_long(m, r, 9u);                                             /* 0x004AA0 move.l #$9, -(a7) */
    push_word(m, r, 0x18u);                                          /* 0x004AA6 move.w #$18, -(a7) */
    CALL(Kk_000CDC, 0x000CDCu, 0x004AAEu);                           /* 0x004AAA jsr $cdc.w */
    r->a[7] += 6u;                                                   /* 0x004AAE addq.l #$6, a7 */
    if (rd8(m, r->a[3] + 0xE9u) == 0u) goto L_004AD2;                /* 0x004AB0 tst.b $e9(a3) ; 0x004AB4 beq.b $4ad2 */
    wr16(m, r->a[5] + 0x13BEu, rd16(m, r->a[5] + 0x13BEu) + 1u);     /* 0x004AB6 addq.w #$1, $13be(a5) */
    if ((int16_t)rd16(m, r->a[5] + 0x13BEu) <= 0x1F) goto L_004AD2;  /* 0x004ABA cmpi.w #$1f, $13be(a5) ; 0x004AC0 ble.b $4ad2 */
    wr16(m, r->a[5] + 0x13BEu, 0x1Fu);                               /* 0x004AC2 move.w #$1f, $13be(a5) */
    goto L_004AD2;                                                   /* 0x004AC8 bra.b $4ad2 */
L_004ACA:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x60u));           /* 0x004ACA move.w $60(a2), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - rd16(m, r->a[3] + 0x60u))); /* 0x004ACE sub.w $60(a3), d0 */
L_004AD2:
    r->sr = rd16(m, r->a[5] + 0x13A4u) == 4u ? (r->sr | 4u) : (r->sr & ~4u); /* 0x004AD2 cmpi.w #$4, $13a4(a5) */
    r->pc = 0x004AD8u; return 0;                                     /* goes on in kk_004AD8.c (bne first) */
}
