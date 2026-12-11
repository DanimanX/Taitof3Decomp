/* ROM 0x04766A: release the 0x208 collider, arm 0x047682 countdown, and run 0x0474E8..0x047630. */
#include "gl_auto.h"

int Gl_04766A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    r->a[0] = a4 + 0x208u;                                              /* 0x04766A lea.l $208(a4), a0 */
    push_long(m, r, 0x00047674u);                                       /* 0x04766E jsr $30884.l */
    if (Gl_030884(m, r) < 0)
        return -1;
    wr32(m, a4 + 0x1E4u, 0x00047682u);                                  /* 0x047674 move.l #$47682, $1e4(a4) */
    wr16(m, a4 + 0x20Cu, 0x0004u);                                      /* 0x04767C move.w #$4, $20c(a4) */

    wr16(m, a4 + 0x20Cu, 0x0003u);                                      /* 0x047682 subq.w #$1, $20c(a4) ; 0x047686 bpl.w $474e8 */

    /* 0x0474E8 */
    if (rd8(m, a4 + 0x20Eu) == 0u) {                                    /* 0x0474E8 tst.b $20e(a4) ; 0x0474EC bne.b $47526 */
        r->d[0] = rd32(m, a4 + 0x08u) + 0xFFFFD800u;                    /* 0x0474EE..0x0474F4 */
        r->d[1] = rd32(m, a4 + 0x0Cu);                                  /* 0x0474FA addi.l #$0, d1 */
        r->d[2] = rd32(m, a4 + 0x10u) + 0x00000100u;                    /* 0x047500 */
        wr32(m, a4 + 0x1F0u, r->d[0]);                                  /* 0x047506 movem.l d0-d2, $1f0(a4) */
        wr32(m, a4 + 0x1F4u, r->d[1]);
        wr32(m, a4 + 0x1F8u, r->d[2]);
    } else {
        r->d[0] = rd32(m, a4 + 0x1FCu);                                 /* 0x047526 movem.l $1fc(a4), d0-d2 */
        r->d[1] = rd32(m, a4 + 0x200u);
        r->d[2] = rd32(m, a4 + 0x204u);
        wr32(m, a4 + 0x1F0u, rd32(m, a4 + 0x1F0u) + r->d[0]);           /* 0x04752C add.l d0, $1f0(a4) */
        wr32(m, a4 + 0x1F4u, rd32(m, a4 + 0x1F4u) + r->d[1]);           /* 0x047530 add.l d1, $1f4(a4) */
        wr32(m, a4 + 0x1F8u, rd32(m, a4 + 0x1F8u) + r->d[2]);           /* 0x047534 add.l d2, $1f8(a4) */
    }

    r->a[0] = a4 + 0x208u;                                              /* 0x047538 */
    push_long(m, r, 0x00047542u);                                       /* 0x04753C jsr $307f8.l */
    if (Gl_0307F8(m, r) < 0)
        return -1;
    if ((uint16_t)r->d[1] != 0u) {                                      /* 0x047542 beq.b $47564 */
        if (rd8(m, a4 + 0x6Fu) == 0u) {                                 /* 0x047544 */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[1] & 0x3FFFu)); /* 0x04754A..0x04754C */
            w = (uint16_t)(rd16(m, a4 + 0x1E2u) - (uint16_t)r->d[0]);
            wr16(m, a4 + 0x1E2u, w);                                    /* 0x047550 */
            if ((int16_t)w < 0)                                         /* 0x047554 */
                return -1;                                              /* 0x047632 (no capture reaches it yet, not counted) */
        }
        if ((int16_t)rd16(m, a4 + 0x1E8u) < 0)                          /* 0x047558 */
            wr16(m, a4 + 0x1E8u, 1u);                                   /* 0x04755E */
    }

    r->d[3] = 0x2Au;                                                    /* 0x047564 */
    w = rd16(m, a4 + 0x1E8u);                                           /* 0x047566 */
    if ((int16_t)w >= 0) {                                              /* 0x04756A */
        w = (uint16_t)(w - 1u);                                         /* 0x04756C */
        wr16(m, a4 + 0x1E8u, w);
        if ((int16_t)w >= 0)                                            /* 0x047570 */
            r->d[3] = 2u;                                               /* 0x047572 */
    }

    r->d[0] = rd32(m, a4 + 0x1F0u) + 0xFFFFEA00u;                       /* 0x047574..0x04757A */
    r->d[1] = rd32(m, a4 + 0x1F4u) + 0x00000600u;                       /* 0x047580 */
    r->d[2] = rd32(m, a4 + 0x1F8u) + 0xFFFFE800u;                       /* 0x047586 */
    r->a[0] = 0x000C1400u;                                              /* 0x04758C */
    push_long(m, r, 0x00047598u);                                       /* 0x047592 jsr $29ab2.l */
    if (Gl_029AB2(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, a4 + 0x1F0u) + 0xFFFFEC00u;                       /* 0x047598..0x04759E */
    r->d[1] = rd32(m, a4 + 0x1F4u) + 0x00000400u;                       /* 0x0475A4 */
    r->d[2] = rd32(m, a4 + 0x1F8u) + 0xFFFFF000u;                       /* 0x0475AA */
    push_long(m, r, 0x000475B6u);                                       /* 0x0475B0 jsr $29ab2.l */
    if (Gl_029AB2(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, a4 + 0x1F0u) + 0xFFFFEE00u;                       /* 0x0475B6..0x0475BC */
    r->d[1] = rd32(m, a4 + 0x1F4u) + 0x00000200u;                       /* 0x0475C2 */
    r->d[2] = rd32(m, a4 + 0x1F8u) + 0xFFFFF800u;                       /* 0x0475C8 */
    push_long(m, r, 0x000475D4u);                                       /* 0x0475CE jsr $29ab2.l */
    if (Gl_029AB2(m, r) < 0)
        return -1;

    r->d[0] = rd32(m, a4 + 0x1F0u) + 0x00002800u;                       /* 0x0475D4..0x0475DA */
    r->d[1] = rd32(m, a4 + 0x1F4u);
    r->d[2] = rd32(m, a4 + 0x1F8u);
    r->a[0] = 0x000C13F2u;                                              /* 0x0475E0 */
    push_long(m, r, 0x000475ECu);                                       /* 0x0475E6 jsr $29b14.l */
    if (Gl_029B14(m, r) < 0)
        return -1;

    wr8(m, a4 + 0x1EBu, (uint8_t)r->d[4]);                              /* 0x0475EC */
    w = (uint16_t)((r->d[4] & 0xFFu) << 6);                             /* 0x0475F0..0x0475F4 */
    r->d[4] = set_word(r->d[4], w);
    r->a[0] = 0x00035050u;                                              /* 0x0475F6 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, r->a[0] + (uint32_t)(int32_t)(int16_t)w + 0x0Au))); /* 0x0475FC */
    wr16(m, a4 + 0x1ECu, (uint16_t)r->d[0]);                            /* 0x047600 */
    wr16(m, a4 + 0x1EEu, (uint16_t)r->d[1]);

    w = rd16(m, a4 + 0x1E2u);                                           /* 0x047606 */
    r->d[2] = set_word(r->d[2], w);
    if ((int16_t)w < 0) {                                               /* 0x04760A */
        r->a[7] += 4u;                                                  /* 0x047630 rts */
        return 0;
    }

    r->a[0] = a4 + 0x208u;                                              /* 0x04760C */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1ECu);         /* 0x047610 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a4 + 0x1EEu);
    r->d[2] = (r->d[2] << 16) | (r->d[2] >> 16);                        /* 0x047616 swap d2 */
    r->d[2] = set_word(r->d[2], 2u);                                    /* 0x047618 */
    r->d[3] = set_word(r->d[3], 4u);                                    /* 0x04761C */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | rd8(m, a4 + 0x1EBu);            /* 0x047620 */
    r->d[5] = rd32(m, a4 + 0x1F0u);                                     /* 0x047624 */
    r->d[6] = rd32(m, a4 + 0x1F4u);
    r->d[7] = rd32(m, a4 + 0x1F8u);
    push_long(m, r, 0x00047630u);                                       /* 0x04762A jsr $30446.l */
    if (Gl_030446(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                      /* 0x047630 rts */
    return 0;
}
