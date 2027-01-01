/* ROM 0x06913E: dead service-menu "NO COUNT" counter editor task (unrelocated kernel calls 0x007DC2, 0x0077FE, 0x00788A, 0x004DB2, 0x004CFE, 0x007E76; mid-routine entries cover all segments). */
#include "pb_auto.h"

static void trap5_frame(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint16_t sr = (uint16_t)r->sr;

    push_word(m, r, 0x0094u);
    push_long(m, r, ret_pc);
    push_word(m, r, sr);
    r->sr = (uint16_t)((sr & 0x3FFFu) | 0x2000u);
    r->pc = 0x00001108u;                            /* 0x001108 trap #5 handler */
}

int Pb_06913E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint32_t d2 = r->d[2];
    uint32_t d3 = r->d[3];
    uint32_t d4 = r->d[4];
    int16_t d1s;

    switch (r->pc) {
    case 0x00069140u: goto L_069140;
    case 0x00069158u: goto L_069158;
    case 0x00069182u: goto L_069182;
    case 0x000691D6u: goto L_0691D6;
    case 0x000691F8u: goto L_0691F8;
    case 0x00069212u: goto L_069212;
    case 0x00069246u: goto L_069246;
    case 0x0006924Cu: goto L_06924C;
    default: break;
    }

L_06913E:
    trap5_frame(m, r, 0x00069140u);                 /* 0x06913E trap #$5 */
    return 0;

L_069140:
    a0 = rd32(m, a5 - 0x1FE8u);                     /* 0x069140 movea.l -$1fe8(a5), a0 */
    r->a[0] = a0;
    push_long(m, r, a0);                            /* 0x069144 move.l a0, -(a7) */
    push_word(m, r, 0x0006u);                       /* 0x069146 move.w #$6, -(a7) */
    push_word(m, r, 0x0003u);                       /* 0x06914A move.w #$3, -(a7) */
    push_word(m, r, 0x000Eu);                       /* 0x06914E move.w #$e, -(a7) */
    push_long(m, r, 0x00069158u);                   /* 0x069152 jsr $7dc2.l */
    r->pc = 0x00007DC2u;                            /* $7dc2 is mid-insn ($0408) in Pb_007962 */
    return 0;

L_069158:
    r->a[7] += 0x0Au;                               /* 0x069158 lea.l $a(a7), a7 */
    push_long(m, r, d0);                            /* 0x06915C movem.l d0, -(a7) */
    push_long(m, r, r->a[0]);                       /* 0x069160 movem.l a0, -(a7) */
    push_word(m, r, 0x0001u);                       /* 0x069164 move.w #$1, -(a7) */
    push_word(m, r, 0x0040u);                       /* 0x069168 move.w #$40, -(a7) */
    push_word(m, r, 0x0000u);                       /* 0x06916C move.w #$0, -(a7) */
    push_word(m, r, rd16(m, a5 - 0x1F96u));         /* 0x069170 move.w -$1f96(a5), -(a7) */
    d0 = (d0 & 0xFFFFFF00u) | (uint32_t)rd8(m, a5 - 0x7F24u); /* 0x069174 move.b -$7f24(a5), d0 */
    d0 = set_word(d0, (uint16_t)(int16_t)(int8_t)(uint8_t)d0); /* 0x069178 ext.w d0 */
    r->d[0] = d0;
    push_word(m, r, (uint16_t)d0);                  /* 0x06917A move.w d0, -(a7) */
    push_long(m, r, 0x00069182u);                   /* 0x06917C jsr $77fe.l */
    r->pc = 0x000077FEu;                            /* $77fe is unrelated monitor test loop Pb_0077FE */
    return 0;

L_069182:
    r->a[7] += 0x0Au;                               /* 0x069182 lea.l $a(a7), a7 */
    r->a[0] = rd32(m, r->a[7]);                     /* 0x069186 movem.l (a7)+, a0 */
    r->a[7] += 4u;
    wr16(m, a5 - 0x1F96u, (uint16_t)d0);            /* 0x06918A move.w d0, -$1f96(a5) */
    d0 = rd32(m, r->a[7]);                          /* 0x06918E movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->d[0] = d0;

    a0 = rd32(m, a5 - 0x1FE8u);                     /* 0x069192 movea.l -$1fe8(a5), a0 */
    d1 = set_word(d1, rd16(m, a0));                 /* 0x069196 move.w (a0)+, d1 */
    a0 += 2u;
    d2 = set_word(d2, rd16(m, a0));                 /* 0x069198 move.w (a0)+, d2 */
    a0 += 2u;
    r->a[0] = a0;
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x06919A addq.w #$1, d1 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 1u)); /* 0x06919C addq.w #$1, d2 */
    d3 = set_word(d3, (uint16_t)d1);                /* 0x06919E move.w d1, d3 */
    d4 = set_word(d4, (uint16_t)d2);                /* 0x0691A0 move.w d2, d4 */
    d3 = (uint32_t)(uint16_t)d3 * 2u;               /* 0x0691A2 mulu.w #$2, d3 */
    d4 = (uint32_t)(uint16_t)d4 * 0x80u;            /* 0x0691A6 mulu.w #$80, d4 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + (uint16_t)d4)); /* 0x0691AA add.w d4, d3 */
    d3 += 0x0061C000u;                              /* 0x0691AC addi.l #$61c000, d3 */
    d1 = 0u;                                        /* 0x0691B2 moveq #$0, d1 */
    d1 = set_word(d1, rd16(m, a5 - 0x1F96u));       /* 0x0691B4 move.w -$1f96(a5), d1 */
    d1s = (int16_t)((uint16_t)d1 - 1u);             /* 0x0691B8 subq.w #$1, d1 */
    d1 = set_word(d1, (uint16_t)d1s);
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;

    if (d1s < 0) {                                  /* 0x0691BA bmi.w $69200 */
        push_word(m, r, 0x0003u);                   /* 0x069200 move.w #$3, -(a7) */
        push_long(m, r, d3);                        /* 0x069204 move.l d3, -(a7) */
        push_long(m, r, 0x0000924Eu);               /* 0x069206 move.l #$924e, -(a7) */
        push_long(m, r, 0x00069212u);               /* 0x06920C jsr $4cfe.l */
        r->pc = 0x00004CFEu;                        /* $4cfe is mid-printf inside Pb_0049C8 */
        return 0;
    }

    {
        uint32_t save_sp = r->a[7] - 20u;           /* 0x0691BE movem.l d0-d2/a0-a1, -(a7) */
        r->a[7] = save_sp;
        wr32(m, save_sp + 0u, d0);
        wr32(m, save_sp + 4u, d1);
        wr32(m, save_sp + 8u, d2);
        wr32(m, save_sp + 12u, r->a[0]);
        wr32(m, save_sp + 16u, r->a[1]);
    }
    push_word(m, r, 0x0008u);                       /* 0x0691C2 move.w #$8, -(a7) */
    push_long(m, r, 0x00000008u);                   /* 0x0691C6 move.l #$8, -(a7) */
    push_long(m, r, d1);                            /* 0x0691CC move.l d1, -(a7) */
    push_long(m, r, d3);                            /* 0x0691CE move.l d3, -(a7) */
    push_long(m, r, 0x000691D6u);                   /* 0x0691D0 jsr $788a.l */
    r->pc = 0x0000788Au;                            /* $788a is mid-insn in Pb_0077FE */
    return 0;

L_0691D6:
    r->a[7] += 0x0Eu;                               /* 0x0691D6 lea.l $e(a7), a7 */
    {
        uint32_t pop_sp = r->a[7];                  /* 0x0691DA movem.l (a7)+, d0-d2/a0-a1 */
        d0 = rd32(m, pop_sp + 0u);
        d1 = rd32(m, pop_sp + 4u);
        d2 = rd32(m, pop_sp + 8u);
        r->a[0] = rd32(m, pop_sp + 12u);
        r->a[1] = rd32(m, pop_sp + 16u);
        r->a[7] = pop_sp + 20u;
    }
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + 0x0012u)); /* 0x0691DE addi.w #$12, d3 */
    d2 = set_word(d2, (uint16_t)d1);                /* 0x0691E2 move.w d1, d2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 1u)); /* 0x0691E4 addq.w #$1, d2 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    push_word(m, r, 0x0008u);                       /* 0x0691E6 move.w #$8, -(a7) */
    push_long(m, r, d3);                            /* 0x0691EA move.l d3, -(a7) */
    push_word(m, r, 0x0002u);                       /* 0x0691EC move.w #$2, -(a7) */
    push_long(m, r, d2);                            /* 0x0691F0 move.l d2, -(a7) */
    push_long(m, r, 0x000691F8u);                   /* 0x0691F2 jsr $4db2.l */
    r->pc = 0x00004DB2u;                            /* $4db2 is %P loop tail of printf Pb_0049C8 */
    return 0;

L_0691F8:
    r->a[7] += 0x0Cu;                               /* 0x0691F8 lea.l $c(a7), a7 */
    goto L_069216;                                  /* 0x0691FC bra.w $69216 */

L_069212:
    r->a[7] += 0x0Au;                               /* 0x069212 lea.l $a(a7), a7 */

L_069216:
    a0 = rd32(m, a5 - 0x1F9Au);                     /* 0x069216 movea.l -$1f9a(a5), a0 */
    r->a[0] = a0;
    wr16(m, a0 + 4u, (uint16_t)d1);                 /* 0x06921A move.w d1, $4(a0) */
    r->sr &= ~0x000Fu;
    if ((uint16_t)d1 == 0u) r->sr |= 0x0004u;
    if (((uint16_t)d1 & 0x8000u) != 0u) r->sr |= 0x0008u;

    if ((rd8(m, a5 - 0x7F23u) & 0x10u) == 0u) {     /* 0x06921E..0x069224 btst.b #$4, -$7f23(a5) ; bne.w $69232 */
        if ((rd8(m, a5 - 0x7F23u) & 0x20u) == 0u) { /* 0x069228..0x06922E btst.b #$5, -$7f23(a5) ; beq.w $6913e */
            r->sr |= 0x0004u;
            goto L_06913E;
        }
        r->sr &= ~0x0004u;
    }

    a0 = rd32(m, a5 - 0x1FE8u);                     /* 0x069232 movea.l -$1fe8(a5), a0 */
    r->a[0] = a0;
    push_long(m, r, a0);                            /* 0x069236 move.l a0, -(a7) */
    push_word(m, r, 0x0003u);                       /* 0x069238 move.w #$3, -(a7) */
    push_word(m, r, 0x000Eu);                       /* 0x06923C move.w #$e, -(a7) */
    push_long(m, r, 0x00069246u);                   /* 0x069240 jsr $7e76.l */
    r->pc = 0x00007E76u;                            /* $7e76 is mid-insn ($0786) in Pb_007962 */
    return 0;

L_069246:
    r->a[7] += 0x08u;                               /* 0x069246 lea.l $8(a7), a7 */
    trap5_frame(m, r, 0x0006924Cu);                 /* 0x06924A trap #$5 */
    return 0;

L_06924C:
    r->pc = rd32(m, r->a[7]);                       /* 0x06924C rts */
    r->a[7] += 4u;
    return 0;
}
