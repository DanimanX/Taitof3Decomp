/* ROM 0x020F2E: Initialize and advance a ten-slot trail effect. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_020F2E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00020F64u: goto L_020F64;   /* other entry of this span */
    case 0x00020FA2u: goto L_020FA2;
    case 0x00020FB2u: goto L_020FB2;
    default: goto L_020F2E;
    }

L_020F2E:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x020F2E movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->a[4] = r->a[5] + 0x3EEEu;                                       /* 0x020F30 lea.l $3eee(a5), a4 */
    if (rd16(m, r->a[2] + 0x14u) != 6u) {                              /* 0x020F34 cmpi.w #$6, $14(a2); 0x020F3A beq.b $20f40 */
        r->a[4] = r->a[5] + 0x3F6Eu;                                   /* 0x020F3C lea.l $3f6e(a5), a4 */
    }
    r->a[3] = r->a[4];                                                 /* 0x020F40 movea.l a4, a3 */
    r->d[0] = 0x4Fu;                                                   /* 0x020F42 moveq #$4f, d0 */
L_020F44:
    wr16(m, r->a[3], 0u);                                              /* 0x020F44 clr.w (a3)+ */
    r->a[3] += 2u;
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u));   /* 0x020F46 dbra d0, $20f44 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_020F44;                   /* 0x020F46 dbra d0, $20f44 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0x14u));             /* 0x020F4A move.w $14(a2), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] - 6u));             /* 0x020F4E subq.w #$6, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + r->d[5]));        /* 0x020F50 add.w d5, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + 0x318u));         /* 0x020F52 addi.w #$318, d5 */
    r->d[7] = 0u;                                                      /* 0x020F56 moveq #$0, d7 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x020F58 btst.b #$0, $c(a2); 0x020F5E beq.b $20f64 */
        r->d[7] |= 0x80000000u;                                        /* 0x020F60 bset.b #$1f, d7 */
    }
L_020F64:
    if (rd16(m, r->a[2] + 0x5Au) != 0x69u) goto L_020FFC;              /* 0x020F64 cmpi.w #$69, $5a(a2); 0x020F6A bne.w $20ffc */
    r->a[3] = r->a[4];                                                 /* 0x020F6E movea.l a4, a3 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x020F70 move.w #$9, d0 */
L_020F74:
    if (rd16(m, r->a[3]) != 0u) {                                      /* 0x020F74 tst.w (a3); 0x020F76 beq.b $20f82 */
        r->a[3] += 8u;                                                 /* 0x020F78 lea.l $8(a3), a3 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 1u)); /* 0x020F7C dbra d0, $20f74 */
        if ((uint16_t)r->d[0] != 0xFFFFu) goto L_020F74;               /* 0x020F7C dbra d0, $20f74 */
        goto L_020F96;                                                 /* 0x020F80 bra.b $20f96 */
    }
    wr16(m, r->a[3], 0xFFFFu);                                         /* 0x020F82 move.w #$ffff, (a3) */
    wr16(m, r->a[3] + 2u, 0u);                                         /* 0x020F86 clr.w $2(a3) */
    wr16(m, r->a[3] + 4u, rd16(m, r->a[2] + 4u));                      /* 0x020F8A move.w $4(a2), $4(a3) */
    wr16(m, r->a[3] + 6u, rd16(m, 0x00020F1Cu + (uint32_t)(int16_t)r->d[7] * 2u)); /* 0x020F90 move.w $20f1c(pc, d7.w), $6(a3) */
L_020F96:
    r->a[3] = r->a[4];                                                 /* 0x020F96 movea.l a4, a3 */
    r->d[6] = 9u;                                                      /* 0x020F98 moveq #$9, d6 */
L_020F9A:
    if (rd16(m, r->a[3]) != 0u) {                                      /* 0x020F9A tst.w (a3); 0x020F9C beq.b $20fa2 */
        push_long(m, r, 0x00020FA2u);                                    /* 0x020F9E jsr $21000(pc) */
        return leave(r, 0x00021000u);
    }
L_020FA2:
    r->a[3] += 8u;                                                     /* 0x020FA2 lea.l $8(a3), a3 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - 1u));   /* 0x020FA6 dbra d6, $20f9a */
    if ((uint16_t)r->d[6] != 0xFFFFu) goto L_020F9A;                   /* 0x020FA6 dbra d6, $20f9a */
    push_word(m, r, 1u);                                               /* 0x020FAA move.w #$1, -(a7) */
    push_long(m, r, 0x00020FB2u);                                        /* 0x020FAE jsr $a86.w */
    return leave(r, 0x00000A86u);
L_020FB2:
    r->a[7] += 2u;                                                     /* 0x020FB2 addq.l #$2, a7 */
    if ((rd8(m, r->a[5] + 0x13A9u) & 0x1u) != 0u) goto L_020F96;       /* 0x020FB4 btst.b #$0, $13a9(a5); 0x020FBA bne.b $20f96 */
    r->a[3] = r->a[4];                                                 /* 0x020FBC movea.l a4, a3 */
    r->d[6] = 9u;                                                      /* 0x020FBE moveq #$9, d6 */
L_020FC0:
    if (rd16(m, r->a[3]) != 0u) {                                      /* 0x020FC0 tst.w (a3); 0x020FC2 beq.b $20fe4 */
        wr16(m, r->a[3] + 2u, (uint16_t)(rd16(m, r->a[3] + 2u) + 1u)); /* 0x020FC4 addq.w #$1, $2(a3) */
        if ((int16_t)rd16(m, r->a[3] + 2u) < 0xE) {                    /* 0x020FC8 cmpi.w #$e, $2(a3); 0x020FCE bge.b $20fe2 */
            if ((r->d[7] & 0x80000000u) != 0u) {                       /* 0x020FD0 btst.b #$1f, d7; 0x020FD4 beq.b $20fdc */
                wr16(m, r->a[3] + 4u, (uint16_t)(rd16(m, r->a[3] + 4u) + 3u)); /* 0x020FD6 addq.w #$3, $4(a3) */
                goto L_020FE4;                                         /* 0x020FDA bra.b $20fe4 */
            }
            wr16(m, r->a[3] + 4u, (uint16_t)(rd16(m, r->a[3] + 4u) - 3u)); /* 0x020FDC subq.w #$3, $4(a3) */
            goto L_020FE4;                                             /* 0x020FE0 bra.b $20fe4 */
        }
        wr16(m, r->a[3], 0u);                                          /* 0x020FE2 clr.w (a3) */
    }
L_020FE4:
    r->a[3] += 8u;                                                     /* 0x020FE4 lea.l $8(a3), a3 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - 1u));   /* 0x020FE8 dbra d6, $20fc0 */
    if ((uint16_t)r->d[6] != 0xFFFFu) goto L_020FC0;                   /* 0x020FE8 dbra d6, $20fc0 */
    r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + 1u));             /* 0x020FEC addq.w #$1, d7 */
    if ((int16_t)r->d[7] <= 8) goto L_020F64;                          /* 0x020FEE cmpi.w #$8, d7; 0x020FF2 ble.w $20f64 */
    r->d[7] = set_word(r->d[7], 0u);                                   /* 0x020FF6 clr.w d7 */
    goto L_020F64;                                                     /* 0x020FF8 bra.w $20f64 */
L_020FFC:
    push_long(m, r, 0x00021000u);                                        /* 0x020FFC jsr $cfe.w */
    return leave(r, 0x00000CFEu);
    return leave(r, 0x00021000u);
}
