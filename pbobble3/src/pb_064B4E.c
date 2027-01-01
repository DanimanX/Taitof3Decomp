/* ROM 0x064B4E: add table-indexed score bonus for object A4 to P1/P2 score state unless A0+0x10 bit 5 is set. */
#include "pb_auto.h"

int Pb_064B4E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t entered = r->pc;
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 12u;
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a1 = r->a[1];
    uint16_t d0w, d1w = (uint16_t)r->d[1];

    switch (entered) {
    case 0x00064B96u: goto L_064B96;
    case 0x00064B9Eu: goto L_064B9E;
    case 0x00064BC4u: goto L_064BC4;
    default: break;
    }

    r->a[7] = save_sp;                              /* 0x064B4E movem.l d0-d1/a1, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->a[1]);

    a1 = a5 - 0x073Eu;                              /* 0x064B52 lea.l -$73e(a5), a1 */
    if ((rd8(m, a0 + 0x0010u) & 0x20u) == 0u) {     /* 0x064B56 0x064B5C */
        /* 0x064B5E..0x064BC6: game never reaches it (0x064B90/0x064BBE call ROM data) */
        if ((rd8(m, a0 + 0x0010u) & 0x08u) != 0u) { /* 0x064B5E 0x064B64 */
            a1 = a5 + 0x019Eu;                      /* 0x064B66 */
        }
        r->a[1] = a1;

        d0w = rd16(m, a4 + 0x005Au);                /* 0x064B6A */
        r->d[0] = set_word(r->d[0], d0w);
        if ((rd8(m, a4 + 0x005Fu) & 0x02u) != 0u) { /* 0x064B6E 0x064B74 */
            d1w = rd16(m, 0x00064C20u + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x064B76 */
            r->d[1] = set_word(r->d[1], d1w);       /* 0x064B7C 0x064B7E */
        } else {
            d1w = rd16(m, 0x00064BD0u + (uint32_t)((int32_t)(int16_t)d0w * 2)); /* 0x064B80 */
            r->d[1] = set_word(r->d[1], d1w);       /* 0x064B84 0x064B86 */
        }

        push_long(m, r, a0);                        /* 0x064B88 movem.l a0, -(a7) */
        d0w = rd16(m, a4 + 0x004Au);                /* 0x064B8C */
        r->d[0] = set_word(r->d[0], d0w);
        push_long(m, r, 0x00064B96u);               /* 0x064B90 jsr $150ea8.l (ROM data) */
        r->pc = 0x00150EA8u;
        return 0;

L_064B96:
        a0 = rd32(m, r->a[7]);                      /* 0x064B96 movem.l (a7)+, a0 */
        r->a[7] += 4u;
        r->a[0] = a0;
        if ((r->sr & 0x04u) == 0u) {                /* 0x064B9A beq.b $64b9e */
            d1w = (uint16_t)(d1w << 1);             /* 0x064B9C lsl.w #$1, d1 */
            r->d[1] = set_word(r->d[1], d1w);
        }

L_064B9E:
        if ((rd8(m, a0 + 0x0010u) & 0x80u) != 0u) { /* 0x064B9E 0x064BA4 */
            if (entered == 0x00064B96u || entered == 0x00064B9Eu) {
                r->pc = 0x00064BC4u;
                return 0;
            }
            goto L_064BC4;
        }
        d1w = (uint16_t)(d1w << 1);                 /* 0x064BA6 lsl.w #$1, d1 */
        r->d[1] = set_word(r->d[1], d1w);
        wr16(m, a5 - 0x60BEu, d1w);                 /* 0x064BA8 move.w d1, -$60be(a5) */
        wr16(m, a5 - 0x60C4u, rd16(m, a4 + 0x0046u)); /* 0x064BAC move.w $46(a4), -$60c4(a5) */
        wr16(m, a5 - 0x60C2u, rd16(m, a4 + 0x004Au)); /* 0x064BB2 move.w $4a(a4), -$60c2(a5) */
        wr16(m, a5 - 0x60C0u, 0x0093u);             /* 0x064BB8 move.w #$93, -$60c0(a5) */
        push_long(m, r, 0x00064BC4u);               /* 0x064BBE jsr $3a3a.l (ROM data) */
        r->pc = 0x00003A3Au;
        return 0;

L_064BC4:
        r->d[1] = (uint32_t)(int32_t)(int16_t)r->d[1]; /* 0x064BC4 ext.l d1 */
        wr32(m, a1 + 0x0062u, rd32(m, a1 + 0x0062u) + r->d[1]); /* 0x064BC6 add.l d1, $62(a1) */
        if (entered == 0x00064BC4u) {
            r->pc = 0x00064BCAu;
            return 0;
        }
    }

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x064BCA movem.l (a7)+, d0-d1/a1 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->a[1] = rd32(m, save_sp + 8u);
    r->a[7] = sp + 4u;                              /* 0x064BCE rts */
    return 0;
}
