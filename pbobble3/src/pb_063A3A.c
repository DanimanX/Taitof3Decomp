/* ROM 0x063A3A: allocate an object slot via Pb_063ABE, validate via 0x0A6B22, link into active list at A5-0x60E6/-0x60E2, and call init handler from 0x0A6576. */
#include "pb_auto.h"

int Pb_063A3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 24u;
    int rc;

    r->a[7] = save_sp;                              /* 0x063A3A movem.l d1-d2/a0-a2/a4, -(a7) */
    wr32(m, save_sp + 0u, r->d[1]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, r->a[0]);
    wr32(m, save_sp + 12u, r->a[1]);
    wr32(m, save_sp + 16u, r->a[2]);
    wr32(m, save_sp + 20u, r->a[4]);

    push_long(m, r, 0x00063A42u);                   /* 0x063A3E bsr.w $63abe */
    if ((rc = Pb_063ABE(m, r)) < 0) {
        return rc;
    }

    push_long(m, r, r->d[0]);                       /* 0x063A42 movem.l d0, -(a7) */
    if (r->d[0] != 0u) {                            /* 0x063A46..0x063A48 tst.l d0 ; beq.b $63ab4 */
        /* 0x063A4A jsr $a6b22.l: mid-instruction 0xF85F (Line-F) inside 0x0A6B1A (no capture reaches it yet, not counted) */
        if (1) {
            return -1;
        }
        /* 0x063A50..0x063AB0 (no capture reaches it yet, not counted): */
        if (r->d[0] != 0u) {                        /* 0x063A50..0x063A52 tst.l d0 ; beq.b $63ab4 */
            uint32_t a4 = r->a[4];
            uint32_t d1, a0;
            uint16_t d1w;
            wr16(m, a5 - 0x60F0u, (uint16_t)(rd16(m, a5 - 0x60F0u) + 1u)); /* 0x063A54 */
            wr32(m, a4 + 0x38u, 0u);                /* 0x063A58 */
            d1 = rd32(m, a5 - 0x60E2u);             /* 0x063A60 */
            r->d[1] = d1;
            if (d1 == 0u) {                         /* 0x063A64 */
                wr32(m, a5 - 0x60E6u, a4);          /* 0x063A66 */
            }
            wr32(m, a5 - 0x60E2u, a4);              /* 0x063A6A */
            wr32(m, a4 + 0x34u, d1);                /* 0x063A6E */
            if (d1 != 0u) {                         /* 0x063A72 */
                a0 = d1;                            /* 0x063A74 */
                r->a[0] = a0;
                wr32(m, a0 + 0x38u, a4);            /* 0x063A76 */
            }
            wr16(m, a4 + 0x5Cu, rd16(m, a5 - 0x60BEu)); /* 0x063A7A */
            wr16(m, a4 + 0xD2u, rd16(m, a5 + 0x1CB0u)); /* 0x063A80 */
            wr16(m, a4 + 0x46u, rd16(m, a5 - 0x60C4u)); /* 0x063A86 */
            wr16(m, a4 + 0x4Au, rd16(m, a5 - 0x60C2u)); /* 0x063A8C */
            d1w = rd16(m, a5 - 0x60C0u);            /* 0x063A92 */
            wr16(m, a4 + 0x5Au, d1w);               /* 0x063A96 */
            d1w = (uint16_t)((d1w - 1u) & 0x00FFu); /* 0x063A9A..0x063A9C */
            r->d[1] = set_word(r->d[1], d1w);
            r->a[0] = 0x000A6576u;                  /* 0x063AA0 */
            r->a[1] = rd32(m, 0x000A6576u + (uint32_t)d1w * 4u); /* 0x063AA6 */
            push_long(m, r, r->d[0]);               /* 0x063AAA */
            /* 0x063AAE jsr (a1): indirect call via 0x0A6576 (no capture reaches it yet, not counted) */
            return -1;
        }
    }

    r->d[0] = rd32(m, r->a[7]);                     /* 0x063AB4 movem.l (a7)+, d0 */
    r->a[7] += 4u;

    r->d[1] = rd32(m, save_sp + 0u);                /* 0x063AB8 movem.l (a7)+, d1-d2/a0-a2/a4 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[0] = rd32(m, save_sp + 8u);
    r->a[1] = rd32(m, save_sp + 12u);
    r->a[2] = rd32(m, save_sp + 16u);
    r->a[4] = rd32(m, save_sp + 20u);
    r->a[7] = sp + 4u;                              /* 0x063ABC rts */
    return 0;
}
