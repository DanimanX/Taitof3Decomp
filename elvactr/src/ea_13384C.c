/* ROM 0x13384C: drive the stage-overlay slot whose index is the low three bits
 * of the frame counter A5-0x6104 (0x401EFC). Eight 8-byte rows at 0x133818 hold
 * (sound id, group, channel, arg) and the word table at 0x1338CC holds a second
 * sound id:
 *
 *   13384C  movem.l d0-d7/a0-a4,-(a7)
 *   133850  if bit 0 of A5-0x7854 is clear -> 0x1338C6 (restore, rts)
 *   13385A  D1.w = word[0x133818 + (frame&7)*8] ; if it is 0 -> 0x1338A8
 *   13386A  D2.w = word[+2] ; D3.w = word[+4] ; D4.w = word[+6]
 *   133876  if D2.w == 0: 0x003136(D1.w)      (plain effect, no parameters)
 *           else: 0x00380C(D1.w) -> A0, D3.b = byte(1(A0)),
 *                 0x0032CA(D1.w, D2.w, D3.b, D4.w)
 *   1338A8  D0.w = word[0x1338CC + (frame&7)*2] ; if 0 -> 0x1338C6
 *   1338BC  0x002F3A(D0.w)                    (queue the second sound id)
 *   1338C6  movem.l (a7)+,d0-d7/a0-a4 ; rts
 *
 * In play bit 0 of A5-0x7854 is 0 in most scenes, so the body is skipped; the
 * capture forces the gate and steps the frame counter through the table rows. */
#include "ea_auto.h"

/* 0x00380C: A0 = long[0x7BC0 + (id-1)*4] + 1 when (id-1) is below the row count
 * word at 0x8334, else A0 = 0. D0 is saved and restored by the routine. */
static void h_380C(const f3mem_t *m, f3regs_t *r, uint16_t id)
{
    uint32_t a0;
    uint16_t k = (uint16_t)(id - 1u);

    push_long(m, r, r->d[0]);                       /* 0x00380C move.l d0,-(a7) */
    if (k < rd16(m, 0x8334u)) {                     /* 0x00381A cmp.w $8334.l,d0 / bcc */
        a0 = rd32(m, 0x7BC0u + (uint32_t)k * 4);    /* 0x003822 movea.l (a0,d0.w*4),a0 */
        a0 += 1u;                                   /* 0x003826 addq.w #$1,a0 */
    } else {
        a0 = 0u;                                    /* 0x00382A movea.l #$0,a0 */
    }
    r->a[0] = a0;
    r->d[0] = rd32(m, r->a[7]);                     /* 0x003830 move.l (a7)+,d0 */
    r->a[7] += 4u;                                  /* 0x003832 rts */
}

int Ea_13384C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2], a3 = r->a[3], a4 = r->a[4];
    uint16_t idx, w1, d0w;

    /* 0x13384C movem.l d0-d7/a0-a4,-(a7): 15 registers = 60 bytes */
    r->a[7] = sp - 60u;
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, d3);
    wr32(m, r->a[7] + 16u, d4);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->d[6]);
    wr32(m, r->a[7] + 28u, r->d[7]);
    wr32(m, r->a[7] + 32u, a0);
    wr32(m, r->a[7] + 36u, a1);
    wr32(m, r->a[7] + 40u, a2);
    wr32(m, r->a[7] + 44u, a3);
    wr32(m, r->a[7] + 48u, a4);
    wr32(m, r->a[7] + 52u, r->a[5]);
    wr32(m, r->a[7] + 56u, r->a[6]);

    if ((rd8(m, a5 - 0x7854u) & 0x01u) != 0u) {     /* 0x133850 btst.b #0 / beq.w */
        idx = (uint16_t)(rd16(m, a5 - 0x6104u) & 0x7u);     /* 0x13385A/0x13385E */
        w1 = rd16(m, 0x133818u + (uint32_t)idx * 8u);       /* 0x133862 */
        if (w1 != 0u) {                                     /* 0x133866 beq.w */
            uint16_t w2 = rd16(m, 0x13381Au + (uint32_t)idx * 8u); /* 0x13386A */
            uint16_t w3 = rd16(m, 0x13381Cu + (uint32_t)idx * 8u); /* 0x13386E */
            uint16_t w4 = rd16(m, 0x13381Eu + (uint32_t)idx * 8u); /* 0x133872 */
            d1 = (d1 & 0xFFFF0000u) | w1;
            d2 = (d2 & 0xFFFF0000u) | w2;
            d3 = (d3 & 0xFFFF0000u) | w3;
            d4 = (d4 & 0xFFFF0000u) | w4;

            if (w2 == 0u) {                                 /* 0x133876 tst.w / bne.w */
                push_word(m, r, w1);                        /* 0x13387C */
                push_long(m, r, 0x133884u);
                Ea_003136(m, r);                            /* 0x13387E jsr $3136 */
                r->a[7] += 2u;                              /* 0x133884 addq.l #2,a7 */
            } else {
                push_word(m, r, w1);                        /* 0x13388A */
                push_long(m, r, 0x133892u);
                h_380C(m, r, w1);                           /* 0x13388C jsr $380c */
                r->a[7] += 2u;                              /* 0x133892 addq.w #$2,a7 */
                d3 = (d3 & 0xFFFFFF00u) | rd8(m, r->a[0] + 1u); /* 0x133894 move.b 1(a0),d3 */
                push_word(m, r, w4);                        /* 0x133898 */
                push_word(m, r, (uint16_t)d3);              /* 0x13389A */
                push_word(m, r, w2);                        /* 0x13389C */
                push_word(m, r, w1);                        /* 0x13389E */
                push_long(m, r, 0x1338A6u);
                Ea_0032CA(m, r);                            /* 0x1338A0 jsr $32ca */
                r->a[7] += 8u;                              /* 0x1338A6 addq.l #$8,a7 */
            }
        }
        d0w = (uint16_t)(rd16(m, a5 - 0x6104u) & 0x7u);     /* 0x1338A8/0x1338AC */
        d0w = rd16(m, 0x1338CCu + (uint32_t)d0w * 2u);      /* 0x1338B0 */
        d0 = (d0 & 0xFFFF0000u) | d0w;
        if (d0w != 0u) {                                    /* 0x1338B8 beq.w */
            push_word(m, r, d0w);                           /* 0x1338BC */
            push_long(m, r, 0x1338C4u);
            Ea_002F3A(m, r);                                /* 0x1338BE jsr $2f3a */
            r->a[7] += 2u;                                  /* 0x1338C4 addq.l #2,a7 */
        }
    }

    /* 0x1338C6 movem.l (a7)+,d0-d7/a0-a4 ; 0x1338CA rts */
    r->d[0] = rd32(m, sp - 60u + 0u);
    r->d[1] = rd32(m, sp - 60u + 4u);
    r->d[2] = rd32(m, sp - 60u + 8u);
    r->d[3] = rd32(m, sp - 60u + 12u);
    r->d[4] = rd32(m, sp - 60u + 16u);
    r->d[5] = rd32(m, sp - 60u + 20u);
    r->d[6] = rd32(m, sp - 60u + 24u);
    r->d[7] = rd32(m, sp - 60u + 28u);
    r->a[0] = rd32(m, sp - 60u + 32u);
    r->a[1] = rd32(m, sp - 60u + 36u);
    r->a[2] = rd32(m, sp - 60u + 40u);
    r->a[3] = rd32(m, sp - 60u + 44u);
    r->a[4] = rd32(m, sp - 60u + 48u);
    r->a[5] = rd32(m, sp - 60u + 52u);
    r->a[6] = rd32(m, sp - 60u + 56u);
    r->a[7] = sp + 4u;
    return 0;
}
