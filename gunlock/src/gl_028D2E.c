/* ROM 0x028D2E: Reset scroll state, seed list heads and clamp the first two player priorities. */
#include "gl_auto.h"

int Gl_028D2E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x028D2E move.l #$0, -$2968(a5) */
    wr32(m, r->a[5] - 0x2968u, 0x0u);
    /* 0x028D36 move.l #$0, -$2964(a5) */
    wr32(m, r->a[5] - 0x2964u, 0x0u);
    /* 0x028D3E move.l #$0, -$2960(a5) */
    wr32(m, r->a[5] - 0x2960u, 0x0u);
    /* 0x028D46 clr.l -$2950(a5) */
    wr32(m, r->a[5] - 0x2950u, 0u);
    /* 0x028D4A clr.l -$292e(a5) */
    wr32(m, r->a[5] - 0x292Eu, 0u);
    /* 0x028D4E clr.l -$292a(a5) */
    wr32(m, r->a[5] - 0x292Au, 0u);
    /* 0x028D52 jsr $28c7c(pc) */
    push_long(m, r, 0x028D56u);
    if (Gl_028C7C(m, r) < 0) return -1;
    /* 0x028D56 jsr $28ca8(pc) */
    push_long(m, r, 0x028D5Au);
    if (Gl_028CA8(m, r) < 0) return -1;
    /* 0x028D5A jsr $28c7c(pc) */
    push_long(m, r, 0x028D5Eu);
    if (Gl_028C7C(m, r) < 0) return -1;
    /* 0x028D5E jsr $28ca8(pc) */
    push_long(m, r, 0x028D62u);
    if (Gl_028CA8(m, r) < 0) return -1;
    /* 0x028D62 move.l #$6035e0, -$1cd0(a5) */
    wr32(m, r->a[5] - 0x1CD0u, 0x6035E0u);
    /* 0x028D6A move.l #$60b5e0, -$1ccc(a5) */
    wr32(m, r->a[5] - 0x1CCCu, 0x60B5E0u);
    /* 0x028D72 sf.b -$46f4(a5) */
    wr8(m, r->a[5] - 0x46F4u, 0u);
    /* 0x028D76 sf.b -$44f4(a5) */
    wr8(m, r->a[5] - 0x44F4u, 0u);
    /* 0x028D7A sf.b -$42f4(a5) */
    wr8(m, r->a[5] - 0x42F4u, 0u);
    /* 0x028D7E sf.b -$40f4(a5) */
    wr8(m, r->a[5] - 0x40F4u, 0u);
    /* 0x028D82 move.w #$ffff, $45ca(a5) */
    wr16(m, r->a[5] + 0x45CAu, 0xFFFFu);
    /* 0x028D88 move.w #$ffff, -$291a(a5) */
    wr16(m, r->a[5] - 0x291Au, 0xFFFFu);
    /* 0x028D8E move.l #$4056f0, -$2918(a5) */
    wr32(m, r->a[5] - 0x2918u, 0x4056F0u);
    /* 0x028D96 move.l #$405930, -$2914(a5) */
    wr32(m, r->a[5] - 0x2914u, 0x405930u);
    /* 0x028D9E move.w -$291a(a5), d7 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[5] - 0x291Au));
    /* 0x028DA2 movea.l -$2918(a5), a1 */
    r->a[1] = rd32(m, r->a[5] - 0x2918u);
    /* 0x028DA6 movea.l -$2914(a5), a0 */
    r->a[0] = rd32(m, r->a[5] - 0x2914u);
    /* 0x028DAA addq.w #$1, d7 */
    r->d[7] = set_word(r->d[7], r->d[7] + 0x1u);
    /* 0x028DAC move.w d7, (a1)+ */
    wr16(m, r->a[1], r->d[7]);
    r->a[1] += 2u;
    /* 0x028DAE move.w #$100, (a1)+ */
    wr16(m, r->a[1], 0x100u);
    r->a[1] += 2u;
    /* 0x028DB2 move.w #$2, (a0) */
    wr16(m, r->a[0], 0x2u);
    /* 0x028DB6 lea.l $14(a0), a0 */
    r->a[0] = r->a[0] + 0x14u;
    /* 0x028DBA move.w d7, -$291a(a5) */
    wr16(m, r->a[5] - 0x291Au, r->d[7]);
    /* 0x028DBE move.l a1, -$2918(a5) */
    wr32(m, r->a[5] - 0x2918u, r->a[1]);
    /* 0x028DC2 move.l a0, -$2914(a5) */
    wr32(m, r->a[5] - 0x2914u, r->a[0]);
    /* 0x028DC6 move.w #$ffff, $40633c.l */
    wr16(m, 0x40633Cu, 0xFFFFu);
    /* 0x028DCE move.l #$40633e, -$1cc8(a5) */
    wr32(m, r->a[5] - 0x1CC8u, 0x40633Eu);
    /* 0x028DD6 move.w #$ffff, $4065c2.l */
    wr16(m, 0x4065C2u, 0xFFFFu);
    /* 0x028DDE move.l #$4065c4, -$1a42(a5) */
    wr32(m, r->a[5] - 0x1A42u, 0x4065C4u);
    /* 0x028DE6 move.w #$ffff, $406668.l */
    wr16(m, 0x406668u, 0xFFFFu);
    /* 0x028DEE move.l #$40666a, -$199c(a5) */
    wr32(m, r->a[5] - 0x199Cu, 0x40666Au);
    /* 0x028DF6 move.w #$ffff, $406b6e.l */
    wr16(m, 0x406B6Eu, 0xFFFFu);
    /* 0x028DFE move.l #$406b70, -$1496(a5) */
    wr32(m, r->a[5] - 0x1496u, 0x406B70u);
    /* 0x028E06 move.w #$ffff, $407074.l */
    wr16(m, 0x407074u, 0xFFFFu);
    /* 0x028E0E move.l #$407076, -$f90(a5) */
    wr32(m, r->a[5] - 0xF90u, 0x407076u);
    /* 0x028E16 move.w #$ffff, $40757a.l */
    wr16(m, 0x40757Au, 0xFFFFu);
    /* 0x028E1E move.l #$40757c, -$a8a(a5) */
    wr32(m, r->a[5] - 0xA8Au, 0x40757Cu);
    /* 0x028E26 move.w #$ffff, $407f80.l */
    wr16(m, 0x407F80u, 0xFFFFu);
    /* 0x028E2E move.l #$407f82, -$84(a5) */
    wr32(m, r->a[5] - 0x84u, 0x407F82u);
    /* 0x028E36 move.w #$ffff, $408986.l */
    wr16(m, 0x408986u, 0xFFFFu);
    /* 0x028E3E move.l #$408988, $982(a5) */
    wr32(m, r->a[5] + 0x982u, 0x408988u);
    /* 0x028E46 move.w #$ffff, $408e8c.l */
    wr16(m, 0x408E8Cu, 0xFFFFu);
    /* 0x028E4E move.l #$408e8e, $e88(a5) */
    wr32(m, r->a[5] + 0xE88u, 0x408E8Eu);
    /* 0x028E56 move.w -$291a(a5), d7 */
    r->d[7] = set_word(r->d[7], rd16(m, r->a[5] - 0x291Au));
    /* 0x028E5A movea.l -$2918(a5), a1 */
    r->a[1] = rd32(m, r->a[5] - 0x2918u);
    /* 0x028E5E movea.l -$2914(a5), a0 */
    r->a[0] = rd32(m, r->a[5] - 0x2914u);
    /* 0x028E62 move.w -$46fc(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x46FCu));
    /* 0x028E66 beq.b $28e6e */
    if ((uint16_t)r->d[0] == 0) goto L028E6E;
    /* 0x028E68 cmpi.w #$900, d0 */
    /* 0x028E6C bcs.b $28e76 */
    if ((uint16_t)r->d[0] < (uint16_t)0x900u) goto L028E76;
L028E6E:
    /* 0x028E6E move.w #$8ff, d0 */
    r->d[0] = set_word(r->d[0], 0x8FFu);
    /* 0x028E72 move.w d0, -$46fc(a5) */
    wr16(m, r->a[5] - 0x46FCu, r->d[0]);
L028E76:
    /* 0x028E76 addq.w #$1, d7 */
    r->d[7] = set_word(r->d[7], r->d[7] + 0x1u);
    /* 0x028E78 move.w d7, (a1)+ */
    wr16(m, r->a[1], r->d[7]);
    r->a[1] += 2u;
    /* 0x028E7A move.w d0, (a1)+ */
    wr16(m, r->a[1], r->d[0]);
    r->a[1] += 2u;
    /* 0x028E7C move.w #$1, (a0) */
    wr16(m, r->a[0], 0x1u);
    /* 0x028E80 move.l #$409392, $c(a0) */
    wr32(m, r->a[0] + 0xCu, 0x409392u);
    /* 0x028E88 lea.l $14(a0), a0 */
    r->a[0] = r->a[0] + 0x14u;
    /* 0x028E8C move.w #$ffff, $409392.l */
    wr16(m, 0x409392u, 0xFFFFu);
    /* 0x028E94 move.l #$409394, $138e(a5) */
    wr32(m, r->a[5] + 0x138Eu, 0x409394u);
    /* 0x028E9C move.w #$ffff, $409898.l */
    wr16(m, 0x409898u, 0xFFFFu);
    /* 0x028EA4 move.l #$40989a, $1894(a5) */
    wr32(m, r->a[5] + 0x1894u, 0x40989Au);
    /* 0x028EAC move.w -$44fc(a5), d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] - 0x44FCu));
    /* 0x028EB0 beq.b $28eb8 */
    if ((uint16_t)r->d[0] == 0) goto L028EB8;
    /* 0x028EB2 cmpi.w #$900, d0 */
    /* 0x028EB6 bcs.b $28ec0 */
    if ((uint16_t)r->d[0] < (uint16_t)0x900u) goto L028EC0;
L028EB8:
    /* 0x028EB8 move.w #$8ff, d0 */
    r->d[0] = set_word(r->d[0], 0x8FFu);
    /* 0x028EBC move.w d0, -$44fc(a5) */
    wr16(m, r->a[5] - 0x44FCu, r->d[0]);
L028EC0:
    /* 0x028EC0 addq.w #$1, d7 */
    r->d[7] = set_word(r->d[7], r->d[7] + 0x1u);
    /* 0x028EC2 move.w d7, (a1)+ */
    wr16(m, r->a[1], r->d[7]);
    r->a[1] += 2u;
    /* 0x028EC4 move.w d0, (a1)+ */
    wr16(m, r->a[1], r->d[0]);
    r->a[1] += 2u;
    /* 0x028EC6 move.w #$1, (a0) */
    wr16(m, r->a[0], 0x1u);
    /* 0x028ECA move.l #$409d9e, $c(a0) */
    wr32(m, r->a[0] + 0xCu, 0x409D9Eu);
    /* 0x028ED2 lea.l $14(a0), a0 */
    r->a[0] = r->a[0] + 0x14u;
    /* 0x028ED6 move.w #$ffff, $409d9e.l */
    wr16(m, 0x409D9Eu, 0xFFFFu);
    r->pc = 0x028EDEu;
    return 0;
}
