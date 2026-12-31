/* partial 0x064454: check proximity of active slots to P1/P2 anchors via Pb_0643F8 and flag A1+0x846 when |dx| <= 0x16. */
#include "pb_auto.h"

static int sub16_gt_064454(uint16_t lhs, uint16_t rhs)
{
    uint16_t res = (uint16_t)(lhs - rhs);
    int n = (res & 0x8000u) != 0u;
    int z = (res == 0u);
    int v = (((lhs ^ rhs) & (lhs ^ res)) & 0x8000u) != 0u;
    return !z && (n == v);
}

static int check_anchor(const f3mem_t *m, f3regs_t *r, uint32_t anchor, uint32_t ret_pc)
{
    uint16_t dx;
    int rc;

    r->a[1] = anchor;                               /* 0x06445C / 0x064488 lea <off>(a5), a1 */
    r->d[0] = set_word(r->d[0], rd16(m, anchor + 0x00BAu)); /* 0x064460 / 0x06448C move.w $ba(a1), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, anchor + 0x0066u)); /* 0x064464 / 0x064490 move.w $66(a1), d1 */
    r->d[6] = set_word(r->d[6], rd16(m, anchor + 0x006Au)); /* 0x064468 / 0x064494 move.w $6a(a1), d6 */
    push_long(m, r, ret_pc);                        /* 0x06446C / 0x064498 bsr $643f8 */
    rc = Pb_0643F8(m, r);
    if (rc < 0) {
        return rc;
    }

    dx = (uint16_t)r->d[0];                         /* 0x06446E / 0x06449C tst.w d0 */
    if ((int16_t)dx < 0) {                          /* 0x064470 / 0x06449E bge.b */
        dx = (uint16_t)(0u - dx);                   /* 0x064472 / 0x0644A0 neg.w d0 */
        r->d[0] = set_word(r->d[0], dx);
    }
    if (!sub16_gt_064454(dx, 0x0016u)) {            /* 0x064474..0x064478 / 0x0644A2..0x0644A6 cmpi.w #$16, d0 ; bgt.b */
        wr16(m, anchor + 0x0846u, 1u);              /* 0x06447A / 0x0644A8 move.w #$1, $846(a1) */
    }
    return 0;
}

int Pb_064454(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t flags = rd8(m, a5 - 0x6105u);
    int rc;

    if ((flags & 0x01u) != 0u) {                    /* 0x064454..0x06445A btst.b #$0, -$6105(a5) ; beq.b $64480 */
        rc = check_anchor(m, r, a5 - 0x073Eu, 0x0006446Eu);
        if (rc < 0) {
            return rc;
        }
    }

    if ((flags & 0x02u) != 0u) {                    /* 0x064480..0x064486 btst.b #$1, -$6105(a5) ; beq.b $644ae */
        rc = check_anchor(m, r, a5 + 0x019Eu, 0x0006449Cu);
        if (rc < 0) {
            return rc;
        }
    }

    /* 0x0644B0..0x064562: unreachable sub-routines merged past 0x0644AE rts calling data addresses 0x003A3A, 0x0BD7DA, 0x0BD844 (not counted). */
    r->a[7] += 4u;                                  /* 0x0644AE rts */
    return 0;
}
