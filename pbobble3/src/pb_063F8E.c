/* ROM 0x063F8E: UNVERIFIED (the open branch jumps to 0A6B22, the middle of an instruction): allocate object via Pb_064004, call 0x0A6B22, link into A5-0x60BC/-0x60B8 list, copy A5-0x60C4..-0x60BE fields, and dispatch handler from 0x0A64C6. */
#include "pb_auto.h"

int Pb_063F8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    int rc;

    r->a[7] = save_sp;                              /* 0x063F8E movem.l d1-d2/a0-a2/a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    wr32(m, save_sp + 16u, r->a[2]);
    wr32(m, save_sp + 20u, r->a[4]);

    push_long(m, r, 0x00063F96u);                   /* 0x063F92 bsr.w $64004 */
    if ((rc = Pb_064004(m, r)) < 0) {
        return rc;
    }

    if (r->d[0] != 0u) {                            /* 0x063F96..0x063F98 tst.l d0 ; beq.w $63ffe */
        uint32_t a4;
        uint32_t d1;
        uint16_t d1w;

        push_long(m, r, 0x00063FA2u);               /* 0x063F9C jsr $a6b22.l */
        r->pc = 0x000A6B22u;                        /* 0x0A6B22 is mid-instruction ($F85F) inside 0x0A6B1A move.b $41f85e.l, $41f85f.l */
        return 0;

        if (r->d[0] != 0u) {                        /* 0x063FA2..0x063FA4 tst.l d0 ; beq.w $63ffe */
            a4 = r->a[4];
            wr32(m, a4 + 0x0038u, 0u);              /* 0x063FA8 move.l #$0, $38(a4) */
            d1 = rd32(m, a5 - 0x60B8u);             /* 0x063FB0 move.l -$60b8(a5), d1 */
            r->d[1] = d1;
            if (d1 == 0u) {                         /* 0x063FB4 bne.b $63fba */
                wr32(m, a5 - 0x60BCu, a4);          /* 0x063FB6 move.l a4, -$60bc(a5) */
            }
            wr32(m, a5 - 0x60B8u, a4);              /* 0x063FBA move.l a4, -$60b8(a5) */
            wr32(m, a4 + 0x0034u, d1);              /* 0x063FBE move.l d1, $34(a4) */
            if (d1 != 0u) {                         /* 0x063FC2 beq.b $63fca */
                r->a[0] = d1;                       /* 0x063FC4 movea.l d1, a0 */
                wr32(m, d1 + 0x0038u, a4);          /* 0x063FC6 move.l a4, $38(a0) */
            }
            wr16(m, a4 + 0x0046u, rd16(m, a5 - 0x60C4u)); /* 0x063FCA move.w -$60c4(a5), $46(a4) */
            wr16(m, a4 + 0x004Au, rd16(m, a5 - 0x60C2u)); /* 0x063FD0 move.w -$60c2(a5), $4a(a4) */
            wr16(m, a4 + 0x005Cu, rd16(m, a5 - 0x60BEu)); /* 0x063FD6 move.w -$60be(a5), $5c(a4) */
            d1w = rd16(m, a5 - 0x60C0u);            /* 0x063FDC move.w -$60c0(a5), d1 */
            wr16(m, a4 + 0x005Au, d1w);             /* 0x063FE0 move.w d1, $5a(a4) */
            d1w = (uint16_t)(d1w - 1u);             /* 0x063FE4 subq.w #$1, d1 */
            r->a[0] = 0x000A64C6u;                  /* 0x063FE6 lea.l $a64c6.l, a0 */
            d1w = (uint16_t)(d1w << 2);             /* 0x063FEC lsl.w #$2, d1 */
            r->d[1] = set_word(r->d[1], d1w);
            r->a[1] = rd32(m, (uint32_t)(0x000A64C6 + (int32_t)(int16_t)d1w)); /* 0x063FEE movea.l (a0, d1.w), a1 */
            r->d[0] = a4;                           /* 0x063FF2 move.l a4, d0 */
            push_long(m, r, r->d[0]);               /* 0x063FF4 movem.l d0, -(a7) */
            push_long(m, r, 0x00063FFAu);           /* 0x063FF8 jsr (a1) */
            r->pc = r->a[1];
            return 0;

            r->d[0] = rd32(m, r->a[7]);             /* 0x063FFA movem.l (a7)+, d0 */
            r->a[7] += 4u;
        }
    }

    r->d[1] = rd32(m, save_sp + 0u);                /* 0x063FFE movem.l (a7)+, d1-d2/a0-a2/a4 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[4] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x064002 rts */
    return 0;
}
