/* ROM 0x0A69F6: hand off round/mode state on match transition (send 0x002220 cmd and copy staged globals). */
#include "pb_auto.h"

int Pb_0A69F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp;
    uint32_t a0;
    uint16_t d0w;
    int rc;

    if (rd8(m, 0x0041F85Eu) == 1u) {                /* 0x0A69F6..0x0A69FE */
        save_sp = r->a[7] - 16u;                    /* 0x0A6A00 movem.l d0-d1/a0-a1,-(a7) */
        r->a[7] = save_sp;
        wr32(m, save_sp + 0u, r->d[0]);
        wr32(m, save_sp + 4u, r->d[1]);
        wr32(m, save_sp + 8u, r->a[0]);
        wr32(m, save_sp + 12u, r->a[1]);

        a0 = 0x00413510u;                           /* 0x0A6A04 */
        r->a[0] = a0;
        r->d[1] = rd32(m, a0 + 0x78u);              /* 0x0A6A0A */
        r->d[0] = set_word(r->d[0], rd16(m, 0x0041F776u)); /* 0x0A6A0E */
        r->a[7] -= 2u;                              /* 0x0A6A14 move.b #$1,-(a7) */
        wr8(m, r->a[7], 1u);
        push_long(m, r, 0x000A6A1Eu);               /* 0x0A6A18 jsr $2220.l */
        if ((rc = Pb_002220(m, r)) < 0) return rc;
        r->a[7] += 2u;                              /* 0x0A6A1E */

        r->d[0] = rd32(m, save_sp + 0u);            /* 0x0A6A20 movem.l (a7)+,d0-d1/a0-a1 */
        r->d[1] = rd32(m, save_sp + 4u);
        r->a[0] = rd32(m, save_sp + 8u);
        r->a[1] = rd32(m, save_sp + 12u);
        r->a[7] += 16u;

        if (rd8(m, 0x0041F868u) != 1u) {            /* 0x0A6A24..0x0A6A2C */
            wr32(m, 0x0041F758u, 0u);               /* 0x0A6A2E */
        }
        a0 = 0x00413410u;                           /* 0x0A6A34 */
        r->a[0] = a0;
        wr8(m, a0 + 0x16u, 0u);                     /* 0x0A6A3A */
        wr8(m, a0 + 0x17u, 0u);                     /* 0x0A6A3E */
        wr32(m, a0 + 0x78u, rd32(m, 0x0041F758u));  /* 0x0A6A42 */
        wr32(m, 0x0041F6B0u, rd32(m, 0x0041F758u)); /* 0x0A6A4A */
    } else {
        save_sp = r->a[7] - 16u;                    /* 0x0A6A56 movem.l d0-d1/a0-a1,-(a7) */
        r->a[7] = save_sp;
        wr32(m, save_sp + 0u, r->d[0]);
        wr32(m, save_sp + 4u, r->d[1]);
        wr32(m, save_sp + 8u, r->a[0]);
        wr32(m, save_sp + 12u, r->a[1]);

        a0 = 0x00413410u;                           /* 0x0A6A5A */
        r->a[0] = a0;
        wr32(m, 0x0041F760u, rd32(m, a0 + 0x78u));  /* 0x0A6A60 */
        r->d[1] = rd32(m, a0 + 0x78u);              /* 0x0A6A68 */
        r->d[0] = set_word(r->d[0], rd16(m, 0x0041F776u)); /* 0x0A6A6C */
        r->a[7] -= 2u;                              /* 0x0A6A72 move.b #$0,-(a7) */
        wr8(m, r->a[7], 0u);
        push_long(m, r, 0x000A6A7Cu);               /* 0x0A6A76 jsr $2220.l */
        if ((rc = Pb_002220(m, r)) < 0) return rc;
        r->a[7] += 2u;                              /* 0x0A6A7C */

        r->d[0] = rd32(m, save_sp + 0u);            /* 0x0A6A7E movem.l (a7)+,d0-d1/a0-a1 */
        r->d[1] = rd32(m, save_sp + 4u);
        r->a[0] = rd32(m, save_sp + 8u);
        r->a[1] = rd32(m, save_sp + 12u);
        r->a[7] += 16u;

        if (rd8(m, 0x0041F868u) != 2u) {            /* 0x0A6A82..0x0A6A8A */
            wr32(m, 0x0041F75Cu, 0u);               /* 0x0A6A8C */
        }
        a0 = 0x00413510u;                           /* 0x0A6A92 */
        r->a[0] = a0;
        wr8(m, a0 + 0x16u, 0u);                     /* 0x0A6A98 */
        wr8(m, a0 + 0x17u, 0u);                     /* 0x0A6A9C */
        wr32(m, 0x0041F764u, rd32(m, a0 + 0x78u));  /* 0x0A6AA0 */
        wr32(m, a0 + 0x78u, rd32(m, 0x0041F75Cu));  /* 0x0A6AA8 */
        wr32(m, 0x0041F6B4u, rd32(m, 0x0041F75Cu)); /* 0x0A6AB0 */
    }

    wr8(m, 0x0041F860u, 0u);                        /* 0x0A6ABA */
    wr8(m, 0x0041F869u, rd8(m, 0x0041F852u));       /* 0x0A6AC0 */
    wr8(m, 0x0041F86Au, rd8(m, 0x0041F853u));       /* 0x0A6ACA */
    wr16(m, 0x0041F76Cu, rd16(m, 0x0041F7E2u));     /* 0x0A6AD4 */
    wr16(m, 0x0041F76Eu, rd16(m, 0x0041F7E4u));     /* 0x0A6ADE */
    wr16(m, 0x0041F772u, rd16(m, 0x0041F7E6u));     /* 0x0A6AE8 */
    wr16(m, 0x0041F780u, rd16(m, 0x0041F7EAu));     /* 0x0A6AF2 */
    wr16(m, 0x0041F77Eu, rd16(m, 0x0041F7E8u));     /* 0x0A6AFC */
    wr16(m, 0x0041F776u, rd16(m, 0x0041F7ECu));     /* 0x0A6B06 */
    wr16(m, 0x0041F7E0u, rd16(m, 0x0041F7EEu));     /* 0x0A6B10 */
    wr8(m, 0x0041F85Fu, rd8(m, 0x0041F85Eu));       /* 0x0A6B1A */
    wr8(m, 0x0040AFCAu, 0u);                        /* 0x0A6B24 */
    wr8(m, 0x0041F865u, rd8(m, 0x0041F866u));       /* 0x0A6B2A */

    if (rd16(m, 0x0041F76Cu) == 3u) {               /* 0x0A6B34..0x0A6B3C */
        d0w = rd16(m, 0x0041F776u);                 /* 0x0A6B48 / 0x0A6B56 */
        r->d[0] = set_word(r->d[0], d0w);
        if (rd8(m, 0x0041F85Eu) == 1u) {            /* 0x0A6B3E..0x0A6B46 */
            wr8(m, 0x0041F859u, (uint8_t)d0w);      /* 0x0A6B4E */
        } else {
            wr8(m, 0x0041F858u, (uint8_t)d0w);      /* 0x0A6B5C */
        }
    }

    r->a[7] += 4u;                                  /* 0x0A6B62 rts */
    return 0;
}
