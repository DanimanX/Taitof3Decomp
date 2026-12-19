/* ROM 0x03CF60: check input button state and position delta for a command input */
#include "kk_auto.h"

int Kk_03CF60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a3 = r->a[3], a5 = r->a[5];
    uint32_t d0, d1;
    int32_t  d7 = (int32_t)r->d[7];

    /* 03CF60: btst.b #$4, $0(a2) */
    if (rd8(m, a2 + 0) & 0x10) {
        /* 03CF68: btst.b #$2, $1(a2) */
        if (rd8(m, a2 + 1) & 0x04)
            goto ret_ff;
    }

    /* 03CF70: btst.b #$4, $2(a2) */
    if (rd8(m, a2 + 2) & 0x10)
        goto ret_00;

    /* 03CF78: move.w $0(a2), d0 */
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a2 + 0);

    /* 03CF7C: btst.b #$9, d7 */
    if (d7 & 0x0200) {
        /* 03CF82: andi.w #$fffb, d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 & 0xFFFB);
    }

    /* 03CF86: andi.w #$a004, d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 & 0xA004);
    if (d0 & 0xFFFF)
        goto ret_00;

    /* 03CF8C: btst.b #$5, $3161(a5) */
    if (rd8(m, a5 + 0x3161) & 0x20) {
        /* 03CF94: btst.b #$4, $67(a2) */
        if (!(rd8(m, a2 + 0x67) & 0x10))
            goto ret_ff;
        /* 03CF9C: btst.b #$0, $69(a2) */
        if (!(rd8(m, a2 + 0x69) & 0x01))
            goto ret_ff;
        goto ret_00;
    }

    /* 03CFA6: tst.b $1(a3) */
    {
        int8_t v = (int8_t)rd8(m, a3 + 1);
        if (v >= 0)
            goto check_pos;
    }

    /* 03CFAC: btst.b #$0, $c(a3) */
    d0 = (rd8(m, a3 + 0x0C) & 0x01) ? 0u : 1u;   /* seq.b d0 */
    d0 = (d0 + 3u) & 0xFF;                         /* addq.b #$3, d0 */
    /* 03CFB6: btst.l d0, $67(a2) */
    if (rd8(m, a2 + 0x67) & (1u << (d0 & 7u)))
        goto ret_00;
    goto ret_ff;

check_pos:
    /* 03CFC4: tst.w d7 */
    if (d7 >= 0) {
        /* 03CFC8: btst.b #$7, $0(a3) */
        if (rd8(m, a3 + 0) & 0x80)
            goto path_3cff8;
    }

    /* 03CFD0: move.w $4(a3), d0 */
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a3 + 4);
    /* 03CFD4: sub.w $4(a2), d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - rd16(m, a2 + 4));

    if ((d0 & 0xFFFF) != 0) {
        /* 03CFEA: smi.b d0 */
        d0 = ((d0 & 0x80) != 0) ? 0u : 1u;
        d0 = (d0 + 3u) & 0xFF;                     /* addq.b #$3, d0 */
        /* 03CFEE: btst.l d0, $67(a2) */
        if (rd8(m, a2 + 0x67) & (1u << (d0 & 7u)))
            goto ret_00;
        goto ret_ff;
    }

    /* 03CFDA: move.b $67(a2), d0 */
    d0 = rd8(m, a2 + 0x67);
    d0 |= 0xF3;                                    /* ori.b #$f3, d0 */
    d0 = (d0 + 1u) & 0xFF;                         /* addq.b #$1, d0 */
    if (d0 == 0)
        goto ret_00;
    goto ret_ff;

path_3cff8:
    /* 03CFF8: moveq #$8, d0 */
    d0 = 8;
    /* 03CFFA: btst.b #$0, $c(a3) */
    if (!(rd8(m, a3 + 0x0C) & 0x01))
        d0 = (uint16_t)(-(int16_t)d0);             /* neg.w d0 */
    /* 03D004: add.w $4(a3), d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + rd16(m, a3 + 4));
    /* 03D008: sub.w $4(a2), d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - rd16(m, a2 + 4));
    /* 03D00C: smi.b d0 */
    d0 = ((d0 & 0x80) != 0) ? 0u : 1u;
    d0 = (d0 + 3u) & 0xFF;                         /* addq.b #$3, d0 */
    /* 03D010: btst.l d0, $67(a2) */
    if (rd8(m, a2 + 0x67) & (1u << (d0 & 7u)))
        goto ret_00;
    /* 03D016: subq.w #$2, d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 - 2u);
    /* 03D018: btst.b #$0, $c(a3) */
    d1 = (rd8(m, a3 + 0x0C) & 0x01) ? 0u : 1u;    /* seq.b d1 */
    d0 = (d0 & 0xFFFFFF00u) | ((d0 + d1) & 0xFF);  /* add.b d1, d0 */
    /* 03D022: seq.b $4487(a5) */
    wr8(m, a5 + 0x4487, (uint8_t)((d0 & 0xFF) == 0 ? 1u : 0u));
    goto ret_ff;

ret_00:
    r->d[0] = 0;                                   /* moveq #$0, d0 */
    r->a[7] = r->a[7] + 4u;
    return 0;

ret_ff:
    r->d[0] = 0xFFFFFFFF;                          /* moveq #$ff, d0 */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
