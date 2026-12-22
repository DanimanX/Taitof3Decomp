/* ROM 0x0278CC: task: fill two 0x70-long line buffers (0x41A38C zoom, 0x41A1C8 scroll) and copy them every frame to line RAM
 * 0x628600/0x62A600 + -0x7EF8(a5), backwards when the screen is flipped (-0x7EFA(a5)). */
#include "kk_auto.h"

int Kk_0278CC(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x000278CCu: goto L_0278CC;
    case 0x000278FCu: goto L_0278FC;
    case 0x0002792Cu: goto L_02792C;
    default: return -1;
    }

L_0278CC:
    r->d[1] = 0x00800080u;                                             /* 0x0278CC move.l #$800080, d1 */
    r->d[2] = 0x003F003Fu;                                             /* 0x0278D2 move.l #$3f003f, d2 */
    r->a[1] = 0x0041A38Cu;                                             /* 0x0278D8 lea.l $41a38c.l, a1 */
    r->a[2] = r->a[1] - 0x1C4u;                                        /* 0x0278DE lea.l -$1c4(a1), a2 */
    r->d[3] = set_word(r->d[3], 0x006Fu);                              /* 0x0278E2 move.w #$6f, d3 */
L_0278E6:
    wr32(m, r->a[1], r->d[1]);                                         /* 0x0278E6 move.l d1, (a1)+ */
    r->a[1] += 4u;
    wr32(m, r->a[2], r->d[2]);                                         /* 0x0278E8 move.l d2, (a2)+ */
    r->a[2] += 4u;
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));             /* 0x0278EA dbra d3, $278e6 */
    if ((uint16_t)r->d[3] != 0xFFFFu) goto L_0278E6;
    if (rd8(m, a5 - 0x7EFAu) != 0u) goto L_027924;                     /* 0x0278EE..0x0278F2 tst.b -$7efa(a5) ; bne.b $27924 */
L_0278F4:
    push_word(m, r, 0x0001u);                                          /* 0x0278F4 move.w #$1, -(a7) */
    push_long(m, r, 0x000278FCu);                                      /* 0x0278F8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_0278FC:
    r->a[7] += 2u;                                                     /* 0x0278FC addq.l #$2, a7 */
    r->a[1] = 0x00628600u;                                             /* 0x0278FE lea.l $628600.l, a1 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EF8u);      /* 0x027904 adda.w -$7ef8(a5), a1 */
    r->a[2] = r->a[1] + 0x2000u;                                       /* 0x027908 lea.l $2000(a1), a2 */
    r->a[4] = 0x0041A38Cu;                                             /* 0x02790C lea.l $41a38c.l, a4 */
    r->a[6] = r->a[4] - 0x1C4u;                                        /* 0x027912 lea.l -$1c4(a4), a6 */
    r->d[0] = set_word(r->d[0], 0x006Fu);                              /* 0x027916 move.w #$6f, d0 */
L_02791A:
    wr32(m, r->a[1], rd32(m, r->a[4]));                                /* 0x02791A move.l (a4)+, (a1)+ */
    r->a[4] += 4u;
    r->a[1] += 4u;
    wr32(m, r->a[2], rd32(m, r->a[6]));                                /* 0x02791C move.l (a6)+, (a2)+ */
    r->a[6] += 4u;
    r->a[2] += 4u;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x02791E dbra d0, $2791a */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_02791A;
    goto L_0278F4;                                                     /* 0x027922 bra.b $278f4 */
L_027924:
    push_word(m, r, 0x0001u);                                          /* 0x027924 move.w #$1, -(a7) */
    push_long(m, r, 0x0002792Cu);                                      /* 0x027928 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_02792C:
    r->a[7] += 2u;                                                     /* 0x02792C addq.l #$2, a7 */
    r->a[1] = 0x00628600u;                                             /* 0x02792E lea.l $628600.l, a1 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x7EF8u));                /* 0x027934 move.w -$7ef8(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x01C0u)); /* 0x027938 addi.w #$1c0, d0 */
    r->a[1] += (uint32_t)(int32_t)(int16_t)r->d[0];                    /* 0x02793C adda.w d0, a1 */
    r->a[2] = r->a[1] + 0x2000u;                                       /* 0x02793E lea.l $2000(a1), a2 */
    r->a[4] = 0x0041A54Cu;                                             /* 0x027942 lea.l $41a54c.l, a4 */
    r->a[6] = r->a[4] - 0x1C4u;                                        /* 0x027948 lea.l -$1c4(a4), a6 */
    r->d[0] = set_word(r->d[0], 0x006Fu);                              /* 0x02794C move.w #$6f, d0 */
L_027950:
    r->a[4] -= 4u;                                                     /* 0x027950 move.l -(a4), -(a1) */
    r->a[1] -= 4u;
    wr32(m, r->a[1], rd32(m, r->a[4]));
    r->a[6] -= 4u;                                                     /* 0x027952 move.l -(a6), -(a2) */
    r->a[2] -= 4u;
    wr32(m, r->a[2], rd32(m, r->a[6]));
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));             /* 0x027954 dbra d0, $27950 */
    if ((uint16_t)r->d[0] != 0xFFFFu) goto L_027950;
    goto L_027924;                                                     /* 0x027958 bra.b $27924 */
}
