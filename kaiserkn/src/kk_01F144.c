/* ROM 0x01F144: effect task of the fighter A2: when it shows tile 0xADF, an object falls from its position to the floor on the side of the camera
 * (tile script 0x01F0DA), then plays sound 0xAA and the end script 0x01F0FE. */
#include "kk_auto.h"

/* DATA 0x01F0DA-0x01F0FD: tile script in the air (lea at 01F198), ends with a jump back to its start */
/* DATA 0x01F0FE-0x01F111: tile script on the floor (lea at 01F1D6), ends with 0 */

int Kk_01F144(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0001F144u: goto L_01F144;
    case 0x0001F18Eu: goto L_01F18E;
    case 0x0001F19Eu: goto L_01F19E;
    case 0x0001F1E0u: goto L_01F1E0;
    default: return -1;
    }

L_01F144:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x01F144 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[2] + 0x4u);                                 /* 0x01F146 move.l $4(a2), d2 */
    r->d[3] = rd32(m, r->a[2] + 0x8u);                                 /* 0x01F14A move.l $8(a2), d3 */
    r->d[3] += 0x00680000u;                                            /* 0x01F14E addi.l #$680000, d3 */
    r->d[4] = 0x5Fu;                                                   /* 0x01F154 moveq #$5f, d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0x12u));             /* 0x01F156 move.w $12(a2), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] | rd16(m, r->a[2] + 0xCu))); /* 0x01F15A or.w $c(a2), d5 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x615Eu));                /* 0x01F15E move.w $615e(a5), d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 0x00A0u)); /* 0x01F162 addi.w #$a0, d1 */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                       /* 0x01F166 swap d1 */
    r->d[1] = set_word(r->d[1], 0u);                                   /* 0x01F168 clr.w d1 */
    r->d[0] = 0u;                                                      /* 0x01F16A moveq #$0, d0 */
    push_long(m, r, 0x0001F170u);                                      /* 0x01F16C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] += r->d[0];                                                /* 0x01F170 add.l d0, d0 */
    r->d[0] += 0x00004000u;                                            /* 0x01F172 addi.l #$4000, d0 */
    if ((int32_t)r->d[2] <= (int32_t)r->d[1]) goto L_01F17E;           /* 0x01F178..0x01F17A cmp.l d1, d2 ; ble.b $1f17e */
    r->d[0] = (uint32_t)(0u - r->d[0]);                                /* 0x01F17C neg.l d0 */
L_01F17E:
    r->a[4] = r->d[0];                                                 /* 0x01F17E movea.l d0, a4 */
    r->a[3] = 0x00080000u;                                             /* 0x01F180 lea.l $80000.l, a3 */
L_01F186:
    push_word(m, r, 0x0001u);                                          /* 0x01F186 move.w #$1, -(a7) */
    push_long(m, r, 0x0001F18Eu);                                      /* 0x01F18A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_01F18E:
    r->a[7] += 2u;                                                     /* 0x01F18E addq.l #$2, a7 */
    if (rd16(m, r->a[2] + 0x18u) != 0x0ADFu) goto L_01F186;            /* 0x01F190..0x01F196 cmpi.w #$adf, $18(a2) ; bne.b $1f186 */
    r->a[6] = 0x0001F0DAu;                                             /* 0x01F198 lea.l $1f0da(pc), a6 */
    r->d[6] = rd32(m, r->a[6]);                                        /* 0x01F19C move.l (a6)+, d6 */
    r->a[6] += 4u;
L_01F19E:
    push_long(m, r, 0x0001F19Eu);                                      /* 0x01F19E pea.l $1f19e(pc) */
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) { r->pc = 0x0001F126u; return Kk_01F126(m, r); } /* 0x01F1A2..0x01F1A8 btst.b #$0, $13a9(a5) ; bne.w $1f126 */
    r->a[3] -= 0x4000u;                                                /* 0x01F1AC lea.l -$4000(a3), a3 */
    r->d[2] += r->a[4];                                                /* 0x01F1B0 add.l a4, d2 */
    {                                                                  /* 0x01F1B2..0x01F1B4 add.l a3, d3 ; ble.w $1f1c0 (signed sum) */
        const int64_t y = (int64_t)(int32_t)r->d[3] + (int32_t)r->a[3];
        r->d[3] += r->a[3];
        if (y <= 0) goto L_01F1C0;
    }
    push_long(m, r, 0x0001F1BCu);                                      /* 0x01F1B8 jsr $1f112(pc) */
    if (Kk_01F112(m, r) < 0) return -1;
    { r->pc = 0x0001F126u; return Kk_01F126(m, r); }                   /* 0x01F1BC bra.w $1f126 */
L_01F1C0:
    push_long(m, r, r->d[0]);                                          /* 0x01F1C0 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00AAu);                              /* 0x01F1C4 move.w #$aa, d0 */
    push_long(m, r, 0x0001F1CEu);                                      /* 0x01F1C8 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x01F1CE movem.l (a7)+, d0 */
    r->a[7] -= 4u;                                                     /* 0x01F1D2 subq.l #$4, a7 */
    r->d[3] = 0u;                                                      /* 0x01F1D4 clr.l d3 */
    r->a[6] = 0x0001F0FEu;                                             /* 0x01F1D6 lea.l $1f0fe(pc), a6 */
    r->d[6] = rd32(m, r->a[6]);                                        /* 0x01F1DA move.l (a6)+, d6 */
    r->a[6] += 4u;
    push_long(m, r, 0x0001F1E0u);                                      /* 0x01F1DC jsr $1f126(pc) */
    r->pc = 0x0001F126u;
    if (Kk_01F126(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;
L_01F1E0:
    push_long(m, r, 0x0001F1E0u);                                      /* 0x01F1E0 pea.l $1f1e0(pc) */
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) { r->pc = 0x0001F126u; return Kk_01F126(m, r); } /* 0x01F1E4..0x01F1EA btst.b #$0, $13a9(a5) ; bne.w $1f126 */
    push_long(m, r, 0x0001F1F2u);                                      /* 0x01F1EE jsr $1f112(pc) */
    if (Kk_01F112(m, r) < 0) return -1;
    if (r->d[6] != 0u) { r->pc = 0x01F126u; return Kk_01F126(m, r); }  /* 0x01F1F2 bne.w $1f126 */
    push_long(m, r, 0x0001F1FAu);                                      /* 0x01F1F6 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
