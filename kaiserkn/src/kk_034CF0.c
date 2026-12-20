/* ROM 0x034CF0: poll Kk_0347FC; if >=0 set A2+0x58=1 and yield via 0x02A8A2; else call Kk_02ACB4 and if >=0x40 set A2+0x58=1 and yield via 0x02A8A2; else re-poll Kk_0347FC and exit to 0x0337C8 if zero, or call Kk_02A770, clear A2+0x58, and yield via 0x02A8A2 (jsr $A86). */
#include "kk_auto.h"

static int sKk_02A8A2_yield(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1,-(a7) */
    push_long(m, r, 0x0002A8AAu);                                  /* 0x02A8A6 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}

int Kk_034CF0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    switch (r->pc) {
    case 0x00034CF0u:
        goto L_034CF0;
    default:
        return -1;
    }

L_034CF0:
    push_long(m, r, 0x00034CF4u);                                  /* 0x034CF0 jsr $347fc(pc) */
    if (Kk_0347FC(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] >= 0) {                         /* 0x034CF4 bmi.w $34d08 */
        wr16(m, a2 + 0x58u, 1u);                                   /* 0x034CF8 move.w #$1,$58(a2) */
        push_long(m, r, 0x00034D04u);                              /* 0x034CFE jsr $2a8a2.l */
        return sKk_02A8A2_yield(m, r);
    }

    push_long(m, r, 0x00034D0Eu);                                  /* 0x034D08 jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) {
        return -1;
    }
    if ((int16_t)(uint16_t)r->d[0] >= 0x40) {                      /* 0x034D0E..0x034D12 cmpi.w #$40,d0 ; blt.w $34d26 */
        wr16(m, a2 + 0x58u, 1u);                                   /* 0x034D16 move.w #$1,$58(a2) */
        push_long(m, r, 0x00034D22u);                              /* 0x034D1C jsr $2a8a2.l */
        return sKk_02A8A2_yield(m, r);
    }

    push_long(m, r, 0x00034D2Au);                                  /* 0x034D26 jsr $347fc(pc) */
    if (Kk_0347FC(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x034D2A beq.w $337c8 */
        r->pc = 0x000337C8u;
        return 0;
    }
    push_long(m, r, 0x00034D34u);                                  /* 0x034D2E jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) {
        return -1;
    }
    wr16(m, a2 + 0x58u, 0u);                                       /* 0x034D34 clr.w $58(a2) */
    push_long(m, r, 0x00034D3Eu);                                  /* 0x034D38 jsr $2a8a2.l */
    return sKk_02A8A2_yield(m, r);
}
