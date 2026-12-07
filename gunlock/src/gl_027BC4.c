/* ROM 0x027BC4: clamp -0x294C(A5) to >= -0x200 into -0x30C0(A5) and queue task 0x027BE8 */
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

int Gl_027BC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int32_t d0 = (int32_t)rd32(m, a5 - 0x294Cu);   /* 0x027BC4 move.l -$294c(a5),d0 */

    if (d0 < -0x200) {                             /* 0x027BC8 cmpi.l #$fffffe00,d0 ; bge.b $27bd6 */
        d0 = -0x200;                               /* 0x027BD0 move.l #$fffffe00,d0 */
    }
    r->d[0] = (uint32_t)d0;
    wr32(m, a5 - 0x30C0u, r->d[0]);                /* 0x027BD6 move.l d0,-$30c0(a5) */
    r->a[4] = a5 - 0x30BCu;                        /* 0x027BDA lea.l -$30bc(a5),a4 */
    r->a[0] = 0x00027BE8u;                         /* 0x027BDE lea.l $27be8(pc),a0 */
    return sub_029454(m, r);                       /* 0x027BE2 jmp $29454.l */
}
