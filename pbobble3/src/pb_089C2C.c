/* ROM 0x089C2C: draw service/test main menu box, run menu loop yielding at trap #$5, and dispatch selected submenu. */
#include "pb_auto.h"

static void trap5_frame_089C2C(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint16_t sr = (uint16_t)r->sr;

    push_word(m, r, 0x0094u);
    push_long(m, r, ret_pc);
    push_word(m, r, sr);
    r->sr = (uint16_t)((sr & 0x3FFFu) | 0x2000u);
    r->pc = 0x00001108u;
}

int Pb_089C2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    int rc;

    switch (r->pc) {
    case 0x00089C4Au: goto L_089C4A;
    case 0x00089C7Cu: goto L_089C7C;
    default: break;
    }

    a0 = rd32(m, a5 - 0x0438u);                     /* 0x089C2C movea.l -$438(a5), a0 */
    r->a[0] = a0;
    push_long(m, r, a0);                            /* 0x089C30 move.l a0, -(a7) */
    push_word(m, r, 0x0006u);                       /* 0x089C32 move.w #$6, -(a7) */
    push_word(m, r, 0x0005u);                       /* 0x089C36 move.w #$5, -(a7) */
    push_word(m, r, 0x0012u);                       /* 0x089C3A move.w #$12, -(a7) */
    push_long(m, r, 0x00089C44u);                   /* 0x089C3E jsr $5f96.l */
    if ((rc = Pb_005F96(m, r)) < 0) return rc;
    r->a[7] += 10u;                                 /* 0x089C44 lea.l $a(a7), a7 */
    /* Pb_005F96 clears X during loop arithmetic and leaves CCR = N (0x08) at 0x006040. */
    r->sr = (uint16_t)((r->sr & ~0x001Fu) | 0x0008u);

L_089C48:
    trap5_frame_089C2C(m, r, 0x00089C4Au);          /* 0x089C48 trap #$5 */
    return 0;

L_089C4A:
    a0 = rd32(m, a5 - 0x0438u);                     /* 0x089C4A movea.l -$438(a5), a0 */
    r->a[0] = a0;
    push_long(m, r, 0x0008A266u);                   /* 0x089C4E move.l #$8a266, -(a7) */
    push_long(m, r, a0);                            /* 0x089C54 move.l a0, -(a7) */
    push_word(m, r, 0x0005u);                       /* 0x089C56 move.w #$5, -(a7) */
    push_word(m, r, 0x0008u);                       /* 0x089C5A move.w #$8, -(a7) */
    push_word(m, r, 0x0003u);                       /* 0x089C5E move.w #$3, -(a7) */
    push_long(m, r, 0x00089C68u);                   /* 0x089C62 jsr $6088.l */
    if ((rc = Pb_006088(m, r)) < 0) return rc;
    r->a[7] += 14u;                                 /* 0x089C68 lea.l $e(a7), a7 */

    if ((int32_t)r->d[0] < 0) {                     /* 0x089C6C..0x089C6E tst.l d0 ; bmi.w $89c82 */
        r->pc = rd32(m, r->a[7]);                   /* 0x089C82 rts */
        r->a[7] += 4u;
        return 0;
    }
    if (r->d[0] == 0u) {                            /* 0x089C72 beq.b $89c48 */
        r->sr = (uint16_t)((r->sr & ~0x001Fu) | 0x0004u);
        goto L_089C48;
    }
    {
        uint32_t ptr = rd32(m, a5 - 0x0438u) + 4u;
        wr32(m, a5 - 0x0438u, ptr);                 /* 0x089C74 addq.l #$4, -$438(a5) */
        r->a[0] = r->d[0];                          /* 0x089C78 movea.l d0, a0 */
        push_long(m, r, 0x00089C7Cu);               /* 0x089C7A jsr (a0) */
        if (r->a[0] == 0x00089CD2u) {
            r->pc = 0x00089CD2u;
            return Pb_089CD2(m, r);
        }
        if (r->a[0] == 0x00089DC0u) {
            r->pc = 0x00089DC0u;
            return Pb_089DC0(m, r);
        }
        return -1;
    }

L_089C7C:
    {
        uint32_t ptr = rd32(m, a5 - 0x0438u) - 4u;
        wr32(m, a5 - 0x0438u, ptr);                 /* 0x089C7C subq.l #$4, -$438(a5) */
        r->sr &= ~0x001Fu;
        if (ptr == 0u) r->sr |= 0x0004u;
        if ((ptr & 0x80000000u) != 0u) r->sr |= 0x0008u;
        goto L_089C48;                              /* 0x089C80 bra.b $89c48 */
    }
}
