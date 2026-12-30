/* ROM 0x099EB0: fade each palette in zero-terminated list (A0)+ via Pb_003020 starting at slot (A4+0x22) with speed D0.w. */
#include "pb_auto.h"

int Pb_099EB0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = rd16(m, a4 + 0x22u);             /* 0x099EB0 move.w $22(a4), d1 */
    int rc;

    r->d[1] = set_word(r->d[1], d1w);

    for (;;) {
        uint32_t d2 = rd32(m, a0);                  /* 0x099EB4 move.l (a0)+, d2 */
        a0 += 4u;
        r->a[0] = a0;
        r->d[2] = d2;
        if (d2 == 0u) {                             /* 0x099EB6 beq.b $99ed8 */
            break;
        }

        push_long(m, r, r->d[0]);                   /* 0x099EB8 movem.l d0, -(a7) */
        push_word(m, r, 0x0010u);                   /* 0x099EBC move.w #$10, -(a7) */
        push_word(m, r, d0w);                       /* 0x099EC0 move.w d0, -(a7) */
        push_word(m, r, d1w);                       /* 0x099EC2 move.w d1, -(a7) */
        push_long(m, r, d2);                        /* 0x099EC4 move.l d2, -(a7) */
        push_long(m, r, 0x00099ECCu);               /* 0x099EC6 jsr $3020.l */
        if ((rc = Pb_003020(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 10u;                             /* 0x099ECC lea.l $a(a7), a7 */
        r->d[0] = rd32(m, r->a[7]);                 /* 0x099ED0 movem.l (a7)+, d0 */
        r->a[7] += 4u;
        d0w = (uint16_t)r->d[0];
        d1w = (uint16_t)(d1w + 1u);                 /* 0x099ED4 addq.w #$1, d1 */
        r->d[1] = set_word(r->d[1], d1w);
    }

    r->a[7] += 4u;                                  /* 0x099ED8 rts */
    return 0;
}
