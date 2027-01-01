/* ROM 0x0938B8: spawn 2 animated sprite objects via Pb_08A49C/Pb_093E16, set A4+0x2A timer to 0x21B, and advance state (A6) to 93922. */
#include "pb_auto.h"

/* partial 0x08A49C (not counted): allocate first free object slot (0..127) at A5+0xA10 / A5+0xC10 and invoke Pb_093E16 (missing from Pb_08A49C switch). */
static int sub_08A49C_093E16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);
    uint16_t slot;

    if (fn != 0x00093E16u) {
        return Pb_08A49C(m, r);
    }

    wr32(m, a5 + 0x2410u, fn);
    push_word(m, r, rd16(m, a5 + 0x2414u));

    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->a[4]);
    wr32(m, r->a[7] + 4u, r->a[6]);

    r->a[6] = a5 + 0x0A10u;
    r->a[4] = a5 + 0x0C10u;
    wr16(m, a5 + 0x2414u, 0u);

    for (;;) {
        if (rd32(m, r->a[6]) == 0u) {
            wr32(m, r->a[6], fn);
            push_long(m, r, 0x0008A4C4u);
            if (Pb_093E16(m, r) < 0) {
                return -1;
            }
            break;
        }
        r->a[6] += 4u;
        r->a[4] += 0x30u;
        slot = (uint16_t)(rd16(m, a5 + 0x2414u) + 1u);
        wr16(m, a5 + 0x2414u, slot);
        if ((int16_t)slot >= 0x80) {
            break;
        }
    }

    r->a[4] = rd32(m, r->a[7] + 0u);
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    wr16(m, a5 + 0x2414u, rd16(m, r->a[7]));
    r->a[7] += 2u;
    r->a[7] += 4u;
    return 0;
}

int Pb_0938B8(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->a[0] = 0x000941E8u;                          /* 0x0938B8 lea.l $941e8(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x0160u);           /* 0x0938BC move.w #$160, d0 */
    r->d[1] = set_word(r->d[1], 0x00B0u);           /* 0x0938C0 move.w #$b0, d1 */
    r->d[2] = 0xFFFF0000u;                          /* 0x0938C4 move.l #$ffff0000, d2 */
    r->d[3] = 0u;                                   /* 0x0938CA moveq #$0, d3 */
    r->d[4] = 1u;                                   /* 0x0938CC moveq #$1, d4 */
    r->d[5] = set_word(r->d[5], 0x01B0u);           /* 0x0938CE move.w #$1b0, d5 */
    r->d[6] = 1u;                                   /* 0x0938D2 moveq #$1, d6 */
    r->d[7] = set_word(r->d[7], 0x0000u);           /* 0x0938D4 move.w #$0, d7 */
    push_long(m, r, 0x00093E16u);                   /* 0x0938D8 move.l #$93e16, -(a7) */
    push_long(m, r, 0x000938E4u);                   /* 0x0938DE jsr $8a49c.l */
    if ((rc = sub_08A49C_093E16(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x0938E4 addq.w #$4, a7 */

    r->a[0] = 0x000941E8u;                          /* 0x0938E6 lea.l $941e8(pc), a0 */
    r->d[0] = set_word(r->d[0], 0x0160u);           /* 0x0938EA move.w #$160, d0 */
    r->d[1] = set_word(r->d[1], 0x00B0u);           /* 0x0938EE move.w #$b0, d1 */
    r->d[2] = 0xFFFF0000u;                          /* 0x0938F2 move.l #$ffff0000, d2 */
    r->d[3] = 0u;                                   /* 0x0938F8 moveq #$0, d3 */
    r->d[4] = 1u;                                   /* 0x0938FA moveq #$1, d4 */
    r->d[5] = set_word(r->d[5], 0x01B1u);           /* 0x0938FC move.w #$1b1, d5 */
    r->d[6] = 1u;                                   /* 0x093900 moveq #$1, d6 */
    r->d[7] = set_word(r->d[7], 0x003Cu);           /* 0x093902 move.w #$3c, d7 */
    push_long(m, r, 0x00093E16u);                   /* 0x093906 move.l #$93e16, -(a7) */
    push_long(m, r, 0x00093912u);                   /* 0x09390C jsr $8a49c.l */
    if ((rc = sub_08A49C_093E16(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x093912 addq.w #$4, a7 */

    wr16(m, r->a[4] + 0x2Au, 0x021Bu);              /* 0x093914 move.w #$21b, $2a(a4) */
    wr32(m, r->a[6], 0x00093922u);                  /* 0x09391A move.l #$93922, (a6) */
    r->a[7] += 4u;                                  /* 0x093920 rts */
    return 0;
}
