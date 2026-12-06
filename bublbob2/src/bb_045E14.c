/* ROM 0x045E14: step each active palette-cycle entry in A5+0x20D6 (count
 * A5+0x20D4): decrement hold timer +0xC and on underflow advance phase +0xE
 * and queue a Line-A 0xA01F (0x0EA2BC -> Bb_0ED85C) DMA copy.
 * Fixed (Codewhale, stack check): Line-A frame: SR word and the PC the handler rewrites (0x0EA2CC) now match the ROM.
 */

#include "bb_auto.h"

int Bb_045E14(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint16_t d0 = (uint16_t)(rd16(m, a5 + 0x20D4u) - 1u); /* 0x045E14-0x045E18 */
    uint32_t a0;

    r->d[0] = set_word(r->d[0], d0);
    if (d0 == 0xFFFFu) {                       /* 0x045E1A bcs $45e72 */
        r->a[7] = sp + 4u;
        return 0;
    }
    a0 = a5 + 0x20D6u;                         /* 0x045E1C lea $20d6(a5),a0 */
    r->a[0] = a0;
    for (;;) {
        uint16_t t = (uint16_t)(rd16(m, a0 + 0x0Cu) - 1u); /* 0x045E20 subq.w #1,$c(a0) */

        wr16(m, a0 + 0x0Cu, t);
        if (t == 0xFFFFu) {                    /* 0x045E24 bcc $45e6a */
            uint32_t d1 = (uint32_t)rd16(m, a0 + 0x0Eu) + 1u; /* 0x045E2A-0x045E30 */
            uint16_t cnt = rd16(m, a0 + 2u);
            uint32_t a1, sv_d0, sv_a0, sv_a6, frame_a6;

            wr16(m, a0 + 0x0Cu, rd16(m, a0));  /* 0x045E26 move.w (a0),$c(a0) */
            d1 = ((d1 % cnt) << 16) | (d1 / cnt); /* 0x045E32 divu.w $2(a0),d1 */
            d1 = (d1 >> 16) | (d1 << 16);      /* 0x045E36 swap d1 */
            r->d[1] = d1;
            wr16(m, a0 + 0x0Eu, (uint16_t)d1); /* 0x045E38 move.w d1,$e(a0) */
            a1 = rd32(m, a0 + 4u);             /* 0x045E3C movea.l $4(a0),a1 */
            r->a[1] = a1;

            sv_d0 = r->d[0];
            sv_a0 = a0;
            sv_a6 = r->a[6];
            r->a[7] = sp - 8u;                 /* 0x045E40 movem.l d0/a0,-(a7) */
            wr32(m, r->a[7] + 0u, sv_d0);
            wr32(m, r->a[7] + 4u, sv_a0);
            /* 0x045E44 pea (a1, d1.w * 4) */
            push_long(m, r, a1 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1 * 4u);
            /* 0x045E48 pea ([$8, a0]) */
            push_long(m, r, rd32(m, a0 + 8u));
            push_word(m, r, cnt);              /* 0x045E4E move.w $2(a0),-(a7) */
            push_word(m, r, 4u);               /* 0x045E52 */
            push_word(m, r, 4u);               /* 0x045E56 */
            push_word(m, r, 4u);               /* 0x045E5A */

            /* 0x045E5E dc.w $a01f -> 0x0EA2BC Line-A handler */
            r->a[7] -= 8u;
            wr16(m, r->a[7] + 0u, 0x2700u);          /* SR at the trap */
            wr32(m, r->a[7] + 2u, 0x00045E62u);
            wr16(m, r->a[7] + 6u, 0x0028u);
            push_long(m, r, sv_a6);            /* 0x0EA2BC link.w a6,#0 */
            frame_a6 = r->a[7];
            r->a[6] = frame_a6;
            r->a[7] -= 8u;                     /* 0x0EA2C0 movem.l d0/a0,-(a7) */
            wr32(m, r->a[7] + 0u, sv_d0);
            wr32(m, r->a[7] + 4u, sv_a0);
            r->d[0] = 0x0000001Fu;             /* 0x0EA2C8-0x0EA2D0 */
            push_long(m, r, 0x000EA2DAu);      /* 0x0EA2D4 jsr 0x0ED85C */
            if (Bb_0ED85C(m, r) < 0)
                return -1;

            r->a[6] = rd32(m, frame_a6);       /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
            r->a[7] = sp - 8u;                 /* 0x045E62 adda.w #$10,a7 */
            r->d[0] = sv_d0;                   /* 0x045E66 movem.l (a7)+,d0/a0 */
            r->a[0] = sv_a0;
        }
        a0 += 0x10u;                           /* 0x045E6A adda.w #$10,a0 */
        r->a[0] = a0;
        d0 = (uint16_t)(d0 - 1u);              /* 0x045E6E dbra d0,$45e20 */
        r->d[0] = set_word(r->d[0], d0);
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[7] = sp + 4u;                         /* 0x045E72 rts */
    return 0;
}
