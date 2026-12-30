/* ROM 0x0AA93E: draw 13 HUD sprite records at 0x41CDF0..0x41CEBF via Pb_002A70, exiting at 0x0AA00C. */
#include "pb_auto.h"

int Pb_0AA93E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 4u;
    uint32_t a0 = 0x0041CDF0u;                      /* 0x0AA942 lea.l $41cdf0.l, a0 */
    uint16_t d0w = 0x000Cu;                         /* 0x0AA948 move.w #$c, d0 */
    int rc;

    r->a[7] = save_sp;                              /* 0x0AA93E movem.l a0, -(a7) */
    wr32(m, save_sp, r->a[0]);
    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0w);

    for (;;) {
        push_word(m, r, 0x0000u);                   /* 0x0AA94C move.w #$0, -(a7) */
        push_word(m, r, rd16(m, a0 + 2u));          /* 0x0AA950 move.w $2(a0), -(a7) */
        push_word(m, r, rd16(m, a0 + 14u));         /* 0x0AA954 move.w $e(a0), -(a7) */
        push_word(m, r, rd16(m, a0 + 12u));         /* 0x0AA958 move.w $c(a0), -(a7) */
        push_word(m, r, 0x0000u);                   /* 0x0AA95C move.w #$0, -(a7) */
        push_long(m, r, rd32(m, a0 + 4u));          /* 0x0AA960 move.l $4(a0), -(a7) */
        push_long(m, r, 0x000AA96Au);               /* 0x0AA964 jsr $2a70.l */
        if ((rc = Pb_002A70(m, r)) < 0) return rc;
        r->a[7] += 14u;                             /* 0x0AA96A lea.l $e(a7), a7 */
        a0 += 0x10u;                                /* 0x0AA96E adda.l #$10, a0 */
        r->a[0] = a0;
        if (d0w == 0u) {                            /* 0x0AA974 dbra d0, $aa94c */
            d0w = 0xFFFFu;
            r->d[0] = set_word(r->d[0], d0w);
            break;
        }
        d0w--;
        r->d[0] = set_word(r->d[0], d0w);
    }

    r->a[0] = rd32(m, save_sp);                     /* 0x0AA978 movem.l (a7)+, a0 */
    r->a[7] = sp;
    /* 0x0AA97C bra.w $aa00c: captured with F3_EXIT=0AA00C F3_INJECT_ABORT=1, SP stays at entry_SP */
    return 0;
}
