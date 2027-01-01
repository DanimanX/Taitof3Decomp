/* ROM 0x009F1A: display service-mode EXIT "SAVE MODIFIED DATA" prompt via Pb_00A24C; on YES (D0==0), commit EEPROM via Pb_000C30 and jump to reset at 0005AC, otherwise clear screen and return. */
#include "pb_auto.h"

int Pb_009F1A(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    switch (r->pc) {
    case 0x00009F64u: goto L_009F64;
    default: break;
    }

    push_long(m, r, 0x00009F20u);                   /* 0x009F1A jsr $5830.l */
    if ((rc = Pb_005830(m, r)) < 0) return rc;

    push_word(m, r, 0x0005u);                       /* 0x009F20 move.w #$5, -(a7) */
    push_long(m, r, 0x0061C1A4u);                   /* 0x009F24 pea.l $61c1a4.l */
    push_long(m, r, 0x000318C8u);                   /* 0x009F2A pea.l $318c8.l */
    push_long(m, r, 0x00009F36u);                   /* 0x009F30 jsr $5688.l */
    if ((rc = Pb_005688(m, r)) < 0) return rc;
    r->a[7] += 0x0Au;                               /* 0x009F36 lea.l $a(a7), a7 */

    if (rd16(m, 0x00407B58u) == 1u) {               /* 0x009F3A..0x009F42 cmpi.w #$1, $407b58.l ; bne.b $9f5e */
        push_word(m, r, 0x0008u);                   /* 0x009F44 move.w #$8, -(a7) */
        push_long(m, r, 0x0061C318u);               /* 0x009F48 pea.l $61c318.l */
        push_long(m, r, 0x000318CDu);               /* 0x009F4E pea.l $318cd.l */
        push_long(m, r, 0x00009F5Au);               /* 0x009F54 jsr $5688.l */
        if ((rc = Pb_005688(m, r)) < 0) return rc;
        r->a[7] += 0x0Au;                           /* 0x009F5A lea.l $a(a7), a7 */
    }

    push_long(m, r, 0x00009F64u);                   /* 0x009F5E jsr $a24c.l */
    r->pc = 0x0000A24Cu;
    return Pb_00A24C(m, r);

L_009F64:
    if (r->d[0] == 0u) {                            /* 0x009F64..0x009F66 tst.l d0 ; bne.b $9f74 */
        push_long(m, r, 0x00009F6Eu);               /* 0x009F68 jsr $c30.l */
        if ((rc = Pb_000C30(m, r)) < 0) return rc;
        push_long(m, r, 0x00009F74u);               /* 0x009F6E jsr $5ac.l */
        r->pc = 0x000005ACu;                        /* 0005AC resets/halts hardware; stop before entering */
        return 0;
    }

    push_long(m, r, 0x00009F7Au);                   /* 0x009F74 jsr $5830.l */
    if ((rc = Pb_005830(m, r)) < 0) return rc;
    r->pc = 0x00009F7Au;                            /* 0x009F7A rts */
    return 0;
}
