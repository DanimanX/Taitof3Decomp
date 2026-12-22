/* ROM 0x00A82C: task body that draws an animated sprite at (0x30,0x50) cycling frames 0x13E0..0x13EF every 4 frames while fading D6 high word down by 0x101 per frame. */
#include "kk_auto.h"

int Kk_00A82C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x00A82Cu: break;
    case 0x00A86Au: goto L_00A86A;
    case 0x00A836u: goto L_00A836;                                   /* the path of region 2 (ROM word 0x1FFFFE == 2) */
    default: return -1;
    }

    if (rd16(m, 0x001FFFFEu) == 2u) {                                /* 0x00A82C cmpi.w #$2,$1ffffe.l; 0x00A834 bne.b $a83a */
L_00A836:
        push_long(m, r, 0x00A83Au);                                  /* 0x00A836 jsr $cfe.w (ends the task) */
        r->pc = 0x000CFEu;
        return 0;
    }
    r->d[7] = 0u;                                                    /* 0x00A83A moveq #0,d7 */
    r->d[6] = 0xFFFFFFFFu;                                           /* 0x00A83C moveq #$ff,d6 */

L_00A83E:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[7] & 0xFFFFu);         /* 0x00A83E move.w d7,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((int16_t)r->d[0] >> 2); /* 0x00A840 asr.w #2,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((uint16_t)r->d[0] & 0x000Fu);     /* 0x00A842 andi.w #$f,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(r->d[0] + 0x13E0u);     /* 0x00A846 addi.w #$13e0,d0 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0030u;                     /* 0x00A84A move.w #$30,d2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0050u;                     /* 0x00A84E move.w #$50,d3 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (r->d[6] & 0xFFFFu);         /* 0x00A852 move.w d6,d4 */
    r->d[4] = (r->d[4] << 16) | (r->d[4] >> 16);                     /* 0x00A854 swap d4 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x007Fu;                     /* 0x00A856 move.w #$7f,d4 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | 0x0360u;                     /* 0x00A85A move.w #$360,d5 */
    push_long(m, r, 0x0000A862u);                                    /* 0x00A85E jsr $3e3c.w */
    if (Kk_003E3C(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                        /* 0x00A862 move.w #1,-(a7) */
    push_long(m, r, 0x0000A86Au);                                    /* 0x00A866 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_00A86A:
    r->a[7] += 2u;                                                   /* 0x00A86A addq.l #2,a7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)(r->d[7] + 1u);    /* 0x00A86C addq.w #1,d7 */
    if ((uint16_t)r->d[6] != 0u) {                                   /* 0x00A86E tst.w d6; 0x00A870 beq.b $a83e */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)(r->d[6] - 0x0101u); /* 0x00A872 subi.w #$101,d6 */
    }
    goto L_00A83E;                                                   /* 0x00A876 bra.b $a83e */
}
