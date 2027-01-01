/* ROM 0x089F36: enqueue 4-bank palette transfers per entry in table -(0x414)(A5)[D0-1] via Pb_002E0E. */
#include "pb_auto.h"

/* Enqueue one 16-color palette bank transfer via Pb_002E0E and advance bank/source. */
static int enqueue_pal_bank(const f3mem_t *m, f3regs_t *r, uint16_t *d1w, uint32_t *d2, uint32_t ret_pc)
{
    int rc;

    r->d[1] = set_word(r->d[1], *d1w);
    r->d[2] = *d2;
    push_word(m, r, 0x0010u);
    push_word(m, r, *d1w);
    push_long(m, r, *d2);
    push_long(m, r, ret_pc);
    if ((rc = Pb_002E0E(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 8u;
    *d1w = (uint16_t)(*d1w + 1u);
    *d2 += 0x40u;
    return 0;
}

int Pb_089F36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t saved_d2 = r->d[2];
    uint32_t d0, a0, a1, d2;
    uint16_t d1w, d7w;
    int rc;

    push_long(m, r, saved_d2);                      /* 0x089F36 movem.l d2, -(a7) */
    d0 = (r->d[0] - 1u) << 2;                       /* 0x089F3A..0x089F40 subq.l #$1, d0; movea.l -$414(a5), a0; lsl.l #$2, d0 */
    a0 = rd32(m, a5 - 0x0414u);                     /* 0x089F3C movea.l -$414(a5), a0 */
    a1 = rd32(m, a0 + d0);                          /* 0x089F42 movea.l (a0, d0.l), a1 */
    d1w = rd16(m, a5 - 0x0400u);                    /* 0x089F46 move.w -$400(a5), d1 */
    d7w = rd16(m, a1);                              /* 0x089F4A move.w (a1)+, d7 */
    a1 += 2u;

    r->d[0] = d0;
    r->a[0] = a0;

    for (;;) {
        d2 = rd32(m, a1);                           /* 0x089F4C move.l (a1)+, d2 */
        a1 += 4u;

        if ((rc = enqueue_pal_bank(m, r, &d1w, &d2, 0x00089F5Cu)) < 0) return rc; /* 0x089F4E..0x089F62 */
        if ((rc = enqueue_pal_bank(m, r, &d1w, &d2, 0x00089F76u)) < 0) return rc; /* 0x089F68..0x089F7C */
        if ((rc = enqueue_pal_bank(m, r, &d1w, &d2, 0x00089F90u)) < 0) return rc; /* 0x089F82..0x089F96 */
        if ((rc = enqueue_pal_bank(m, r, &d1w, &d2, 0x00089FAAu)) < 0) return rc; /* 0x089F9C..0x089FB0 */

        d7w = (uint16_t)(d7w - 1u);                 /* 0x089FB6 dbra d7, $89f4c */
        if (d7w == 0xFFFFu) {
            break;
        }
    }

    r->d[1] = set_word(r->d[1], d1w);
    r->d[7] = set_word(r->d[7], d7w);
    r->a[1] = a1;
    r->d[2] = rd32(m, r->a[7]);                     /* 0x089FBA movem.l (a7)+, d2 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x089FBE rts */
    return 0;
}
