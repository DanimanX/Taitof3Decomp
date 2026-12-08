/* ROM 0x042434: update object position/animation state and call animation routine */
#include "gl_auto.h"

int Gl_042434(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];

    /* 0x042434 tst.l $60(a4) */
    /* 0x042438 bmi.b $4248e */
    if (rd32(m, a4 + 0x60u) & 0x80000000u) {
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x04243A move.l $64(a4), d0 */
    r->d[0] = rd32(m, a4 + 0x64u);
    /* 0x04243E move.l $68(a4), d1 */
    r->d[1] = rd32(m, a4 + 0x68u);

    /* 0x042442 tst.b $43(a4) */
    /* 0x042446 beq.b $42454 */
    if (rd8(m, a4 + 0x43u) != 0u) {
        /* 0x042448 movea.l $60(a4), a1 */
        uint32_t a1 = rd32(m, a4 + 0x60u);
        /* 0x04244C add.l $8(a1), d0 */
        r->d[0] += rd32(m, a1 + 0x8u);
        /* 0x042450 add.l $c(a1), d1 */
        r->d[1] += rd32(m, a1 + 0xCu);
    }

    /* 0x042454 move.w #$c, d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x000Cu;
    /* 0x042458 move.w $72(a4), d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, a4 + 0x72u);

    /* 0x04245C lea.l $424a0(pc), a1 */
    r->a[1] = 0x0424A0u;
    /* 0x042460 nop */
    /* 0x042462 move.w (a1, d5.w * 2), d5 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | rd16(m, r->a[1] + (r->d[5] & 0xFFFFu) * 2u);

    /* 0x042466 move.b $41(a4), d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a4 + 0x41u);
    /* 0x04246A andi.w #$3, d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (r->d[6] & 0x0003u);

    /* 0x04246E movea.l $42490(pc, d6.w), a0 */
    r->a[0] = rd32(m, 0x042490u + (r->d[6] & 0xFFFFu) * 4u);
    /* 0x042472 nop */

    /* 0x042474 jsr $2d184.l */
    push_long(m, r, 0x04247Au);
    Gl_02D184(m, r);

    /* 0x04247A addq.w #$1, $72(a4) */
    wr16(m, a4 + 0x72u, rd16(m, a4 + 0x72u) + 1u);
    /* 0x04247E cmpi.w #$7, $72(a4) */
    /* 0x042484 bne.b $4248e */
    if (rd16(m, a4 + 0x72u) != 7u) {
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x042486 move.l #$ffffffff, $60(a4) */
    wr32(m, a4 + 0x60u, 0xFFFFFFFFu);

    /* 0x04248E rts */
    r->a[7] = sp + 4u;
    return 0;
}
