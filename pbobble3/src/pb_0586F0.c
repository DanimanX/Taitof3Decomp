/* ROM 0x0586F0: loop body tail of unreachable 0x0586D8; fade 2 palettes via Pb_0030BC using (A4)+ selector bytes, 0x41F84E bits, A2 targets and A3 source tables, then pop d0/d7/a2-a4 and rts. */
#include "pb_auto.h"

int Pb_0586F0(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    for (;;) {
        uint16_t d0w;
        uint16_t d7w;
        int16_t diff;
        uint16_t ccr;

        r->a[0] = rd32(m, r->a[4]);                 /* 0x0586F0 movea.l (a4)+, a0 */
        r->a[4] += 4u;
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[0]); /* 0x0586F2 move.b (a0), d0 */
        d0w = (uint16_t)(r->d[0] & 0x000Fu);        /* 0x0586F4 andi.w #$f, d0 */
        d0w = (uint16_t)(d0w + d0w);                /* 0x0586F8 add.w d0, d0 */
        if ((rd8(m, 0x0041F84Eu) & (uint8_t)(1u << (r->d[7] & 7u))) != 0u) { /* 0x0586FA..0x058700 btst.l d7, $41f84e.l ; beq.b $58704 */
            d0w = (uint16_t)(d0w + (uint16_t)r->d[7]); /* 0x058702 add.w d7, d0 */
        }
        r->d[0] = set_word(r->d[0], d0w);

        push_word(m, r, 0x0010u);                   /* 0x058704 move.w #$10, -(a7) */
        push_word(m, r, 0x0005u);                   /* 0x058708 move.w #$5, -(a7) */
        push_word(m, r, rd16(m, (uint32_t)(r->a[2] + (int32_t)(int16_t)(uint16_t)r->d[7] * 2))); /* 0x05870C move.w (a2, d7.w * 2), -(a7) */
        push_long(m, r, rd32(m, (uint32_t)(r->a[3] + (int32_t)(int16_t)d0w * 4))); /* 0x058710 move.l (a3, d0.w * 4), -(a7) */
        push_long(m, r, 0x0005871Au);               /* 0x058714 jsr $30bc.l */
        if ((rc = Pb_0030BC(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 10u;                             /* 0x05871A lea.l $a(a7), a7 */

        d7w = (uint16_t)((uint16_t)r->d[7] + 1u);   /* 0x05871E addq.w #$1, d7 */
        r->d[7] = set_word(r->d[7], d7w);

        diff = (int16_t)d7w - 2;                    /* 0x058720 cmpi.w #$2, d7 */
        ccr = 0u;
        if ((uint16_t)diff == 0u) ccr |= 0x04u;
        if (((uint16_t)diff & 0x8000u) != 0u) ccr |= 0x08u;
        if ((((d7w ^ 2u) & (d7w ^ (uint16_t)diff)) & 0x8000u) != 0u) ccr |= 0x02u;
        if (d7w < 2u) ccr |= 0x01u;
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | ccr);

        if (diff < 0) {                             /* 0x058724 blt.b $586f0 */
            continue;
        }
        break;
    }

    {
        uint32_t sp = r->a[7];                      /* 0x058726 movem.l (a7)+, d0/d7/a2-a4 */
        r->d[0] = rd32(m, sp + 0u);
        r->d[7] = rd32(m, sp + 4u);
        r->a[2] = rd32(m, sp + 8u);
        r->a[3] = rd32(m, sp + 12u);
        r->a[4] = rd32(m, sp + 16u);
        r->a[7] = sp + 20u;
    }
    r->pc = 0x0005872Au;                            /* 0x05872A rts */
    return 0;
}
