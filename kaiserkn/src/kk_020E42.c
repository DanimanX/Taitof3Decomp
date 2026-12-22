/* ROM 0x020E42: two tasks. 0x020E42: tiles 0x109-0x110, four frames each. 0x020E9A: 3-2-1-0 countdown digit every 0x1E frames with sound 0xBD */
#include "kk_auto.h"

int Kk_020E42(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00020E42u: goto L_020E42;
    case 0x00020E78u: goto L_020E78;
    case 0x00020E9Au: goto L_020E9A;
    case 0x00020F16u: goto L_020F16;
    default: return -1;
    }

L_020E42:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x020E42 movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->d[2] = set_word(r->d[2], rd16(m, r->a[2] + 0x4u));              /* 0x020E44 move.w $4(a2), d2 */
    r->d[7] = 4u;                                                      /* 0x020E48 moveq #$4, d7 */
    r->d[6] = set_word(r->d[6], 0x0109u);                              /* 0x020E4A move.w #$109, d6 */
L_020E4E:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);                    /* 0x020E4E move.w d6, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x0000u)); /* 0x020E50 addi.w #$0, d0 */
    r->d[3] = 0u;                                                      /* 0x020E54 moveq #$0, d3 */
    r->d[4] = set_word(r->d[4], 0x000Cu);                              /* 0x020E56 move.w #$c, d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0x12u));             /* 0x020E5A move.w $12(a2), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x0004u)); /* 0x020E5E addq.w #$4, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] | rd16(m, r->a[2] + 0xCu))); /* 0x020E60 or.w $c(a2), d5 */
    push_long(m, r, r->d[2]);                                          /* 0x020E64 movem.l d2, -(a7) */
    push_long(m, r, 0x00020E6Cu);                                      /* 0x020E68 jsr $3e34.w */
    if (Kk_003E34(m, r) < 0) return -1;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x020E6C movem.l (a7)+, d2 */
    push_word(m, r, 0x0001u);                                          /* 0x020E70 move.w #$1, -(a7) */
    push_long(m, r, 0x00020E78u);                                      /* 0x020E74 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_020E78:
    r->a[7] += 2u;                                                     /* 0x020E78 addq.l #$2, a7 */
    if (rd16(m, r->a[2] + 0x64u) != 0u) goto L_020E4E;                 /* 0x020E7A..0x020E7E tst.w $64(a2) ; bne.b $20e4e */
    if ((rd8(m, a5 + 0x13A9u) & 0x1u) != 0u) goto L_020E4E;            /* 0x020E80..0x020E86 btst.b #$0, $13a9(a5) ; bne.b $20e4e */
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 0x0001u)); /* 0x020E88..0x020E8A subq.w #$1, d7 ; bne.b $20e4e */
    if ((uint16_t)r->d[7] != 0u) goto L_020E4E;
    r->d[7] = 4u;                                                      /* 0x020E8C moveq #$4, d7 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] + 0x0001u)); /* 0x020E8E addq.w #$1, d6 */
    if ((uint16_t)r->d[6] != 0x0111u) goto L_020E4E;                   /* 0x020E90..0x020E94 cmpi.w #$111, d6 ; bne.b $20e4e */
    push_long(m, r, 0x00020E9Au);                                      /* 0x020E96 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_020E9A:
    r->a[2] = rd32(m, r->a[7]);                                        /* 0x020E9A movea.l (a7)+, a2 */
    r->a[7] += 4u;
    r->d[2] = set_word(r->d[2], 0x0010u);                              /* 0x020E9C move.w #$10, d2 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) == 0u) goto L_020EAA;          /* 0x020EA0..0x020EA6 btst.b #$0, $c(a2) ; beq.b $20eaa */
    r->d[2] = 0u;                                                      /* 0x020EA8 moveq #$0, d2 */
L_020EAA:
    r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] + rd16(m, r->a[2] + 0x4u))); /* 0x020EAA add.w $4(a2), d2 */
    r->d[7] = 3u;                                                      /* 0x020EAE moveq #$3, d7 */
    r->d[6] = set_word(r->d[6], 0x001Eu);                              /* 0x020EB0 move.w #$1e, d6 */
    push_long(m, r, r->d[0]);                                          /* 0x020EB4 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00BDu);                              /* 0x020EB8 move.w #$bd, d0 */
    push_long(m, r, 0x00020EC2u);                                      /* 0x020EBC jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x020EC2 movem.l (a7)+, d0 */
L_020EC6:
    if ((uint16_t)r->d[6] != 0u) goto L_020EEA;                        /* 0x020EC6..0x020EC8 tst.w d6 ; bne.b $20eea */
    if ((uint16_t)r->d[7] != 0u) goto L_020ED2;                        /* 0x020ECA..0x020ECC tst.w d7 ; bne.b $20ed2 */
    push_long(m, r, 0x00020ED2u);                                      /* 0x020ECE jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_020ED2:
    r->d[7] = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 0x0001u)); /* 0x020ED2 subq.w #$1, d7 */
    r->d[6] = set_word(r->d[6], 0x001Eu);                              /* 0x020ED4 move.w #$1e, d6 */
    push_long(m, r, r->d[0]);                                          /* 0x020ED8 movem.l d0, -(a7) */
    r->d[0] = set_word(r->d[0], 0x00BDu);                              /* 0x020EDC move.w #$bd, d0 */
    push_long(m, r, 0x00020EE6u);                                      /* 0x020EE0 jsr $7c16.l */
    if (Kk_007C16(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x020EE6 movem.l (a7)+, d0 */
L_020EEA:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[7]);                    /* 0x020EEA move.w d7, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x133Bu)); /* 0x020EEC addi.w #$133b, d0 */
    r->d[3] = 0x70u;                                                   /* 0x020EF0 moveq #$70, d3 */
    r->d[4] = set_word(r->d[4], 0x000Cu);                              /* 0x020EF2 move.w #$c, d4 */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[2] + 0x12u));             /* 0x020EF6 move.w $12(a2), d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] + 0x000Cu)); /* 0x020EFA addi.w #$c, d5 */
    r->d[5] = set_word(r->d[5], (uint16_t)((uint16_t)r->d[5] | 0x0300u)); /* 0x020EFE ori.w #$300, d5 */
    push_long(m, r, r->d[2]);                                          /* 0x020F02 movem.l d2, -(a7) */
    push_long(m, r, 0x00020F0Au);                                      /* 0x020F06 jsr $3e34.w */
    if (Kk_003E34(m, r) < 0) return -1;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x020F0A movem.l (a7)+, d2 */
    push_word(m, r, 0x0001u);                                          /* 0x020F0E move.w #$1, -(a7) */
    push_long(m, r, 0x00020F16u);                                      /* 0x020F12 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_020F16:
    r->a[7] += 2u;                                                     /* 0x020F16 addq.l #$2, a7 */
    r->d[6] = set_word(r->d[6], (uint16_t)((uint16_t)r->d[6] - 0x0001u)); /* 0x020F18 subq.w #$1, d6 */
    goto L_020EC6;                                                     /* 0x020F1A bra.b $20ec6 */
}
