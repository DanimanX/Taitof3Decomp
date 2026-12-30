/* ROM 0x0A2F4C: divide D0 by (A4)+, clear A0+0xCB, increment 0x41F774, run round/HUD update helpers, and tail-call Pb_0A2E04. */
#include "pb_auto.h"

/* ROM 0x0A81DC: dispatch to P1 (Pb_0A81E8) or P2 (Pb_0A829E) state save based on 0x41F85E. */
static int sub_0A81DC(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) != 1u) {                /* 0x0A81DC..0x0A81E4 cmpi.b #$1, $41f85e.l ; bne.w $a829e */
        return Pb_0A829E(m, r);
    }
    return Pb_0A81E8(m, r);
}

/* ROM 0x0A842A: dispatch to P1 (Pb_0A8436) or P2 (Pb_0A8474) state restore based on 0x41F85E. */
static int sub_0A842A(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F85Eu) != 1u) {                /* 0x0A842A..0x0A8432 cmpi.b #$1, $41f85e.l ; bne.w $a8474 */
        return Pb_0A8474(m, r);
    }
    return Pb_0A8436(m, r);
}

/* ROM 0x0B5062: if 0x40AFE5 == 1, clear 0x41F831/0x41F832 and run AI if 0x41F772 == 2; otherwise tail-call Pb_0B04CA. */
static int sub_0B5062(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0040AFE5u) == 1u) {                /* 0x0B5062..0x0B506A cmpi.b #$1, $40afe5.l ; beq.w $b50be */
        wr8(m, 0x0041F831u, 0u);                    /* 0x0B50BE clr.b $41f831.l */
        wr8(m, 0x0041F832u, 0u);                    /* 0x0B50C4 clr.b $41f832.l */
        if (rd16(m, 0x0041F772u) == 2u) {           /* 0x0B50CA..0x0B50D2 cmpi.w #$2, $41f772.l ; bne.b $b50b8 */
            return -1;                              /* 0x0B50D4..0x0B50F8 (no capture reaches it yet, not counted) */
        }
    }
    return Pb_0B04CA(m, r);                         /* 0x0B506E / 0x0B50B8 jmp $b04ca.l */
}

int Pb_0A2F4C(const f3mem_t *m, f3regs_t *r)
{
    int16_t div;
    int32_t num;
    int rc;

    div = (int16_t)rd16(m, r->a[4]);                /* 0x0A2F4C divs.w (a4)+, d0 */
    r->a[4] += 2u;
    if (div == 0) {
        return -1;
    }
    num = (int32_t)r->d[0];
    {
        int32_t quot = num / (int32_t)div;
        int32_t rem = num % (int32_t)div;
        if (quot >= -32768 && quot <= 32767) {
            r->d[0] = (((uint32_t)(uint16_t)(int16_t)rem) << 16) | (uint16_t)(int16_t)quot;
        }
    }

    wr8(m, r->a[0] + 0xCBu, 0u);                    /* 0x0A2F4E clr.b $cb(a0) */

    push_long(m, r, 0x000A2F58u);                   /* 0x0A2F52 jsr $a842a.l */
    if ((rc = sub_0A842A(m, r)) < 0) return rc;

    wr16(m, 0x0041F774u, (uint16_t)(rd16(m, 0x0041F774u) + 1u)); /* 0x0A2F58 addi.w #$1, $41f774.l */

    push_long(m, r, 0x000A2F66u);                   /* 0x0A2F60 jsr $a81dc.l */
    if ((rc = sub_0A81DC(m, r)) < 0) return rc;

    push_long(m, r, 0x000A2F6Cu);                   /* 0x0A2F66 jsr $8cba6.l */
    if ((rc = Pb_08CBA6(m, r)) < 0) return rc;

    push_long(m, r, 0x000A2F72u);                   /* 0x0A2F6C jsr $8d01a.l */
    if ((rc = Pb_08D01A(m, r)) < 0) return rc;

    push_long(m, r, 0x000A2F78u);                   /* 0x0A2F72 jsr $a1018.l */
    if ((rc = Pb_0A1018(m, r)) < 0) return rc;

    push_long(m, r, 0x000A2F7Eu);                   /* 0x0A2F78 jsr $b2362.l */
    if ((rc = Pb_0B2362(m, r)) < 0) return rc;

    push_long(m, r, 0x000A2F84u);                   /* 0x0A2F7E jsr $b5062.l */
    if ((rc = sub_0B5062(m, r)) < 0) return rc;

    push_long(m, r, 0x000A2F8Au);                   /* 0x0A2F84 jsr $a8f18.l */
    if ((rc = Pb_0A8F18(m, r)) < 0) return rc;

    push_long(m, r, 0x000A2F90u);                   /* 0x0A2F8A jsr $a842a.l */
    if ((rc = sub_0A842A(m, r)) < 0) return rc;

    push_long(m, r, 0x000A2F96u);                   /* 0x0A2F90 jsr $aa012.l */
    if ((rc = Pb_0AA012(m, r)) < 0) return rc;

    push_long(m, r, 0x000A2F9Cu);                   /* 0x0A2F96 jsr $aadec.l */
    if ((rc = Pb_0AADEC(m, r)) < 0) return rc;

    return Pb_0A2E04(m, r);                         /* 0x0A2F9C bra.w $a2e04 */
}
