/* ROM 0x05627A: task: price of the credits, only in region 1: 0x0562B4 waits, 0x0562FA draws it */
#include "kk_auto.h"



int Kk_05627A(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x0005627Au: goto L_05627A;
    case 0x00056284u: goto L_056284;
    case 0x00056288u: goto L_056288;
    case 0x000562F4u: goto L_0562F4;
    case 0x0005631Eu: goto L_05631E;
    default: return -1;
    }

L_05627A:
    if (rd16(m, 0x001FFFFEu) == 0x0001u) goto L_056288;                /* 0x05627A..0x056282 cmpi.w #$1, $1ffffe.l ; beq.b $56288 */
L_056284:
    push_long(m, r, 0x00056288u);                                      /* 0x056284 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_056288:
    r->d[0] = 0u;                                                      /* 0x056288 clr.l d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, a5 + 0x631Cu);          /* 0x05628A move.b $631c(a5), d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x05628E move.w d0, d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[1])); /* 0x056290 add.w d1, d1 */
    r->d[2] = set_word(r->d[2], rd16(m, 0x00056274u + (uint32_t)(int32_t)(int16_t)r->d[1])); /* 0x056292 move.w $56274(pc, d1.w), d2 */
    push_long(m, r, r->d[2]);                                          /* 0x056296 movem.l d0-d2, -(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                       /* 0x05629A swap d0 */
    r->d[0] = (uint32_t)((r->d[0] << 8) | (r->d[0] >> 24));            /* 0x05629C rol.l #$8, d0 */
    r->d[0] += 0x00010606u;                                            /* 0x05629E addi.l #$10606, d0 */
    r->d[1] = 0x0000FFFFu;                                             /* 0x0562A4 move.l #$ffff, d1 */
    push_long(m, r, 0x000562B0u);                                      /* 0x0562AA jsr $5e63e.l */
    if (Kk_05E63E(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x0562B0 movem.l (a7)+, d0-d2 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
L_0562B4:
    push_long(m, r, r->d[2]);                                          /* 0x0562B4 movem.l d0-d2, -(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x000562BEu);                                      /* 0x0562B8 jsr $5e67c.l */
    if (Kk_05E67C(m, r) < 0) return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                    /* 0x0562BE move.w d0, d4 */
    r->d[4] = (r->d[4] >> 16) | (r->d[4] << 16);                       /* 0x0562C0 swap d4 */
    r->d[4] = set_word(r->d[4], 0x0008u);                              /* 0x0562C2 move.w #$8, d4 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[0]);                    /* 0x0562C6 move.w d0, d3 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x0562C8 movem.l (a7)+, d0-d2 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    if ((uint8_t)r->d[3] == 0u) goto L_0562FA;                         /* 0x0562CC..0x0562CE tst.b d3 ; beq.w $562fa */
    push_long(m, r, r->d[2]);                                          /* 0x0562D2 movem.l d0-d2, -(a7) */
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x1450u)); /* 0x0562D6 addi.w #$1450, d0 */
    r->d[3] = set_word(r->d[3], 0x0080u);                              /* 0x0562DA move.w #$80, d3 */
    r->d[5] = set_word(r->d[5], 0x03C2u);                              /* 0x0562DE move.w #$3c2, d5 */
    push_long(m, r, 0x000562E8u);                                      /* 0x0562E2 jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x0562E8 movem.l (a7)+, d0-d2 */
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[2] = rd32(m, r->a[7]); r->a[7] += 4u;
    push_word(m, r, 0x0001u);                                          /* 0x0562EC move.w #$1, -(a7) */
    push_long(m, r, 0x000562F4u);                                      /* 0x0562F0 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0562F4:
    r->a[7] += 2u;                                                     /* 0x0562F4 addq.l #$2, a7 */
    goto L_0562B4;                                                     /* 0x0562F6 bra.w $562b4 */
L_0562FA:
    push_long(m, r, r->d[0]);                                          /* 0x0562FA movem.l d0, -(a7) */
    r->d[4] = 8u;                                                      /* 0x0562FE moveq #$8, d4 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x1450u)); /* 0x056300 addi.w #$1450, d0 */
    r->d[3] = set_word(r->d[3], 0x0080u);                              /* 0x056304 move.w #$80, d3 */
    r->d[5] = set_word(r->d[5], 0x03C2u);                              /* 0x056308 move.w #$3c2, d5 */
    push_long(m, r, 0x00056312u);                                      /* 0x05630C jsr $3e3c.l */
    if (Kk_003E3C(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x056312 movem.l (a7)+, d0 */
    push_word(m, r, 0x0001u);                                          /* 0x056316 move.w #$1, -(a7) */
    push_long(m, r, 0x0005631Eu);                                      /* 0x05631A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_05631E:
    r->a[7] += 2u;                                                     /* 0x05631E addq.l #$2, a7 */
    goto L_0562FA;                                                     /* 0x056320 bra.w $562fa */
}
