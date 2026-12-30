/* ROM 0x096994: run one frame of ending/credit scroll sequence and update step timer A5+0x3088 / state A5+0x3084. */
#include "pb_auto.h"

int Pb_096994(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t t;
    int rc;

    if (rd8(m, a5 + 0x30C8u) == 0u) {                   /* 0x096994..0x096998 tst.b $30c8(a5) ; bne.b $969d0 */
        uint8_t idx;

        r->a[0] = 0x00098624u;                          /* 0x09699A lea.l $98624(pc), a0 */
        r->d[0] = set_word(r->d[0], 5u);                /* 0x09699E move.w #$5, d0 */
        push_long(m, r, 0x000969A8u);                   /* 0x0969A2 jsr $8abe0.l */
        rc = Pb_08ABE0(m, r);
        if (rc < 0) {
            return rc;
        }

        r->d[0] = set_word(r->d[0], 5u);                /* 0x0969A8 move.w #$5, d0 */
        push_long(m, r, 0x000969B0u);                   /* 0x0969AC bsr.w $97964 */
        rc = Pb_097964(m, r);
        if (rc < 0) {
            return rc;
        }

        r->a[0] = 0x0009861Cu;                          /* 0x0969B0 lea.l $9861c.l, a0 */
        idx = rd8(m, a5 + 0x308Au);                     /* 0x0969B6..0x0969B8 moveq #$0, d0 ; move.b $308a(a5), d0 */
        r->a[0] = rd32(m, r->a[0] + (uint32_t)idx * 4u); /* 0x0969BC movea.l (a0, d0.w * 4), a0 */
        r->d[0] = set_word(r->d[0], 5u);                /* 0x0969C0 move.w #$5, d0 */
        push_long(m, r, 0x000969CAu);                   /* 0x0969C4 jsr $8abe0.l */
        rc = Pb_08ABE0(m, r);
        if (rc < 0) {
            return rc;
        }

        wr16(m, a5 + 0x3088u, 0x0020u);                 /* 0x0969CA move.w #$20, $3088(a5) */
    }

    wr16(m, a5 + 0x3084u, (uint16_t)(rd16(m, a5 + 0x3084u) + 1u)); /* 0x0969D0 addq.w #$1, $3084(a5) */

    if (rd8(m, a5 + 0x30C8u) == 0u) {                   /* 0x0969D4..0x0969D8 tst.b $30c8(a5) ; bne.b $96a00 */
        push_long(m, r, 0x000969DEu);                   /* 0x0969DA bsr.w $974dc */
        rc = Pb_0974DC(m, r);
        if (rc < 0) {
            return rc;
        }

        push_long(m, r, 0x000969E2u);                   /* 0x0969DE bsr.w $974c0 */
        rc = Pb_0974C0(m, r);
        if (rc < 0) {
            return rc;
        }

        push_long(m, r, 0x000969E6u);                   /* 0x0969E2 bsr.w $96b74 */
        rc = Pb_096B74(m, r);
        if (rc < 0) {
            return rc;
        }

        push_long(m, r, 0x000969EAu);                   /* 0x0969E6 bsr.w $977cc */
        rc = Pb_0977CC(m, r);
        if (rc < 0) {
            return rc;
        }

        push_long(m, r, 0x000969F0u);                   /* 0x0969EA jsr $8a51c.l */
        rc = Pb_08A51C(m, r);
        if (rc < 0) {
            return rc;
        }

        push_long(m, r, 0x000969F4u);                   /* 0x0969F0 bsr.w $97b06 */
        rc = Pb_097B06(m, r);
        if (rc < 0) {
            return rc;
        }

        r->d[0] = 0u;                                   /* 0x0969F4 moveq #$0, d0 */
        push_long(m, r, 0x000969FAu);                   /* 0x0969F6 bsr.w $97bae */
        rc = Pb_097BAE(m, r);
        if (rc < 0) {
            return rc;
        }

        t = (uint16_t)(rd16(m, a5 + 0x3088u) - 1u);     /* 0x0969FA subq.w #$1, $3088(a5) */
        wr16(m, a5 + 0x3088u, t);
        if ((t & 0x8000u) == 0u) {                      /* 0x0969FE bpl.b $96a04 */
            r->a[7] += 4u;                              /* 0x096A04 rts */
            return 0;
        }
    }

    wr16(m, a5 + 0x3084u, (uint16_t)(rd16(m, a5 + 0x3084u) + 1u)); /* 0x096A00 addq.w #$1, $3084(a5) */
    r->a[7] += 4u;                                      /* 0x096A04 rts */
    return 0;
}
