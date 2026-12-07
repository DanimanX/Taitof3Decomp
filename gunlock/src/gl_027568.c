/* ROM 0x027568: mark state flag -0x30C4(A5) = 0xFF and queue two 0x0275A0 tasks */
#include "gl_auto.h"

/* ROM 0x029454: append a task entry (fn = A0, data = A4) to the A5+0xE88 queue */
static int sub_029454(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1;

    a1 = rd32(m, a5 + 0x0E88u);                    /* 0x029454 movea.l $e88(a5),a1 */
    r->a[1] = a1;
    if (a1 < 0x0040938Eu) {                        /* 0x029458 cmpa.l #$40938e,a1 ; bcc.b $29478 */
        wr16(m, a5 + 0x0E8Cu,
             (uint16_t)(rd16(m, a5 + 0x0E8Cu) + 1u)); /* 0x029460 addq.w #$1,$e8c(a5) */
        wr16(m, a1, 0xFFFFu);                      /* 0x029464 move.w #$ffff,(a1) */
        wr32(m, a1 + 0x0Cu, r->a[0]);              /* 0x029468 move.l a0,$c(a1) */
        wr32(m, a1 + 0x06u, r->a[4]);              /* 0x02946C move.l a4,$6(a1) */
        a1 += 0x14u;                               /* 0x029470 lea.l $14(a1),a1 */
        r->a[1] = a1;
        wr32(m, a5 + 0x0E88u, a1);                 /* 0x029474 move.l a1,$e88(a5) */
    }
    r->a[7] += 4u;                                 /* 0x029478 rts */
    return 0;
}

int Gl_027568(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 - 0x30C4u, 0xFFu);                   /* 0x027568 st.b -$30c4(a5) */
    r->a[4] = a5 - 0x32E8u;                        /* 0x02756C lea.l -$32e8(a5),a4 */
    r->a[0] = 0x000275A0u;                         /* 0x027570 lea.l $275a0(pc),a0 */
    push_long(m, r, 0x0002757Au);                  /* 0x027574 jsr $29454.l */
    if (sub_029454(m, r) < 0) {
        return -1;
    }
    r->a[4] = a5 - 0x31D8u;                        /* 0x02757A lea.l -$31d8(a5),a4 */
    r->a[0] = 0x000275A0u;                         /* 0x02757E lea.l $275a0(pc),a0 */
    return sub_029454(m, r);                       /* 0x027582 jmp $29454.l */
}
