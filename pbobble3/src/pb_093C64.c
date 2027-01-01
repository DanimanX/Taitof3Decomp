/* ROM 0x093C64: decrement object timer $2A(A4); when expired, spawn 8 animated sprites (093E16) and a 6-sprite burst via Pb_09385E, then transition to state 093CF2. */
#include "pb_auto.h"

/* partial 0x08A49C: allocate first free object slot (0..127) at A5+0xA10 / A5+0xC10 and invoke Pb_093E16. */
static int sub_08A49C_093E16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);
    uint16_t slot;

    wr32(m, a5 + 0x2410u, fn);
    push_word(m, r, rd16(m, a5 + 0x2414u));

    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    r->a[6] = a5 + 0x0A10u;
    r->a[4] = a5 + 0x0C10u;
    wr16(m, a5 + 0x2414u, 0u);

    for (;;) {
        if (rd32(m, r->a[6]) == 0u) {
            uint32_t target = rd32(m, a5 + 0x2410u);
            wr32(m, r->a[6], target);
            push_long(m, r, 0x0008A4C4u);
            if (target == 0x00093E16u) {
                if (Pb_093E16(m, r) < 0) {
                    return -1;
                }
            } else {
                return -1;
            }
            break;
        }
        r->a[6] += 4u;
        r->a[4] += 0x30u;
        slot = (uint16_t)(rd16(m, a5 + 0x2414u) + 1u);
        wr16(m, a5 + 0x2414u, slot);
        if ((int16_t)slot >= 0x80) {
            break;
        }
    }

    r->a[4] = rd32(m, r->a[7] + 0u);
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a5 + 0x2414u, rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->a[7] += 4u;
    return 0;
}

int Pb_093C64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t timer;
    uint16_t d0w;
    int rc;

    timer = (int16_t)(rd16(m, a4 + 0x2Au) - 1u);     /* 0x093C64 subq.w #$1, $2a(a4) */
    wr16(m, a4 + 0x2Au, (uint16_t)timer);
    if (timer >= 0) {                               /* 0x093C68 bpl.b $93c5c */
        /* tail at 0x093C5C..0x093C62 (belongs to preceding block, not counted) */
        wr32(m, r->a[6], 0x00093C64u);
        r->a[7] += 4u;
        return 0;
    }

    d0w = 7u;                                       /* 0x093C6A moveq #$7, d0 */
    r->d[0] = (uint32_t)d0w;
    r->d[5] = set_word(r->d[5], 0x01B0u);           /* 0x093C6C move.w #$1b0, d5 */
    r->d[7] = set_word(r->d[7], 0u);                /* 0x093C70 move.w #$0, d7 */

    for (;;) {
        push_long(m, r, r->d[0]);                   /* 0x093C74 movem.l d0, -(a7) */
        r->a[0] = 0x000941E8u;                      /* 0x093C78 lea.l $941e8(pc), a0 */
        r->d[0] = set_word(r->d[0], 0x0160u);       /* 0x093C7C move.w #$160, d0 */
        r->d[1] = set_word(r->d[1], 0x00B0u);       /* 0x093C80 move.w #$b0, d1 */
        r->d[2] = 0xFFFF0000u;                      /* 0x093C84 move.l #$ffff0000, d2 */
        r->d[3] = 0u;                               /* 0x093C8A moveq #$0, d3 */
        r->d[4] = 1u;                               /* 0x093C8C moveq #$1, d4 */
        r->d[6] = 1u;                               /* 0x093C8E moveq #$1, d6 */
        push_long(m, r, 0x00093E16u);               /* 0x093C90 move.l #$93e16, -(a7) */
        push_long(m, r, 0x00093C9Cu);               /* 0x093C96 jsr $8a49c.l */
        if ((rc = sub_08A49C_093E16(m, r)) < 0) return rc;
        r->a[7] += 4u;                              /* 0x093C9C addq.w #$4, a7 */
        r->d[0] = rd32(m, r->a[7]);                 /* 0x093C9E movem.l (a7)+, d0 */
        r->a[7] += 4u;
        r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + 1u)); /* 0x093CA2 addq.w #$1, d5 */
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] + 0x001Eu)); /* 0x093CA4 addi.w #$1e, d7 */
        d0w = (uint16_t)((uint16_t)r->d[0] - 1u);   /* 0x093CA8 dbra d0, $93c74 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = 0x000943F8u;                          /* 0x093CAC lea.l $943f8(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x0160u);           /* 0x093CB0 move.w #$160, d0 */
    r->d[1] = set_word(r->d[1], 0x0080u);           /* 0x093CB4 move.w #$80, d1 */
    r->d[4] = 0u;                                   /* 0x093CB8 moveq #$0, d4 */
    r->d[5] = set_word(r->d[5], 0x01B0u);           /* 0x093CBA move.w #$1b0, d5 */
    r->d[6] = 9u;                                   /* 0x093CBE moveq #$9, d6 */
    r->d[7] = set_word(r->d[7], 0x0078u);           /* 0x093CC0 move.w #$78, d7 */
    wr16(m, a4 + 0x28u, 0x0005u);                   /* 0x093CC4 move.w #$5, $28(a4) */
    wr32(m, a4 + 0x18u, 0xFFFD4000u);               /* 0x093CCA move.l #$fffd4000, $18(a4) */
    wr32(m, a4 + 0x1Cu, 0xFFFE8000u);               /* 0x093CD2 move.l #$fffe8000, $1c(a4) */
    wr16(m, a4 + 0x26u, 0x001Eu);                   /* 0x093CDA move.w #$1e, $26(a4) */
    push_long(m, r, 0x00093CE4u);                   /* 0x093CE0 bsr.w $9385e */
    if ((rc = Pb_09385E(m, r)) < 0) return rc;

    wr16(m, a4 + 0x2Au, 0x0293u);                   /* 0x093CE4 move.w #$293, $2a(a4) */
    wr32(m, r->a[6], 0x00093CF2u);                  /* 0x093CEA move.l #$93cf2, (a6) */
    r->a[7] += 4u;                                  /* 0x093CF0 rts */
    return 0;
}
