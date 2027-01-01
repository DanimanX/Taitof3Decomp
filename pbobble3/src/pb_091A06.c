/* ROM 0x091A06: (0x091A06 is the displacement word $3022 of 0x091A04 seq.b $3022(a5) in coroutine step 0x000919F6..0x091A78): set 0x3022(A5) from D6.w==0, fade in stage palettes when D6.w==0, load stage palette via Pb_08CD22, save D4-D7 to (A4), and set resume PC (A6)=0x00091A7A. */
#include "pb_auto.h"

/* Helper for 0x093802 (not in pb_auto.h; not counted here): load 0x094958 into A0 and call Pb_08ABE0. */
static int helper_093802(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    r->a[0] = 0x00094958u;
    push_long(m, r, 0x0009380Cu);
    if ((rc = Pb_08ABE0(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;
    return 0;
}

int Pb_091A06(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w, d1w;
    int rc;

    switch (r->pc) {
    case 0x091A02u: goto L_091A02;
    default: break;
    }

L_091A02:
    /* 0x091A02 tst.w d6 ; 0x091A04 seq.b $3022(a5) (0x091A06 is the $3022 displacement word of this instruction) */
    wr8(m, a5 + 0x3022u, ((uint16_t)r->d[6] == 0u) ? 0xFFu : 0x00u);

    if ((uint16_t)r->d[6] == 0u) {                  /* 0x091A08 bne.w $91a4a */
        push_word(m, r, 0x0010u);                   /* 0x091A0C move.w #$10, -(a7) */
        push_word(m, r, 0x0006u);                   /* 0x091A10 move.w #$6, -(a7) */
        push_word(m, r, 0x01ACu);                   /* 0x091A14 move.w #$1ac, -(a7) */
        push_long(m, r, 0x00085174u);               /* 0x091A18 move.l #$85174, -(a7) */
        push_long(m, r, 0x00091A24u);               /* 0x091A1E jsr $3020.l */
        if ((rc = Pb_003020(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 10u;                             /* 0x091A24 lea.l $a(a7), a7 */

        push_word(m, r, 0x0010u);                   /* 0x091A28 move.w #$10, -(a7) */
        push_word(m, r, 0x0006u);                   /* 0x091A2C move.w #$6, -(a7) */
        push_word(m, r, 0x01ADu);                   /* 0x091A30 move.w #$1ad, -(a7) */
        push_long(m, r, 0x000851B4u);               /* 0x091A34 move.l #$851b4, -(a7) */
        push_long(m, r, 0x00091A40u);               /* 0x091A3A jsr $3020.l */
        if ((rc = Pb_003020(m, r)) < 0) {
            return rc;
        }
        r->a[7] += 10u;                             /* 0x091A40 lea.l $a(a7), a7 */

        push_long(m, r, 0x00091A4Au);               /* 0x091A44 jsr $93802.l */
        if ((rc = helper_093802(m, r)) < 0) {
            return rc;
        }
    }

    d0w = (uint16_t)r->d[4];                        /* 0x091A4A move.w d4, d0 */
    d1w = 0u;                                       /* 0x091A4C move.w #$0, d1 */
    if (rd16(m, a5 + 0x305Au) != 0u) {              /* 0x091A50..0x091A54 tst.w $305a(a5) ; beq.b $91a5c */
        d0w = (uint16_t)r->d[7];                    /* 0x091A56 move.w d7, d0 */
        d1w = 3u;                                   /* 0x091A58 move.w #$3, d1 */
    }
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], 6u);                /* 0x091A5C move.w #$6, d2 */

    r->a[7] -= 16u;                                 /* 0x091A60 movem.l d4-d7, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[4]);
    wr32(m, r->a[7] + 4u, r->d[5]);
    wr32(m, r->a[7] + 8u, r->d[6]);
    wr32(m, r->a[7] + 12u, r->d[7]);
    push_long(m, r, 0x00091A6Au);                   /* 0x091A64 jsr $8cd22.l */
    if ((rc = Pb_08CD22(m, r)) < 0) {
        return rc;
    }
    r->d[4] = rd32(m, r->a[7] + 0u);                /* 0x091A6A movem.l (a7)+, d4-d7 */
    r->d[5] = rd32(m, r->a[7] + 4u);
    r->d[6] = rd32(m, r->a[7] + 8u);
    r->d[7] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;

    wr32(m, r->a[4] + 0u, r->d[4]);                 /* 0x091A6E movem.l d4-d7, (a4) */
    wr32(m, r->a[4] + 4u, r->d[5]);
    wr32(m, r->a[4] + 8u, r->d[6]);
    wr32(m, r->a[4] + 12u, r->d[7]);
    wr32(m, r->a[6], 0x00091A7Au);                  /* 0x091A72 move.l #$91a7a, (a6) */
    r->pc = rd32(m, r->a[7]);                       /* 0x091A78 rts */
    r->a[7] += 4u;
    return 0;
}
