/* ROM 0x09D818: spawn four transition scene tasks (9DCF2, 9E0BE, 9DC3A, 9D878) via Pb_08A49C and set state 9D85A. */
#include "pb_auto.h"

/* ROM 0x09E0BE: initialize task state (A6) to 9E0C6. */
static int sub_09E0BE(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6], 0x0009E0C6u);                  /* 0x09E0BE move.l #$9e0c6, (a6) */
    r->a[7] += 4u;                                  /* 0x09E0C4 rts */
    return 0;
}

/* partial 0x08A49C (not counted): allocate first free object slot (0..127) at A5+0xA10 / A5+0xC10 and invoke task init callback. */
static int sub_08A49C_09D818(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t fn = rd32(m, r->a[7] + 4u);
    uint16_t slot;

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
            uint32_t target = rd32(m, a5 + 0x2410u);
            wr32(m, r->a[6], target);
            push_long(m, r, 0x0008A4C4u);
            switch (target) {
            case 0x0009DCF2u:
                wr32(m, r->a[6], 0x0009DCFAu);
                r->a[7] += 4u;
                break;
            case 0x0009E0BEu:
                if (sub_09E0BE(m, r) < 0) return -1;
                break;
            case 0x0009DC3Au:
                wr32(m, r->a[6], 0x0009DC42u);
                r->a[7] += 4u;
                break;
            case 0x0009D878u:
                wr32(m, r->a[6], 0x0009D880u);
                r->a[7] += 4u;
                break;
            default:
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

int Pb_09D818(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int rc;

    push_long(m, r, 0x0009DCF2u);                   /* 0x09D818 move.l #$9dcf2, -(a7) */
    push_long(m, r, 0x0009D824u);                   /* 0x09D81E jsr $8a49c.l */
    if ((rc = sub_08A49C_09D818(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x09D824 addq.w #$4, a7 */

    push_long(m, r, 0x0009E0BEu);                   /* 0x09D826 move.l #$9e0be, -(a7) */
    push_long(m, r, 0x0009D832u);                   /* 0x09D82C jsr $8a49c.l */
    if ((rc = sub_08A49C_09D818(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x09D832 addq.w #$4, a7 */

    push_long(m, r, 0x0009DC3Au);                   /* 0x09D834 move.l #$9dc3a, -(a7) */
    push_long(m, r, 0x0009D840u);                   /* 0x09D83A jsr $8a49c.l */
    if ((rc = sub_08A49C_09D818(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x09D840 addq.w #$4, a7 */

    push_long(m, r, 0x0009D878u);                   /* 0x09D842 move.l #$9d878, -(a7) */
    push_long(m, r, 0x0009D84Eu);                   /* 0x09D848 jsr $8a49c.l */
    if ((rc = sub_08A49C_09D818(m, r)) < 0) return rc;
    r->a[7] += 4u;                                  /* 0x09D84E addq.w #$4, a7 */

    wr32(m, a5 - 0x03DAu, 0x0009D85Au);             /* 0x09D850 move.l #$9d85a, -$3da(a5) */
    r->a[7] += 4u;                                  /* 0x09D858 rts */
    return 0;
}
